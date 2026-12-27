import os
import re
import tempfile
from pathlib import Path

from mod.mod_archs import (
    ARCHS_APPS,
    ARCHS_MAX_PARAMS,
    get_arr_filtered_version,
    get_arr_info,
)
from mod.mod_md5 import file_md5


ARCH_VER_HEADER = "|  Archiver  |  Version  |  Info  |"
ARCH_VER_SEPARATOR = "|--------|-----------|--------|"
ARCH_PARAMS_HEADER = "|  Archiver  |  Parameters  |"
ARCH_PARAMS_SEPARATOR = "|--------|------------|"
FILEPROPS_HEADER = "| File Name  | Size   | MD5    |"
FILEPROPS_SEPARATOR = "|------------|--------|--------|"


def validate_cell(value: str, label: str) -> str:
    if any(ch in value for ch in ("\n", "\r", "|")):
        raise ValueError(f"invalid {label} value: {value!r}")
    return value


def build_md_table(header: str, separator: str, rows: list[str]) -> list[str]:
    return [header, separator, *rows]


def md_table_text(lines: list[str]) -> str:
    return "\n".join(lines)


def write_text_atomic(text: str, output_path) -> None:
    output_path = Path(output_path)
    output_path.parent.mkdir(parents=True, exist_ok=True)
    if output_path.exists():
        mode = output_path.stat().st_mode & 0o777
    else:
        umask = os.umask(0)
        os.umask(umask)
        mode = 0o666 & ~umask
    tmp_path = None
    try:
        with tempfile.NamedTemporaryFile(
            "w",
            encoding="utf-8",
            newline="\n",
            dir=output_path.parent,
            prefix=f".{output_path.name}.",
            suffix=".tmp",
            delete=False,
        ) as tmp_file:
            tmp_path = Path(tmp_file.name)
            tmp_file.write(text)
        os.chmod(tmp_path, mode)
        os.replace(tmp_path, output_path)
    except Exception:
        if tmp_path is not None:
            try:
                tmp_path.unlink()
            except FileNotFoundError:
                pass
        raise


def write_md_table(table, output_path) -> None:
    if isinstance(table, str):
        text = table
    else:
        text = md_table_text(list(table))
    write_text_atomic(text, output_path)


def build_archs_table() -> str:
    arr_info = get_arr_info()
    if arr_info is None:
        raise RuntimeError("failed to get archiver info: required utilities are unavailable")
    if len(arr_info) != len(ARCHS_APPS):
        raise RuntimeError(
            f"archiver info count mismatch: expected {len(ARCHS_APPS)}, got {len(arr_info)}"
        )

    for app, info in zip(ARCHS_APPS, arr_info):
        if not re.search(r"\d+(?:\.\d+)+", info):
            raise RuntimeError(f"cannot extract version for {app}: {info!r}")

    arr_versions = get_arr_filtered_version(arr_info)
    if len(arr_versions) != len(ARCHS_APPS):
        raise RuntimeError(
            f"archiver version count mismatch: expected {len(ARCHS_APPS)}, got {len(arr_versions)}"
        )

    rows = []
    for app, version, info in zip(ARCHS_APPS, arr_versions, arr_info):
        app = validate_cell(app, "archiver")
        version = validate_cell(version, "version")
        info = validate_cell(info, "info")
        rows.append(f"|  {app}  |  {version}  |  {info}  |")

    return md_table_text(build_md_table(ARCH_VER_HEADER, ARCH_VER_SEPARATOR, rows))


def build_archs_params_table() -> str:
    rows = []
    for app in ARCHS_APPS:
        if app not in ARCHS_MAX_PARAMS:
            raise RuntimeError(f"max compression parameters not defined for {app}")
        params = ARCHS_MAX_PARAMS[app]
        if not params:
            raise RuntimeError(f"max compression parameters are empty for {app}")

        params_text = " ".join(str(param) for param in params)
        app = validate_cell(app, "archiver")
        params_text = validate_cell(params_text, "parameters")
        rows.append(f"|  {app}  |  {params_text}  |")

    return md_table_text(build_md_table(ARCH_PARAMS_HEADER, ARCH_PARAMS_SEPARATOR, rows))


def generatelog_archs() -> list[str]:
    return build_archs_table().split("\n")


def tblrow_fileprops(fname_full) -> str:
    fname = validate_cell(os.path.basename(fname_full), "file name")
    size = os.path.getsize(fname_full)
    md5 = file_md5(fname_full)
    return f"| {fname} | {size} | {md5} |"


def generatelog_src(original_files) -> list[str]:
    rows = []
    for src_file in original_files:
        rows.append(tblrow_fileprops(src_file))
    return build_md_table(FILEPROPS_HEADER, FILEPROPS_SEPARATOR, rows)


def gen_archshdrs() -> str:
    return "".join(item + " |" for item in ARCHS_APPS)


def gen_archsseps() -> str:
    return "".join("---|" for _ in ARCHS_APPS)


def generatelog_src_pck(archs) -> list[str]:
    header = "| File Name  | bin    | " + gen_archshdrs()
    separator = "|------------|--------|" + gen_archsseps()
    rows = []
    for item in archs:
        origfile = validate_cell(os.path.basename(item[0][0]), "file name")
        txt = "| " + origfile + " | " + str(os.path.getsize(item[0][0])) + " | "
        for filepck in item[1]:
            txt += str(os.path.getsize(filepck))
            txt += " |"
        rows.append(txt)
    return build_md_table(header, separator, rows)
