"""Общие helper-функции для тестов форматов RDROP v1 и v2.

Интерпретируются как обычный модуль из пакета tests/.
Все импорты из scripts/mod/* возможны thanks к добавлению SCRIPTS_DIR в sys.path.
"""
import os
import shutil
import subprocess
import sys

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCRIPTS_DIR = os.path.join(ROOT_DIR, "scripts")
TOOL_PATH = os.path.join(ROOT_DIR, "build", "pushk2pre3rdrop")
EXAMPLES_JSON = os.path.join(SCRIPTS_DIR, "examples.json")
RESULTS_V1_DIR = os.path.join(ROOT_DIR, "results_v1")
RESULTS_V2_DIR = os.path.join(ROOT_DIR, "results_v2")

# Расширения файлов таблиц RDROP по форматам
RDROP_TBL_EXT_V1 = ".rdropv1.bin"
RDROP_TBL_EXT_V2 = ".rdropv2.bin"


def rdrop_tbl_path_v1(transformed):
    """Путь к файлу таблицы RDROP v1 для трансформированного файла."""
    return transformed + RDROP_TBL_EXT_V1


def rdrop_tbl_path_v2(transformed):
    """Путь к файлу таблицы RDROP v2 для трансформированного файла."""
    return transformed + RDROP_TBL_EXT_V2

if SCRIPTS_DIR not in sys.path:
    sys.path.insert(0, SCRIPTS_DIR)

from mod.mod_exec import (  # noqa: E402
    FLAG_BLOCKSIZE,
    FLAG_COUNT,
    FLAG_LAYSMAX,
    FLAG_INFILE,
    FLAG_MERGE,
    FLAG_OUTFILE,
    FLAG_RDROPTBL,
    FLAG_SPLIT,
)
from mod.mod_examples import (  # noqa: E402
    example_count,
    load_examples,
)
from mod.mod_md5 import file_md5  # noqa: E402


def load_examples_v1():
    """Загрузить список примеров из scripts/examples.json."""
    return load_examples()


def example_src_path(example_name):
    """Полный путь к исходному файлу примера в examples/."""
    return os.path.join(ROOT_DIR, "examples", example_name)


def _build_args(command, infile, rdroptbl, outfile, blocksize, fmtver,
                *, count=None, laysmax=None):
    """Собрать аргументы CLI для split/merge с заданным -fmtver."""
    args = [
        command,
        FLAG_INFILE, str(infile),
        FLAG_RDROPTBL, str(rdroptbl),
        FLAG_OUTFILE, str(outfile),
        FLAG_BLOCKSIZE, str(blocksize),
        "-fmtver", str(fmtver),
    ]
    if count is not None:
        args += [FLAG_COUNT, str(count)]
    if laysmax is not None:
        args += [FLAG_LAYSMAX, str(laysmax)]
    return args


def build_split_args_v1(infile, rdroptbl, outfile, blocksize, *, count=None, laysmax=None):
    """Собрать аргументы CLI для split с -fmtver 1 (стандартный формат v1)."""
    return _build_args(
        FLAG_SPLIT, infile, rdroptbl, outfile, blocksize, 1,
        count=count, laysmax=laysmax,
    )


def build_merge_args_v1(infile, rdroptbl, outfile, blocksize, *, count=None):
    """Собрать аргументы CLI для merge с -fmtver 1 (стандартный формат v1)."""
    return _build_args(
        FLAG_MERGE, infile, rdroptbl, outfile, blocksize, 1,
        count=count,
    )


def build_split_args_v2(infile, rdroptbl, outfile, blocksize, *, count=None, laysmax=None):
    """Собрать аргументы CLI для split с -fmtver 2 (формат v2)."""
    return _build_args(
        FLAG_SPLIT, infile, rdroptbl, outfile, blocksize, 2,
        count=count, laysmax=laysmax,
    )


def build_merge_args_v2(infile, rdroptbl, outfile, blocksize, *, count=None):
    """Собрать аргументы CLI для merge с -fmtver 2 (формат v2)."""
    return _build_args(
        FLAG_MERGE, infile, rdroptbl, outfile, blocksize, 2,
        count=count,
    )


