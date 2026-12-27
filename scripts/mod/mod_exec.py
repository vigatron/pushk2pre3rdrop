import os
import subprocess

from mod.mod_glbdefs import BUILD_DIR


CalledProcessError = subprocess.CalledProcessError

TOOL_NAME = "pushk2pre3rdrop"
TOOL_PATH = os.path.join(BUILD_DIR, TOOL_NAME)

FLAG_SPLIT = "-split"
FLAG_MERGE = "-merge"
FLAG_INFILE = "-infile"
FLAG_RDROPTBL = "-rdroptbl"
FLAG_OUTFILE = "-outfile"
FLAG_BLOCKSIZE = "-blocksize"
FLAG_OFFSET = "-offset"
FLAG_COUNT = "-count"
FLAG_LAYSMAX = "-laysmax"
FLAG_OUTLOGFOLDER = "-outlogfolder"

FLAGS_VERSION = ("-v", "--version")
FLAGS_HELP = ("-h", "--help")


def tool_exists() -> bool:
    return os.path.isfile(TOOL_PATH)


def build_split_args(
    infile,
    rdroptbl,
    outfile,
    blocksize,
    *,
    offset=None,
    count=None,
    laysmax=None,
    outlogfolder=None,
) -> list[str]:
    args = [
        FLAG_SPLIT,
        FLAG_INFILE, str(infile),
        FLAG_RDROPTBL, str(rdroptbl),
        FLAG_OUTFILE, str(outfile),
        FLAG_BLOCKSIZE, str(blocksize),
    ]
    if offset is not None:
        args += [FLAG_OFFSET, str(offset)]
    if count is not None:
        args += [FLAG_COUNT, str(count)]
    if laysmax is not None:
        args += [FLAG_LAYSMAX, str(laysmax)]
    if outlogfolder is not None:
        args += [FLAG_OUTLOGFOLDER, str(outlogfolder)]
    return args


def build_merge_args(
    infile,
    rdroptbl,
    outfile,
    blocksize,
    *,
    offset=None,
    count=None,
) -> list[str]:
    args = [
        FLAG_MERGE,
        FLAG_INFILE, str(infile),
        FLAG_RDROPTBL, str(rdroptbl),
        FLAG_OUTFILE, str(outfile),
        FLAG_BLOCKSIZE, str(blocksize),
    ]
    if offset is not None:
        args += [FLAG_OFFSET, str(offset)]
    if count is not None:
        args += [FLAG_COUNT, str(count)]
    return args


def run_command(
    cmd,
    *,
    cwd=None,
    timeout=None,
    check=False,
    capture=True,
    quiet=False,
    merge_stderr=False,
):
    kwargs = {}
    if quiet:
        kwargs["stdout"] = subprocess.DEVNULL
        kwargs["stderr"] = subprocess.DEVNULL
    elif merge_stderr:
        kwargs["stdout"] = subprocess.PIPE
        kwargs["stderr"] = subprocess.STDOUT
        kwargs["text"] = True
    elif capture:
        kwargs["capture_output"] = True
        kwargs["text"] = True
    return subprocess.run(cmd, cwd=cwd, timeout=timeout, check=check, **kwargs)


def run_rdrop(
    args,
    *,
    cwd=None,
    echo=True,
    quiet=False,
    check=False,
    report_failure=True,
):
    cmd = [TOOL_PATH, *args]
    if echo:
        print("Run:", " ".join(cmd))
    result = run_command(cmd, cwd=cwd, check=check, quiet=quiet)
    if report_failure and not quiet and result.returncode != 0:
        if result.stdout:
            print(result.stdout, end="" if result.stdout.endswith("\n") else "\n")
        if result.stderr:
            print(result.stderr, end="" if result.stderr.endswith("\n") else "\n")
    return result


def run_split(
    infile,
    rdroptbl,
    outfile,
    blocksize,
    *,
    offset=None,
    count=None,
    laysmax=None,
    outlogfolder=None,
    cwd=None,
    echo=True,
    quiet=False,
    check=False,
    report_failure=True,
):
    args = build_split_args(
        infile,
        rdroptbl,
        outfile,
        blocksize,
        offset=offset,
        count=count,
        laysmax=laysmax,
        outlogfolder=outlogfolder,
    )
    return run_rdrop(
        args,
        cwd=cwd,
        echo=echo,
        quiet=quiet,
        check=check,
        report_failure=report_failure,
    )


def run_merge(
    infile,
    rdroptbl,
    outfile,
    blocksize,
    *,
    offset=None,
    count=None,
    cwd=None,
    echo=True,
    quiet=False,
    check=False,
    report_failure=True,
):
    args = build_merge_args(
        infile,
        rdroptbl,
        outfile,
        blocksize,
        offset=offset,
        count=count,
    )
    return run_rdrop(
        args,
        cwd=cwd,
        echo=echo,
        quiet=quiet,
        check=check,
        report_failure=report_failure,
    )
