import os
import sys

import mod.mod_glbdefs as glbdefs
from mod.mod_fnames import find_result_files
from mod.mod_gen_md_tbl import generatelog_src_pck, write_md_table
from mod.mod_pack import pack_files


REPORT_PATH = os.path.join(glbdefs.DOCS_DIR, "generated", "pack_results.md")


def process(results_dir, report_path=REPORT_PATH):
    result_files = find_result_files(results_dir)
    if not result_files:
        print(f"No result files found in: {results_dir}")
        return False

    result_archs = pack_files(result_files)

    # Save pack results report
    write_md_table(generatelog_src_pck(result_archs), report_path)
    print(f"Updated: {report_path}")

    return True


if __name__ == "__main__":
    sys.exit(0 if process(glbdefs.RESULTS_DIR) else 1)
