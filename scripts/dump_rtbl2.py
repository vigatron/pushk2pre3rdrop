#!/usr/bin/env python3
"""Дамп содержимого таблицы RDROP формата v2 из бинарного файла.

Формат файла (см. docs/format/format_v2.md):
  +0        1 байт  laycount_exp  — laycount = 1 << laycount_exp (1..32)
  +1        1 байт  bsize_exp     — bsize = 1 << bsize_exp (1..4096)
  +2 ..     слой 0:
              premeta[4]
              meta_nonzero[0..32] + pad[0..1]  (0x00 при нечётной длине)
              vals_nonzero[0..256]  + pad[0..1] (0x00 при нечётной длине)
  ...
            слой (laycount - 1)

Каждый слой начинается на чётном оффсете.

По умолчанию выводит в stdout; с опцией -o/--outfile — в файл.
"""

import argparse
import sys

LAYER_COUNT_MAX = 32
META_SIZE = 32
RESO_SIZE = 256
PREMETA_SIZE = 4

LAYCOUNT_EXP_MAX = 5   # 1 << 5 = 32
BSIZE_EXP_MAX = 12     # 1 << 12 = 4096


def bit_get(data, n):
    """Вернуть бит n (MSB-first) из байтового массива."""
    return (data[n >> 3] >> (7 - (n & 7))) & 1


def hex_group(values, per_group=8):
    """Байты в хекс-строке: группы по per_group байт, разделенные двумя пробелами."""
    groups = []
    for i in range(0, len(values), per_group):
        group = values[i:i + per_group]
        groups.append(" ".join(f"{v:02X}" for v in group))
    return "  ".join(groups)


class RtblParseError(Exception):
    """Ошибка парсинга файла таблицы RDROP v2."""
    pass


def parse_rtbl_v2(data):
    """Разобрать бинарные данные таблицы v2.

    Возвращает (laycount_exp, bsize_exp, список слоёв, позиция конца прочтения).
    Каждый слой — dict с premeta/meta/droptbl и размерами.
    """
    if len(data) < 2:
        raise RtblParseError("empty or too short RDROP table v2 file")

    pos = 0
    laycount_exp = data[pos]
    pos += 1
    bsize_exp = data[pos]
    pos += 1

    if laycount_exp > LAYCOUNT_EXP_MAX:
        raise RtblParseError(
            f"invalid laycount_exp: {laycount_exp} (expected 0..{LAYCOUNT_EXP_MAX})"
        )
    if bsize_exp > BSIZE_EXP_MAX:
        raise RtblParseError(
            f"invalid bsize_exp: {bsize_exp} (expected 0..{BSIZE_EXP_MAX})"
        )

    laycount = 1 << laycount_exp
    bsize = 1 << bsize_exp

    layers = []
    for lay in range(laycount):
        # premeta (4 байта)
        if pos + PREMETA_SIZE > len(data):
            raise RtblParseError(f"truncated: premeta of layer {lay}")
        premeta = data[pos:pos + PREMETA_SIZE]
        pos += PREMETA_SIZE

        # meta_nonzero (только ненулевые по битам premeta) + padding до чётной длины
        meta = [0] * META_SIZE
        meta_nz_bytes = []
        for b in range(META_SIZE):
            if bit_get(premeta, b):
                if pos >= len(data):
                    raise RtblParseError(f"truncated: meta[{b}] of layer {lay}")
                meta[b] = data[pos]
                meta_nz_bytes.append(data[pos])
                pos += 1
        if len(meta_nz_bytes) % 2 == 1:
            if pos >= len(data):
                raise RtblParseError(f"truncated: padding after meta of layer {lay}")
            pos += 1  # padding byte (0x00)

        # vals_nonzero (только ненулевые по 256-битной маске meta) + padding до чётной длины
        droptbl = [0] * RESO_SIZE
        vals_nz_bytes = []
        meta_bytes = bytes(meta)
        for j in range(RESO_SIZE):
            if bit_get(meta_bytes, j):
                if pos >= len(data):
                    raise RtblParseError(f"truncated: droptbl[{j}] of layer {lay}")
                droptbl[j] = data[pos]
                vals_nz_bytes.append(data[pos])
                pos += 1
        if len(vals_nz_bytes) % 2 == 1:
            if pos >= len(data):
                raise RtblParseError(f"truncated: padding after vals of layer {lay}")
            pos += 1  # padding byte (0x00)

        meta_pad = 1 if len(meta_nz_bytes) % 2 else 0
        vals_pad = 1 if len(vals_nz_bytes) % 2 else 0
        layer_size = (
            PREMETA_SIZE + len(meta_nz_bytes) + meta_pad
            + len(vals_nz_bytes) + vals_pad
        )

        layers.append({
            "lay": lay,
            "premeta": list(premeta),
            "meta": meta,
            "droptbl": droptbl,
            "meta_nz": len(meta_nz_bytes),
            "dt_nz": len(vals_nz_bytes),
            "size": layer_size,
        })

    return laycount_exp, bsize_exp, layers, pos


