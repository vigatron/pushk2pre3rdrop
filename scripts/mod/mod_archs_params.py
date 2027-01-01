import sys
from pathlib import Path

LOCAL_DIR = Path(__file__).resolve().parent
SCRIPTS_DIR = LOCAL_DIR.parent

if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

from mod.mod_gen_md_tbl import build_archs_params_table, write_md_table
from mod.mod_glbdefs import DOCS_DIR

ARCH_PARAMS_TABLE = Path(DOCS_DIR) / "generated" / "arch_params.md"


def main() -> int:
    try:
        table_text = build_archs_params_table()
        write_md_table(table_text, ARCH_PARAMS_TABLE)
    except Exception as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1

    print(f"Updated: {ARCH_PARAMS_TABLE}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
