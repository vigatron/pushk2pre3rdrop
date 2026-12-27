import os
import glob
import shutil

from mod.mod_examples import example_count, load_examples, result_names


def _build_configs():
    cfg_split = []
    cfg_merge = []
    for example in load_examples():
        example_name = example["name"]
        blocksize = int(example["block_size"])
        count = example_count(example)

        split_config = [0, count, blocksize]
        if "laysmax" in example:
            split_config.append(int(example["laysmax"]))
        cfg_split.append([example_name, split_config])

        _, transformed_name = result_names(example_name, str(blocksize))
        cfg_merge.append([transformed_name, [0, count, blocksize]])

    return cfg_split, cfg_merge


# Config tuple: [ offset, count, blocksize, laysmax? ]
CFGDROP_S, CFGDROP_M = _build_configs()


def getFilesInFolder( folder : str ):
    bin_files = glob.glob(os.path.join(folder, "*.bin"))
    return bin_files

def find_config( arrcfg, example_fname ):
    basefname = os.path.basename( example_fname )
    for name, config in arrcfg:
        if name == basefname:
            return config
    return None

def clean_results_folder( folder ):
    for filename in os.listdir(folder):
        file_path = os.path.join(folder, filename)
        if os.path.isfile(file_path):
            os.remove(file_path)
        else:
            shutil.rmtree(file_path)

def copy_multiple_files( arr_src_file : list[str], arr_dst_files : list[str]):
    # Copy *.bin files to 'results/[dedicated]/*' folder
    for src, dst in zip(arr_src_file, arr_dst_files):
        shutil.copy2(src, dst)
