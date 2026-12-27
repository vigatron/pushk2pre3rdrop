import os
import sys

SCRIPTS_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if SCRIPTS_DIR not in sys.path:
    sys.path.insert(0, SCRIPTS_DIR)

from mod.mod_examples import example_base_name, get_example, validate_file
from mod.mod_exec import run_merge
from mod.mod_fnames import restored_files_names
from mod.mod_glbdefs import EXMPLS_DIR as EXAMPLES_DIR, RESULTS_DIR
from mod.mod_md5 import file_md5

EXAMPLE_FNAME = "example7b.bin"
EXAMPLE = get_example(EXAMPLE_FNAME)
BLOCKSIZE = str(EXAMPLE["block_size"])
OFFSET = "1152"
COUNT = "1"
RESULT_DIR_NAME = f"{example_base_name(EXAMPLE_FNAME)}_partial_{BLOCKSIZE}"
EXAMPLE_STEM, EXAMPLE_EXT = os.path.splitext(EXAMPLE_FNAME)
TRANSFORMED_FNAME = f"{EXAMPLE_STEM}d_partial{EXAMPLE_EXT}"
RESTORED_FNAME = restored_files_names([TRANSFORMED_FNAME])[0]


def main():
    src = os.path.join(EXAMPLES_DIR, EXAMPLE_FNAME)
    result_dir = os.path.join(RESULTS_DIR, RESULT_DIR_NAME)
    transformed = os.path.join(result_dir, TRANSFORMED_FNAME)
    rdroptbl = transformed + ".rdrop.bin"
    restored = os.path.join(result_dir, RESTORED_FNAME)

    for path in (src, transformed, rdroptbl):
        if not os.path.isfile(path):
            print(f"Missing input file: {path}")
            return 1

    errors = validate_file(src, EXAMPLE)
    if errors:
        for error in errors:
            print(error)
        return 1

    result = run_merge(
        transformed, rdroptbl, restored, BLOCKSIZE,
        offset=OFFSET, count=COUNT,
    )
    if result.returncode != 0:
        print(f"merge failed with return code {result.returncode}")
        return result.returncode

    if not os.path.isfile(restored):
        print(f"Missing result file: {restored}")
        return 1

    expected_md5 = EXAMPLE["md5"]
    restored_md5 = file_md5(restored)
    print(f"Expected MD5 : {expected_md5}  {EXAMPLE_FNAME}")
    print(f"Restored MD5 : {restored_md5}  {restored}")
    errors = validate_file(restored, EXAMPLE)
    if errors:
        for error in errors:
            print(error)
        print("ERROR: restored file mismatch with examples.json metadata.")
        return 1

    print("MD5 OK")
    print(f"Result folder: {result_dir}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
