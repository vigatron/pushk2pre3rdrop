import os
import sys

import mod.mod_glbdefs as glbdefs
from mod.mod_fnames import find_rdrop_table_files
from mod.mod_gen_md_tbl import generatelog_src_pck, write_md_table
from mod.mod_pack import pack_files


REPORT_PATH = os.path.join(glbdefs.DOCS_DIR, "generated", "pack_rdrop.md")


def process(results_dir, report_path=REPORT_PATH):
    rdrop_files = find_rdrop_table_files(results_dir)
    if not rdrop_files:
        print(f"No rdrop table files found in: {results_dir}")
        return False

    rdrop_archs = pack_files(rdrop_files)

    # Save pack rdrop report
    write_md_table(generatelog_src_pck(rdrop_archs), report_path)
    print(f"Updated: {report_path}")

    return True


if __name__ == "__main__":
    sys.exit(0 if process(glbdefs.RESULTS_DIR) else 1)
