#!/usr/bin/env python3
import argparse
import os
import sys

import mod.mod_glbdefs as glbdefs
from mod.mod_examples import load_examples
from mod.mod_fnames import find_rdrop_table_files
from mod.mod_gen_md_tbl import generatelog_src_pck, write_md_table
from mod.mod_pack import pack_files


REPORT_PATH = os.path.join(glbdefs.DOCS_DIR, "generated", "pack_rdrop.md")


def _example_order_map():
    """Возвращает dict {example_name: index} по порядку записей в examples.json."""
    examples = load_examples()
    return {example["name"]: idx for idx, example in enumerate(examples)}


def _sort_by_examples_json(files):
    """Сортировать список файлов таблиц по порядку примеров в examples.json.

    Имя файла имеет вид: <example_name>.out.bin.rdropvX.bin
    Берём пример из начала имени файла и ищем его индекс в examples.json.
    Файлы с неизвестными именами уходят в конец.
    """
    order = _example_order_map()

    def sort_key(path):
        basename = os.path.basename(path)
        # basename: example10b.bin.out.bin.rdropv1.bin
        # example_name — всё до первого ".out.bin"
        marker = ".out.bin"
        if marker in basename:
            example_name = basename.split(marker, 1)[0]
        else:
            example_name = basename
        return order.get(example_name, len(order))

    return sorted(files, key=sort_key)


def process(results_dir, report_path=REPORT_PATH, tbl_ext=".rdrop.bin"):
    rdrop_files = find_rdrop_table_files(results_dir, ext=tbl_ext)
    if not rdrop_files:
        print(f"No rdrop table files (ext={tbl_ext}) found in: {results_dir}")
        return False

    # Сортируем по порядку примеров в examples.json
    rdrop_files = _sort_by_examples_json(rdrop_files)

    rdrop_archs = pack_files(rdrop_files)

    # Save pack rdrop report
    write_md_table(generatelog_src_pck(rdrop_archs), report_path)
    print(f"Updated: {report_path}")

    return True


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Упаковывает всеми архиваторами таблицы -rdroptbl и сохраняет отчёт в .md."
    )
    parser.add_argument(
        "--results-dir",
        default=glbdefs.RESULTS_DIR,
        help=f"Папка с результатами (по умолчанию: {glbdefs.RESULTS_DIR})",
    )
    parser.add_argument(
        "--tbl-ext",
        default=".rdrop.bin",
        help="Расширение файлов таблиц RDROP (по умолчанию: .rdrop.bin)",
    )
    parser.add_argument(
        "-o", "--output",
        default=REPORT_PATH,
        help=f"Путь к выходному .md файлу (по умолчанию: {REPORT_PATH})",
    )
    args = parser.parse_args(argv)

    return 0 if process(args.results_dir, args.output, args.tbl_ext) else 1


if __name__ == "__main__":
    sys.exit(main())
