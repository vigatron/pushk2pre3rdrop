#!/usr/bin/env python3
"""Дамп содержимого таблицы RDROP формата v1 из бинарного файла.

Формат файла (см. docs/format/format_v1.md):
  +0        1 байт  laycnt        — число непустых слоёв (1..32)
  +1...     N байт  слой 0
  +...      N байт  слой 1
  ...                 ...
            слой (laycnt - 1)

Каждый слой:
  premeta   4 байта   — 32-битная маска (MSB-first), бит i = 1 если meta[i] != 0
  meta      0..32 б.  — только ненулевые байты по битам premeta
  droptbl   0..256 б. — только ненулевые байты по 256-битной маске meta

Скрипт повторяет текстовый вид дампа из tests/rdrp_out.log.txt.
По умолчанию выводит в stdout; с опцией -o/--outfile — в файл.
"""

import argparse
import sys


LAYER_COUNT_MAX = 32
META_SIZE = 32
RESO_SIZE = 256
PREMETA_SIZE = 4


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
    """Ошибка парсинга файла таблицы RDROP v1."""
    pass


def parse_rtbl(data):
    """Разобрать бинарные данные таблицы v1.

    Возвращает список слоёв (каждый — dict с premeta/meta/droptbl и размерами)
    и позицию конца прочтения в файле.
    """
    if not data:
        raise RtblParseError("empty RDROP table file")

    pos = 0
    lay_cnt = data[pos]
    pos += 1
    if lay_cnt < 1 or lay_cnt > LAYER_COUNT_MAX:
        raise RtblParseError(f"invalid layers count: {lay_cnt} (expected 1..{LAYER_COUNT_MAX})")

    layers = []
    for lay in range(lay_cnt):
        # premeta (4 байта)
        if pos + PREMETA_SIZE > len(data):
            raise RtblParseError(f"truncated: premeta of layer {lay}")
        premeta = data[pos:pos + PREMETA_SIZE]
        pos += PREMETA_SIZE

        # meta (только ненулевые по битам premeta)
        meta = [0] * META_SIZE
        meta_nz = 0
        for b in range(META_SIZE):
            if bit_get(premeta, b):
                if pos >= len(data):
                    raise RtblParseError(f"truncated: meta[{b}] of layer {lay}")
                meta[b] = data[pos]
                pos += 1
                meta_nz += 1

        # droptbl (только ненулевые по 256-битной маске meta)
        droptbl = [0] * RESO_SIZE
        dt_nz = 0
        for j in range(RESO_SIZE):
            if bit_get(bytes(meta), j):
                if pos >= len(data):
                    raise RtblParseError(f"truncated: droptbl[{j}] of layer {lay}")
                droptbl[j] = data[pos]
                pos += 1
                dt_nz += 1

        layers.append({
            "lay": lay,
            "premeta": list(premeta),
            "meta": meta,
            "droptbl": droptbl,
            "meta_nz": meta_nz,
            "dt_nz": dt_nz,
            "size": PREMETA_SIZE + meta_nz + dt_nz,
        })

    return layers, pos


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


def build_dump(layers, total_size, trailing):
    out = []
    out.append("RDrop tables:")
    out.append(f"Layers count {len(layers)}")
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
        description="Дамп содержимого таблицы RDROP формата v1 из бинарного файла."
    )
    parser.add_argument("file", help="Путь к файлу таблицы RDROP v1 (*.rdrop.bin)")
    parser.add_argument("-o", "--outfile", help="Записать дамп в файл вместо stdout")
    args = parser.parse_args(argv)

    try:
        with open(args.file, "rb") as fh:
            data = fh.read()
    except OSError as exc:
        print(f"dump_rtbl1: cannot read '{args.file}': {exc}", file=sys.stderr)
        return 1

    try:
        layers, pos = parse_rtbl(data)
    except RtblParseError as exc:
        print(f"dump_rtbl1: {exc}", file=sys.stderr)
        return 1

    # 1 байт — laycnt, плюс размеры всех слоёв
    total_size = 1 + sum(lay["size"] for lay in layers)
    trailing = len(data) - pos if pos < len(data) else 0
    dump = build_dump(layers, total_size, trailing)

    if args.outfile:
        try:
            with open(args.outfile, "w", encoding="utf-8") as fh:
                fh.write(dump)
        except OSError as exc:
            print(f"dump_rtbl1: cannot write '{args.outfile}': {exc}", file=sys.stderr)
            return 1
    else:
        sys.stdout.write(dump)

    return 0


if __name__ == "__main__":
    sys.exit(main())
