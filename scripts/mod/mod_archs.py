import re
import sys
from pathlib import Path

SCRIPTS_DIR = Path(__file__).resolve().parent.parent
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

from mod.mod_exec import run_command


# arj a -m1 "$1".arj "$1"
# 7z -mx9 a "$1".7z "$1"
# rar a -m5 "$1".rar "$1"
# zip -9 "$1".zip "$1"

# bzip2 -k -9 "$1"
# gzip -k -9 "$1"
# xz -k -9 "$1"
# lzma -k -9 "$1"

ARCHS_APPS = [
    "zip", "rar", "lzma", "7z", "xz",
    "zstd", "brotli", "bzip2", "gzip", "arj" ]


ARCHS_EXTS = [
    "zip", "rar", "lzma", "7z", "xz",
    "zst", "br", "bz2", "gz", "arj" ]


ARCHS_MAX_PARAMS = {
    "zip":    ["-9"],
    "rar":    ["-m5"],
    "lzma":   ["-9"],
    "7z":     ["-mx9"],
    "xz":     ["-9"],
    "zstd":   ["--ultra", "-22"],
    "brotli": ["-q", "11"],
    "bzip2":  ["-9"],
    "gzip":   ["-9"],
    "arj":    ["-jm"],
}


ARCH_CMDS = {
    "zip":   ["zip", "--version"],
    "rar":   ["rar"],
    "lzma":  ["lzma", "--version"],
    "7z":    ["7z", "i"],
    "xz":    ["xz", "--version"],
    "zst":   ["zstd", "--version"],
    "br":    ["brotli", "--version"],
    "bz2":   ["bzip2", "--version"],
    "gz":    ["gzip", "--version"],
    "arj":   ["arj"]
}

# ----------------------------------------------------------------------------------------------------------
def packexts(fname : "str") -> list:
    exts = [f".{ext}" for ext in ARCHS_EXTS]
    return exts

# ----------------------------------------------------------------------------------------------------------
def packcmds(fname : str, packnames : list[str]) -> list:
    cmd_zip    = [ "zip"        , *ARCHS_MAX_PARAMS["zip"]    , f"{fname}{packnames[0]}", fname]
    cmd_rar    = [ "rar"        , *ARCHS_MAX_PARAMS["rar"]    , "a"   , f"{fname}{packnames[1]}", fname]
    cmd_lzma   = [ "lzma"       , *ARCHS_MAX_PARAMS["lzma"]   , "-k"  , fname ]
    cmd_7z     = [ "7z"         , *ARCHS_MAX_PARAMS["7z"]     , "a"   , f"{fname}{packnames[3]}", fname]
    cmd_xz     = [ "xz"         , *ARCHS_MAX_PARAMS["xz"]     , "-k"  , fname ]
    cmd_zst    = [ "zstd"       , *ARCHS_MAX_PARAMS["zstd"]   , fname ]
    cmd_br     = [ "brotli"     , *ARCHS_MAX_PARAMS["brotli"] , fname ]
    cmd_bzip2  = [ "bzip2"      , *ARCHS_MAX_PARAMS["bzip2"]  , "-k"  , fname ]
    cmd_gzip   = [ "gzip"       , *ARCHS_MAX_PARAMS["gzip"]   , "-k"  , fname ]
    cmd_arj    = [ "arj"        , *ARCHS_MAX_PARAMS["arj"]    , "a"   , f"{fname}{packnames[9]}", fname]  # "-m1"

    arr = [
        cmd_zip,
        cmd_rar,
        cmd_lzma,
        cmd_7z,
        cmd_xz,
        cmd_zst,
        cmd_br,
        cmd_bzip2,
        cmd_gzip,
        cmd_arj ]
    return arr

# ----------------------------------------------------------------------------------------------------------
def get_info_arch(app: str) -> str:
    try:
        if app in ("rar", "7z"):
            # Эти утилиты печатают версию без аргументов
            result = run_command([app], timeout=3, merge_stderr=True)
            lines = result.stdout.strip().splitlines()
        else:
            # Общие флаги
            for flag in ["--version", "-v", "-V"]:
                result = run_command([app, flag], timeout=3, merge_stderr=True)
                if result.stdout:
                    lines = result.stdout.strip().splitlines()
                    break
            else:
                return "unknown"

        # Ищем строку с номером версии
        for line in lines:
            if re.search(r"\d+\.\d+", line):
                return line.strip()
        # Если ничего не нашли — вернём первую строку
        return lines[0] if lines else "unknown"

    except FileNotFoundError:
        return None
    except Exception as e:
        return f"error: {e}"

# ----------------------------------------------------------------------------------------------------------
def get_arr_info():
    ret = []
    for app in ARCHS_APPS:
        ver = get_info_arch(app)
        if ver == None:
            print(app, " - Not found !")
            return None
        if "error" in ver:
            print(ver)
            return None 
        ret.append(ver)
    return ret

# ----------------------------------------------------------------------------------------------------------
def get_arr_filtered_version( arr: list[str]):
    filtered = []
    for line in arr:
        match = re.search(r"\d+(?:\.\d+)+", line)
        if match:
            prefix = line.split(":")[0]
            version = match.group(0)
            filtered.append(f"{version}")

    return filtered

# ----------------------------------------------------------------------------------------------------------
if __name__ == "__main__":
    arrinfo = get_arr_info()
    if None == arrinfo:
        exit(1)
    for vermsg in arrinfo:
       print(f"{vermsg}")

