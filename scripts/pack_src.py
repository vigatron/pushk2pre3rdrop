import glob
import os

import mod.mod_glbdefs as glbdefs


from mod.mod_cfgexamples import find_config, copy_multiple_files
from mod.mod_cfgexamples import CFGDROP_S, CFGDROP_M
from mod.mod_cfgexamples import clean_results_folder

from mod.mod_exec import (
    CalledProcessError,
    TOOL_PATH,
    build_merge_args,
    build_split_args,
    run_rdrop,
)
from mod.mod_logs import generate_logs
from mod.mod_pack import pack_files

from mod.mod_fnames import transformed_files_names, restored_files_names
from mod.mod_fnames import step_prepare_results_folders


# 1) Sources Defined as EXAMPLES_FILES instead of Scan 'examples' folder
# 2) Move each example to dedicated folder in "results"


# ----------------------------------------------------------------------------------------------------------
# Process RDROP
# ----------------------------------------------------------------------------------------------------------

# ----------------------------------------------------------------------------------------------------------
def process_rdrop_split( source_fnames , transformed_tables, transformed_fnames ):

    print( "### R-DROP Split ###" )

    for idx in range(len(source_fnames)):
        src = source_fnames[idx]
        tbl = transformed_tables[idx]
        dst = transformed_fnames[idx]

        cfg = find_config(CFGDROP_S, src)
        if None == cfg:
            return False

        arr_cmd = build_split_args(
            src,
            tbl,
            dst,
            cfg[2],
            offset=cfg[0],
            count=cfg[1],
            laysmax=cfg[3] if len(cfg) > 3 else None,
        )
        print( "RDrop split " , src )
        try:
            run_rdrop(arr_cmd, echo=False, quiet=True, check=True)
        except CalledProcessError as e:
            print(f"Error while creating rdrop-table: {e}")
            return False
        except FileNotFoundError:
            print(TOOL_PATH, " utility not found. Make sure it is installed and in PATH.")
            return False

    print()
    return True

# ----------------------------------------------------------------------------------------------------------
def process_rdrop_merge( transformed_fnames , transformed_tables, restored_fnames ):

    print( "### R-DROP Merge ###" )

    for idx in range(len(transformed_fnames)):
        fname_trf = transformed_fnames[idx]
        fname_tbl = transformed_tables[idx]
        fname_rcv = restored_fnames[idx]

        cfg = find_config(CFGDROP_M, fname_trf)
        if None == cfg:
            return False

        arr_cmd = build_merge_args(
            fname_trf,
            fname_tbl,
            fname_rcv,
            cfg[2],
            offset=cfg[0],
            count=cfg[1],
        )

        print( "RDrop merge " , fname_trf )
        try:
            run_rdrop(arr_cmd, echo=False, quiet=True, check=True)
        except CalledProcessError as e:
            print(f"Error while creating rdrop-table: {e}")
            return False
        except FileNotFoundError:
            print(TOOL_PATH, " utility not found. Make sure it is installed and in PATH.")
            return False

    print()
    return True

# ----------------------------------------------------------------------------------------------------------
def process(src_dir, dst_dir):

    # Clear results
    clean_results_folder(dst_dir)

    # Scan original .bin files
    original_files = sorted(glob.glob(os.path.join(src_dir, "*.bin")))
    results_files = step_prepare_results_folders( original_files , dst_dir)
    copy_multiple_files(original_files,results_files)

    fnames_transformed = transformed_files_names( results_files )
    fnames_rdroptbls = [fname + ".rdrop.bin" for fname in fnames_transformed]
    fnames_restored = restored_files_names(fnames_transformed)

    # print( "\n###", source_fnames )
    # print( "\n###", fnames_rdroptbls )
    # print( "\n###", fnames_transformed )
    # print( "\n###", fnames_restored )

    # RDROP Transform
    result_rdrop_s = process_rdrop_split( results_files , fnames_rdroptbls, fnames_transformed )
    if not result_rdrop_s:
        print( "RDrop split ERROR !")
        return False

    # Restore from RDROP
    result_rdrop_m = process_rdrop_merge( fnames_transformed, fnames_rdroptbls, fnames_restored )
    if not result_rdrop_m:
        print( "RDrop merge ERROR !")
        return False

    # Pack original
    original_archs = pack_files(results_files)

    # Pack transformed
    transformed_archs = pack_files(fnames_transformed)

    # Generate Logs
    generate_logs(
        glbdefs.DOCS_DIR,
        original_files,
        fnames_rdroptbls,
        fnames_transformed,
        fnames_restored,
        original_archs,
        transformed_archs )
    
    return True

    # Restored

# ----------------------------------------------------------------------------------------------------------
def printvars():
    print( "LOCAL_DIR   : ", glbdefs.LOCAL_DIR )
    print( "ROOT_DIR    : ", glbdefs.ROOT_DIR  )
    print( "BUILD_DIR   : ", glbdefs.BUILD_DIR )
    print( "EXMPLS_DIR  : ", glbdefs.EXMPLS_DIR )
    print( "RESULTS_DIR : ", glbdefs.RESULTS_DIR )
    print( "DOCS_DIR    : ", glbdefs.DOCS_DIR )
    print()


# ----------------------------------------------------------------------------------------------------------
if __name__ == "__main__":
    printvars()
    process(glbdefs.EXMPLS_DIR , glbdefs.RESULTS_DIR )