def layer_resolution(droptbl):
    """Разрядность слоя: позиция старшего ненулевого бита максимального значения."""
    non_zero = [v for v in droptbl if v]
    if not non_zero:
        return 1
    return max(v.bit_length() for v in non_zero)


def format_layer_line(lay):
    pre_hex = " ".join(f"{b:02X}" for b in lay["premeta"])
    meta_hex = hex_group(lay["meta"])
    reso = layer_resolution(lay["droptbl"])
    return (
        f"LAY #{lay['lay']}  R[{reso}]   "
        f"{PREMETA_SIZE} + {lay['meta_nz']:2d} + {lay['dt_nz']:3d}   = {lay['size']:3d} Bytes     "
        f"{pre_hex}     {meta_hex}"
    )


def format_table_block(lay):
    lines = []
    reso = layer_resolution(lay["droptbl"])
    lines.append(f"Table #{lay['lay']}  R[{reso}] Marked={lay['dt_nz']}")
    droptbl = lay["droptbl"]
    for row in range(8):
        addr = row * META_SIZE
        chunk = droptbl[addr:addr + META_SIZE]
        lines.append(f"{addr:7d} {addr:08X} :  {hex_group(chunk)} ")
    return lines


def build_dump(laycount_exp, bsize_exp, layers, total_size, trailing):
    out = []
    laycount = 1 << laycount_exp
    bsize = 1 << bsize_exp
    out.append("RDrop tables v2:")
    out.append(
        f"Header: laycount_exp={laycount_exp} (layers={laycount}), "
        f"bsize_exp={bsize_exp} (bsize={bsize})"
    )
    out.append(f"Layers count {laycount}")
    out.append("")
    for lay in layers:
        out.append(format_layer_line(lay))
    out.append("")
    for lay in layers:
        out.extend(format_table_block(lay))
        out.append("")
    out.append(f"Final RDropblock size {total_size} bytes")
    if trailing:
        out.append(f"Warning: {trailing} unread trailing byte(s) in file")
    return "\n".join(out) + "\n"


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Дамп содержимого таблицы RDROP формата v2 из бинарного файла."
    )
    parser.add_argument("file", help="Путь к файлу таблицы RDROP v2 (*.rdropv2.bin)")
    parser.add_argument("-o", "--outfile", help="Записать дамп в файл вместо stdout")
    args = parser.parse_args(argv)

    try:
        with open(args.file, "rb") as fh:
            data = fh.read()
    except OSError as exc:
        print(f"dump_rtbl2: cannot read '{args.file}': {exc}", file=sys.stderr)
        return 1

    try:
        laycount_exp, bsize_exp, layers, pos = parse_rtbl_v2(data)
    except RtblParseError as exc:
        print(f"dump_rtbl2: {exc}", file=sys.stderr)
        return 1

    laycount = 1 << laycount_exp
    total_size = 2 + sum(lay["size"] for lay in layers)
    trailing = len(data) - pos if pos < len(data) else 0
    dump = build_dump(laycount_exp, bsize_exp, layers, total_size, trailing)

    if args.outfile:
        try:
            with open(args.outfile, "w", encoding="utf-8") as fh:
                fh.write(dump)
        except OSError as exc:
            print(f"dump_rtbl2: cannot write '{args.outfile}': {exc}", file=sys.stderr)
            return 1
    else:
        sys.stdout.write(dump)

    return 0


if __name__ == "__main__":
    sys.exit(main())
