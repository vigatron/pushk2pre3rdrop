#!/usr/bin/env python3
"""Конвертер таблицы RDROP из формата v1 в формат v2.

Формат v1 (см. docs/format/format_v1.md):
  +0        1 байт  laycnt        — число слоёв (1..32)
  +1...     N байт  слой 0
  ...
            слой (laycnt - 1)
Слой: premeta[4] + meta_nonzero + vals_nonzero (zero-stripping, без padding)

Формат v2 (см. docs/format/format_v2.md):
  +0        1 байт  laycount_exp  — laycount = 1 << laycount_exp (макс. 32)
  +1        1 байт  bsize_exp     — bsize = 1 << bsize_exp (макс. 4096)
  +2 ..     слой 0:
              premeta[4]
              meta_nonzero[0..32] + pad[0..1]  (0x00 при нечётной длине)
              vals_nonzero[0..256]  + pad[0..1] (0x00 при нечётной длине)
  ...
            слой (laycount - 1)

Каждый слой начинается на чётном оффсете (заголовок 2 Б чётный, поля приводятся
к чётной длине padding-байтом).

Параметры: входной файл v1, выходной файл v2.
В v1 размер блока не хранится, поэтому bsize_exp берётся из --bsize (по умолчанию 0 → bsize=1).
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


class RtblParseError(Exception):
    """Ошибка парсинга файла таблицы RDROP v1."""
    pass


def parse_rtbl_v1(data):
    """Разобрать бинарные данные таблицы v1.

    Возвращает (laycnt, список слоёв). Каждый слой — dict с premeta/meta/droptbl.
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
        })

    return lay_cnt, layers, pos


def exp_for_pow2(value):
    """Показатель степени двойки для value (value должно быть степенью двойки)."""
    return value.bit_length() - 1


def laycount_exp_for(lay_cnt):
    """Вычислить laycount_exp: ceil(log2(lay_cnt)),限 man 5."""
    if lay_cnt <= 1:
        return 0
    # next power of two >= lay_cnt
    return (lay_cnt - 1).bit_length()


def build_v2(lay_cnt, layers, bsize_exp):
    """Собрать байты таблицы v2."""
    out = bytearray()

    # Заголовок v2: laycount_exp + bsize_exp
    lce = laycount_exp_for(lay_cnt)
    if lce > LAYCOUNT_EXP_MAX:
        raise RtblParseError(f"laycount {lay_cnt} exceeds v2 max (32 layers)")
    if bsize_exp < 0 or bsize_exp > BSIZE_EXP_MAX:
        raise RtblParseError(f"bsize_exp {bsize_exp} out of range 0..{BSIZE_EXP_MAX}")

    out.append(lce)
    out.append(bsize_exp)

    for lay in layers:
        # premeta (4 байта, полная маска MSB-first)
        out.extend(lay["premeta"])

        # meta_nonzero (только ненулевые байты meta)
        meta_nz_bytes = [lay["meta"][b] for b in range(META_SIZE) if bit_get(bytes(lay["premeta"]), b)]
        out.extend(meta_nz_bytes)
        if len(meta_nz_bytes) % 2 == 1:
            out.append(0x00)  # padding до чётной длины

        # vals_nonzero (только ненулевые байты droptbl)
        meta_bytes = bytes(lay["meta"])
        vals_nz_bytes = [lay["droptbl"][j] for j in range(RESO_SIZE) if bit_get(meta_bytes, j)]
        out.extend(vals_nz_bytes)
        if len(vals_nz_bytes) % 2 == 1:
            out.append(0x00)  # padding до чётной длины

    return bytes(out)


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Конвертер таблицы RDROP из формата v1 в формат v2."
    )
    parser.add_argument("input", help="Входной файл таблицы RDROP v1 (*.rdrop.bin)")
    parser.add_argument("output", help="Выходной файл таблицы RDROP v2 (*.rdrop.bin)")
    parser.add_argument(
        "--bsize",
        type=int,
        default=1,
        help="Размер блока (степень двойки, 1..4096). В v1 не хранится, по умолчанию 1 (bsize_exp=0)",
    )
    args = parser.parse_args(argv)

    # Читаем v1
    try:
        with open(args.input, "rb") as fh:
            data = fh.read()
    except OSError as exc:
        print(f"convert_rtbl_v1_to_v2: cannot read '{args.input}': {exc}", file=sys.stderr)
        return 1

    try:
        lay_cnt, layers, pos = parse_rtbl_v1(data)
    except RtblParseError as exc:
        print(f"convert_rtbl_v1_to_v2: {exc}", file=sys.stderr)
        return 1

    # bsize_exp из --bsize (bsize = 2^bsize_exp)
    if args.bsize < 1 or args.bsize > (1 << BSIZE_EXP_MAX):
        print(f"convert_rtbl_v1_to_v2: --bsize must be 1..{1 << BSIZE_EXP_MAX}", file=sys.stderr)
        return 1
    bsize_exp = exp_for_pow2(args.bsize)
    if (1 << bsize_exp) != args.bsize:
        print(f"convert_rtbl_v1_to_v2: --bsize must be a power of two, got {args.bsize}", file=sys.stderr)
        return 1

    # Собираем v2
    try:
        v2_data = build_v2(lay_cnt, layers, bsize_exp)
    except RtblParseError as exc:
        print(f"convert_rtbl_v1_to_v2: {exc}", file=sys.stderr)
        return 1

    # Пишем выходной файл
    try:
        with open(args.output, "wb") as fh:
            fh.write(v2_data)
    except OSError as exc:
        print(f"convert_rtbl_v1_to_v2: cannot write '{args.output}': {exc}", file=sys.stderr)
        return 1

    print(f"Converted: {args.input} -> {args.output}")
    print(f"  layers={lay_cnt} (laycount_exp={laycount_exp_for(lay_cnt)})")
    print(f"  bsize={args.bsize} (bsize_exp={bsize_exp})")
    print(f"  size={len(v2_data)} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
