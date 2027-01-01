import os
import sys
from pathlib import Path

SCRIPTS_DIR = Path(__file__).resolve().parent.parent
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

from mod.mod_gen_md_tbl import (
    generatelog_archs,
    generatelog_src,
    generatelog_src_pck,
    write_md_table,
)


def generate_logs(
        folder_docs : str,
        original_files,
        transformed_tables,
        transformed_fnames,
        fnames_restored,
        original_archs,
        transformed_archs ):

    file_log_archs = os.path.join(folder_docs, "generated", "arch_ver.md")
    file_log_srcfiles = os.path.join(folder_docs, "generated", "srcfiles.md")
    file_log_origpacked = os.path.join(folder_docs, "generated", "origpacked.md")
    file_log_rtblfiles = os.path.join(folder_docs, "generated", "rtblfiles.md")
    file_log_transfiles = os.path.join(folder_docs, "generated", "transfiles.md")
    file_log_transbench = os.path.join(folder_docs, "generated", "transbench.md")
    file_log_restored = os.path.join(folder_docs, "generated", "restored.md")

    # 1. System Archivers Info / save list to log file
    write_md_table(generatelog_archs(), file_log_archs)

    # 2. Check original files props / save log
    write_md_table(generatelog_src(original_files), file_log_srcfiles)

    # 4. Generate RDROP Files and Tables / save log file
    write_md_table(generatelog_src(transformed_tables), file_log_rtblfiles)

    # 5. Transformed files props
    write_md_table(generatelog_src(transformed_fnames), file_log_transfiles)

    # 6. Recovered files props
    write_md_table(generatelog_src(fnames_restored), file_log_restored)

    # Benchmark : packed original files / results table to log
    write_md_table(generatelog_src_pck(original_archs), file_log_origpacked)

    # Benchmark : after rdrop
    write_md_table(generatelog_src_pck(transformed_archs), file_log_transbench)


if __name__ == "__main__":
    print("its a mod file, exiting ...")
