#!/usr/bin/env python3
"""Генерация простой таблицы размеров RDROP-таблиц v1 vs v2 (без сжатия).

Читает файлы таблиц из results_v1/ и results_v2/, вычисляет их размеры
и формирует Markdown-таблицу для вставки в README.md.

Пример вывода:

| Example       | RDrop V1 size | RDrop V2 size |
|---------------|---------------|---------------|
| example7b.bin |         398 B |         400 B |
| example8.bin  |          18 B |          20 B |
| example9b.bin |         358 B |         362 B |
| example10b.bin|         212 B |         222 B |
"""

import argparse
import os
import sys

import mod.mod_glbdefs as glbdefs
from mod.mod_examples import load_examples


def _example_order_map():
    """Возвращает dict {example_name: index} по порядку записей в examples.json."""
    examples = load_examples()
    return {example["name"]: idx for idx, example in enumerate(examples)}


def _tbl_filename(example_name, ext):
    """Имя файла таблицы для примера: example7b.bin.out.bin.rdropv1.bin"""
    return example_name + ".out.bin" + ext


def build_sizes_table(results_v1_dir, results_v2_dir, ext_v1=".rdropv1.bin", ext_v2=".rdropv2.bin"):
    """Построить Markdown-таблицу размеров v1 vs v2.

    Возвращает список строк Markdown.
    """
    order = _example_order_map()
    examples = sorted(order.keys(), key=lambda n: order[n])

    lines = []
    lines.append("| Example | RDrop V1 size | RDrop V2 size |")
    lines.append("|---------|---------------|---------------|")

    for example_name in examples:
        v1_path = os.path.join(results_v1_dir, f"{example_name}_{'_'.join(example_name.split('.')[1:])}", _tbl_filename(example_name, ext_v1))
        # А simpler approach: find the file in results subfolder
        v1_path = _find_tbl_file(results_v1_dir, example_name, ext_v1)
        v2_path = _find_tbl_file(results_v2_dir, example_name, ext_v2)

        v1_size = os.path.getsize(v1_path) if v1_path and os.path.isfile(v1_path) else None
        v2_size = os.path.getsize(v2_path) if v2_path and os.path.isfile(v2_path) else None

        v1_str = f"{v1_size} B" if v1_size is not None else "—"
        v2_str = f"{v2_size} B" if v2_size is not None else "—"

        lines.append(f"| {example_name} | {v1_str:>13} | {v2_str:>13} |")

    return lines


def _find_tbl_file(results_dir, example_name, ext):
    """Найти файл таблицы для примера в подпапках results_dir."""
    import glob
    # Pattern: results_v1/example7b.bin_64/example7b.bin.out.bin.rdropv1.bin
    pattern = os.path.join(results_dir, f"{example_name}_*", f"{example_name}.out.bin{ext}")
    matches = glob.glob(pattern)
    if matches:
        return matches[0]
    return None


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Генерация простой таблицы размеров RDROP-таблиц v1 vs v2 (без сжатия)."
    )
    parser.add_argument(
        "--results-v1",
        default=os.path.join(glbdefs.ROOT_DIR, "results_v1"),
        help="Папка с результатами v1",
    )
    parser.add_argument(
        "--results-v2",
        default=os.path.join(glbdefs.ROOT_DIR, "results_v2"),
        help="Папка с результатами v2",
    )
    parser.add_argument(
        "-o", "--output",
        default=None,
        help="Путь к выходному .md файлу (по умолчанию stdout)",
    )
    args = parser.parse_args(argv)

    lines = build_sizes_table(args.results_v1, args.results_v2)
    text = "\n".join(lines) + "\n"

    if args.output:
        with open(args.output, "w", encoding="utf-8") as f:
            f.write(text)
        print(f"Updated: {args.output}")
    else:
        sys.stdout.write(text)

    return 0


if __name__ == "__main__":
    sys.exit(main())
