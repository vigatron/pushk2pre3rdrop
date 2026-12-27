import os
import sys

SCRIPTS_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if SCRIPTS_DIR not in sys.path:
    sys.path.insert(0, SCRIPTS_DIR)

from mod.mod_examples import (
    EXAMPLES_JSON,
    example_count,
    load_examples,
    result_names,
    validate_file,
)
from mod.mod_exec import TOOL_PATH, run_merge, tool_exists
from mod.mod_glbdefs import EXMPLS_DIR as EXAMPLES_DIR, RESULTS_DIR
from mod.mod_md5 import file_md5


def restored_name(transformed_name):
    stem, ext = os.path.splitext(transformed_name)
    return f"{stem}r{ext}"


def merge_example(example):
    example_name = example["name"]
    blocksize = str(example["block_size"])

    src = os.path.join(EXAMPLES_DIR, example_name)
    errors = validate_file(src, example)
    if errors:
        for error in errors:
            print(error)
        return False

    result_dir_name, transformed_name = result_names(example_name, blocksize)
    result_dir = os.path.join(RESULTS_DIR, result_dir_name)
    transformed = os.path.join(result_dir, transformed_name)
    rdroptbl = transformed + ".rdrop.bin"
    restored = os.path.join(result_dir, restored_name(transformed_name))

    for path in (transformed, rdroptbl):
        if not os.path.isfile(path):
            print(f"Missing input file: {path} (run split/split_all.py first)")
            return False

    count = example_count(example)

    result = run_merge(
        transformed, rdroptbl, restored, blocksize,
        offset=0, count=count,
    )
    if result.returncode != 0:
        print(f"merge failed for {example_name} with return code {result.returncode}")
        return False

    if not os.path.isfile(restored):
        print(f"Missing result file: {restored}")
        return False

    expected_md5 = example["md5"]
    restored_md5 = file_md5(restored)
    print(f"Expected MD5 : {expected_md5}  {example_name}")
    print(f"Restored MD5 : {restored_md5}  {restored}")
    errors = validate_file(restored, example)
    if errors:
        for error in errors:
            print(error)
        print(f"ERROR: restored file mismatch for {example_name}!")
        return False

    print("MD5 OK")
    print(f"Result folder: {result_dir}")
    return True


def main():
    if not tool_exists():
        print(f"Tool not found: {TOOL_PATH}")
        return 1
    if not os.path.isfile(EXAMPLES_JSON):
        print(f"Examples config not found: {EXAMPLES_JSON}")
        return 1

    examples = load_examples()

    failed = []
    for example in examples:
        if not merge_example(example):
            failed.append(example["name"])

    print()
    print(f"Processed: {len(examples)}, failed: {len(failed)}")
    if failed:
        print("Failed files: " + ", ".join(failed))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
