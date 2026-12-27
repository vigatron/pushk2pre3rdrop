import os
import shutil
import sys

SCRIPTS_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if SCRIPTS_DIR not in sys.path:
    sys.path.insert(0, SCRIPTS_DIR)

from mod.mod_examples import EXAMPLES_JSON, load_examples, result_names, validate_file
from mod.mod_exec import TOOL_PATH, run_split, tool_exists
from mod.mod_glbdefs import EXMPLS_DIR as EXAMPLES_DIR, RESULTS_DIR


def prepare_result_dir(path):
    if os.path.exists(path):
        shutil.rmtree(path)
    os.makedirs(path)


def split_example(example):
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

    prepare_result_dir(result_dir)

    result = run_split(
        src, rdroptbl, transformed, blocksize,
        laysmax=example.get("laysmax"),
    )
    if result.returncode != 0:
        print(f"split failed for {example_name} with return code {result.returncode}")
        return False

    required = [
        transformed,
        rdroptbl,
        transformed + ".rdrop_log.txt",
    ]
    missing = [f for f in required if not os.path.isfile(f)]
    if missing:
        for f in missing:
            print(f"Missing result file: {f}")
        return False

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
        if not split_example(example):
            failed.append(example["name"])

    print()
    print(f"Processed: {len(examples)}, failed: {len(failed)}")
    if failed:
        print("Failed files: " + ", ".join(failed))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
