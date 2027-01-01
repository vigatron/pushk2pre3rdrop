import os
import re
import shutil

from mod.mod_archs import ARCHS_EXTS
from mod.mod_examples import load_examples

# ----------------------------------------------------------------------------------------------------------
def transformed_files_names( src_files : list[str]) -> list[str] :
    modified_files = []
    for f in src_files:
        name, ext = os.path.splitext(f)  # разделяем имя и расширение
        modified_files.append(name + "d" + ext)
    return modified_files

# ----------------------------------------------------------------------------------------------------------
def restored_files_names( src_files : list[str]) -> list[str] :
    modified_files = []
    for f in src_files:
        name, ext = os.path.splitext(f)  # разделяем имя и расширение
        modified_files.append(name + "r" + ext)
    return modified_files

# ----------------------------------------------------------------------------------------------------------
def _walk_files(folder : str):
    for root, dirs, files in os.walk(folder):
        dirs.sort()
        for fname in sorted(files):
            yield os.path.join(root, fname)

# ----------------------------------------------------------------------------------------------------------
def find_result_files(results_dir : str) -> list[str]:
    source_names = {example["name"] for example in load_examples()}
    archive_exts = {f".{ext}" for ext in ARCHS_EXTS}

    result_files = []
    for path in _walk_files(results_dir):
        name = os.path.basename(path)
        if name.startswith("."):
            continue
        if name.endswith(".rdrop.bin") or name.endswith(".rdrop_log.txt"):
            continue
        if re.search(r"_tbl_\d+\.bin$", name):
            continue

        stem, ext = os.path.splitext(name)
        if ext.lower() in archive_exts:
            continue
        if name in source_names:
            continue

        # Skip restored files (*r.*) when the corresponding transformed file exists
        if stem.endswith("r"):
            transformed = os.path.join(os.path.dirname(path), stem[:-1] + ext)
            if os.path.isfile(transformed):
                continue

        result_files.append(path)

    return result_files

# ----------------------------------------------------------------------------------------------------------
def find_rdrop_table_files(results_dir : str, ext : str = ".rdrop.bin") -> list[str]:
    return [
        path for path in _walk_files(results_dir)
        if os.path.basename(path).endswith(ext)
    ]

# ----------------------------------------------------------------------------------------------------------
def step_prepare_results_folders( arr_original_files , dst_dir ):

    # Prepare results folder
    shutil.rmtree('results')
    os.mkdir('results')

    # Create subfolders
    r = []
    for file in arr_original_files:
        basefile = os.path.basename(file)
        dst_folder = os.path.join(dst_dir, basefile )
        os.mkdir(dst_folder)
        dst_file = os.path.join(dst_folder,basefile)
        r.append(dst_file)

    return r