def run_rdrop(args, *, cwd=None, echo=False):
    """Запустить бинарник pushk2pre3rdrop с данными аргументами."""
    cmd = [TOOL_PATH, *args]
    if echo:
        print("Run:", " ".join(cmd))
    return subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)


def run_split_v1(infile, rdroptbl, outfile, blocksize, *, count=None, laysmax=None, cwd=None, echo=False):
    """Запустить split с форматом v1 (-fmtver 1)."""
    return run_rdrop(
        build_split_args_v1(infile, rdroptbl, outfile, blocksize, count=count, laysmax=laysmax),
        cwd=cwd, echo=echo,
    )


def run_merge_v1(infile, rdroptbl, outfile, blocksize, *, count=None, cwd=None, echo=False):
    """Запустить merge с форматом v1 (-fmtver 1)."""
    return run_rdrop(
        build_merge_args_v1(infile, rdroptbl, outfile, blocksize, count=count),
        cwd=cwd, echo=echo,
    )


def run_split_v2(infile, rdroptbl, outfile, blocksize, *, count=None, laysmax=None, cwd=None, echo=False):
    """Запустить split с форматом v2 (-fmtver 2)."""
    return run_rdrop(
        build_split_args_v2(infile, rdroptbl, outfile, blocksize, count=count, laysmax=laysmax),
        cwd=cwd, echo=echo,
    )


def run_merge_v2(infile, rdroptbl, outfile, blocksize, *, count=None, cwd=None, echo=False):
    """Запустить merge с форматом v2 (-fmtver 2)."""
    return run_rdrop(
        build_merge_args_v2(infile, rdroptbl, outfile, blocksize, count=count),
        cwd=cwd, echo=echo,
    )


def assert_rc_ok(result, msg=""):
    """Проверить returncode == 0, иначе поднять AssertionError с выводом."""
    output = result.stdout + result.stderr
    if result.returncode != 0:
        raise AssertionError(f"{msg}\n{output}")
    return output


def validate_v1_header(path):
    """Проверить 1-байтовый заголовок таблицы v1 (laycount).

    Возвращает laycount. Допустимые значения: 1..32.
    """
    with open(path, "rb") as f:
        header = f.read(1)
    if len(header) != 1:
        raise AssertionError(f"V1 header too short: {path}")
    laycount = header[0]
    if not (1 <= laycount <= 32):
        raise AssertionError(f"Invalid laycount={laycount} in {path}")
    return laycount


def validate_v2_header(path):
    """Проверить 2-байтовый заголовок таблицы v2 (laycount_exp, bsize_exp).

    Возвращает (laycount_exp, bsize_exp). Допустимые диапазоны:
    laycount_exp in 0..5, bsize_exp in 0..12.
    """
    with open(path, "rb") as f:
        header = f.read(2)
    if len(header) != 2:
        raise AssertionError(f"V2 header too short: {path}")
    laycount_exp = header[0]
    bsize_exp = header[1]
    if not (0 <= laycount_exp <= 5):
        raise AssertionError(f"Invalid laycount_exp={laycount_exp} in {path}")
    if not (0 <= bsize_exp <= 12):
        raise AssertionError(f"Invalid bsize_exp={bsize_exp} in {path}")
    return laycount_exp, bsize_exp


def ensure_results_v1_dir():
    """Создать (очистив при наличии) папку results_v1 и вернуть её путь."""
    if os.path.exists(RESULTS_V1_DIR):
        shutil.rmtree(RESULTS_V1_DIR)
    os.makedirs(RESULTS_V1_DIR, exist_ok=True)
    return RESULTS_V1_DIR


def ensure_results_v2_dir():
    """Создать (очистив при наличии) папку results_v2 и вернуть её путь."""
    if os.path.exists(RESULTS_V2_DIR):
        shutil.rmtree(RESULTS_V2_DIR)
    os.makedirs(RESULTS_V2_DIR, exist_ok=True)
    return RESULTS_V2_DIR
