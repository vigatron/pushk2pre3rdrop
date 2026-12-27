import os

from mod.mod_archs import ARCHS_EXTS, packcmds, packexts
from mod.mod_exec import CalledProcessError, run_command


# ----------------------------------------------------------------------------------------------------------
def pack_files(src_files: list[str]):
    r = []
    # pack each file
    for fname_bin in src_files:
        print("Multipack : ", fname_bin)
        arrexts = packexts(os.path.basename(fname_bin))
        arrcmds = packcmds(os.path.basename(fname_bin), arrexts)

        for arrcmd in arrcmds:
            # print( arrcmd )
            rundir = os.path.dirname(fname_bin)
            try:
                run_command(arrcmd, check=True, cwd=rundir, quiet=True)
            except CalledProcessError as e:
                print(f"Error while creating archive: {e}")
            except FileNotFoundError:
                print(arrcmd)
                print("utility not found. Make sure it is installed and in PATH.")

        r.append([[fname_bin], [f"{fname_bin}.{ext}" for ext in ARCHS_EXTS]])
        # print("* Done *\n")

    return r
