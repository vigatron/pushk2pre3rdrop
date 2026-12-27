import os
import shutil
import sys

SCRIPTS_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if SCRIPTS_DIR not in sys.path:
    sys.path.insert(0, SCRIPTS_DIR)

from mod.mod_examples import example_base_name, get_example, validate_file
from mod.mod_exec import run_split
from mod.mod_glbdefs import EXMPLS_DIR as EXAMPLES_DIR, RESULTS_DIR

EXAMPLE_FNAME = "example7b.bin"
EXAMPLE = get_example(EXAMPLE_FNAME)
BLOCKSIZE = str(EXAMPLE["block_size"])
OFFSET = "1152"
COUNT = "1"
RESULT_DIR_NAME = f"{example_base_name(EXAMPLE_FNAME)}_partial_{BLOCKSIZE}"
EXAMPLE_STEM, EXAMPLE_EXT = os.path.splitext(EXAMPLE_FNAME)
TRANSFORMED_FNAME = f"{EXAMPLE_STEM}d_partial{EXAMPLE_EXT}"


def prepare_result_dir(path):
    if os.path.exists(path):
        shutil.rmtree(path)
    os.makedirs(path)


def main():
    src = os.path.join(EXAMPLES_DIR, EXAMPLE_FNAME)
    errors = validate_file(src, EXAMPLE)
    if errors:
        for error in errors:
            print(error)
        return 1

    result_dir = os.path.join(RESULTS_DIR, RESULT_DIR_NAME)
    transformed = os.path.join(result_dir, TRANSFORMED_FNAME)
    rdroptbl = transformed + ".rdrop.bin"

    prepare_result_dir(result_dir)

    result = run_split(
        src, rdroptbl, transformed, BLOCKSIZE,
        offset=OFFSET, count=COUNT,
    )
    if result.returncode != 0:
        print(f"split failed with return code {result.returncode}")
        return result.returncode

    required = [
        transformed,
        rdroptbl,
        transformed + ".rdrop_log.txt",
    ]
    missing = [f for f in required if not os.path.isfile(f)]
    if missing:
        for f in missing:
            print(f"Missing result file: {f}")
        return 1

    print(f"Result folder: {result_dir}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
