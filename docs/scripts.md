# Project Scripts (`scripts/`)

Auxiliary Python scripts for testing, table generation, and benchmarks.
All scripts determine the project root relative to their own location
(`ROOT_DIR = parent(scripts/)`), so they can be run from any directory:

```bash
python3 scripts/<script_name>.py
```

Main directories: `examples/` — source files, `results/` — results,
`docs/` — Markdown reports, `build/` — built `pushk2pre3rdrop` binary.

## File Table

| File | Purpose |
| --- | --- |
| `tests/test1.py` | Unit tests (`unittest`) for CLI and core functionality: `-v`/`--version`, `-h`/`--help`, invocation without arguments, size/MD5 check of `example7b.bin` per `scripts/examples.json`, rejection of old positional syntax, argument error handling, auto-`count`, `-outlogfolder`, roundtrip split → merge, roundtrip with `-laysmax 32`. Run: `python3 tests/test1.py -v` |
| `tests/test_split.py` | Unit test (`unittest`) running `scripts/split/split_all.py` and checking successful return code and no errors (`failed: 0`). Run: `python3 tests/test_split.py -v` |
| `tests/test_merge.py` | Unit test (`unittest`) running `scripts/merge/merge_all.py` and checking successful return code, `failed: 0`, and `MD5 OK`. Requires prior run of `tests/test_split.py` (or `scripts/split/split_all.py`). Run: `python3 tests/test_merge.py -v` |
| `pack_src.py` | Full benchmark pipeline: copies `*.bin` from `examples/` into separate `results/` subfolders, runs `-split` and `-merge` (with restore verification), packs source and transformed files with all archivers, and generates summary Markdown logs in `docs/` |
| `genstat_pack_results.py` | Packs all archivers' transformed `-split` results (`-outfile`, `*d.*`) from `results/` and saves a report with archive sizes to `docs/generated/pack_results.md` |
| `genstat_pack_rdrop.py` | Packs all archivers' `-rdroptbl` tables (`*.rdrop.bin`) from `results/` and saves a report with archive sizes to `docs/generated/pack_rdrop.md` |
| `split/split_all.py` | Runs split for all examples from `scripts/examples.json` (block size taken from configuration; sources verified by `size`/`md5` from metadata): creates `results/<base>_<blocksize>/`, runs `-split` and checks for result, `.rdrop.bin` table, and `.rdrop_log.txt`. Returns non-zero code if any file fails |
| `merge/merge_all.py` | Runs merge for all results prepared by `split/split_all.py` (per `scripts/examples.json`): restores `<name>r` into the same `results/` folder, `count` is calculated as `ceil(size / blocksize)`, checks size and MD5 of restored file against metadata from `scripts/examples.json`. Returns non-zero code if any file fails |
| `split/split_examples_example7.py` | Split `examples/example7b.bin` (blocksize 64) → `results/example7_64/example7bd.bin` + `.rdrop.bin` |
| `split/split_examples_example7_partial.py` | Partial split of `examples/example7b.bin`: `offset=1152`, `count=1`, `blocksize=64` → `results/example7_partial_64/example7bd_partial.bin` |
| `split/split_examples_example8.py` | Split `examples/example8.bin` (blocksize 2048) → `results/example8_2048/example8d.bin` |
| `split/split_examples_example9.py` | Split `examples/example9b.bin` (blocksize 64) → `results/example9_64/example9bd.bin` |
| `split/split_examples_example10.py` | Split `examples/example10b.bin` (blocksize 64) → `results/example10_64/example10bd.bin` |
| `merge/merge_results_example7.py` | Merge `results/example7_64/example7bd.bin` + `.rdrop.bin` → `example7bdr.bin` with MD5 check against source |
| `merge/merge_results_example7_partial.py` | Merge partial result (`offset=1152`, `count=1`, `blocksize=64`) → `example7bd_partialr.bin` with MD5 check |
| `merge/merge_results_example8.py` | Merge `results/example8_2048/example8d.bin` (`count=8`, `blocksize=2048`) → `example8dr.bin` with MD5 check |
| `merge/merge_results_example9.py` | Merge `results/example9_64/example9bd.bin` (`count=256`, `blocksize=64`) → `example9bdr.bin` with MD5 check |
| `merge/merge_results_example10.py` | Merge `results/example10_64/example10bd.bin` (`count=256`, `blocksize=64`) → `example10bdr.bin` with MD5 check |
| `mod/mod_archs_params.py` | Generates `docs/generated/arch_params.md` — Markdown table "Archiver / Parameters" with maximum compression parameters from `mod.mod_archs.ARCHS_MAX_PARAMS` |
| `mod/mod_archs_table.py` | Generates `docs/generated/arch_ver.md` — Markdown table "Archiver / Version / Info" for archivers installed on the system |
| `mod/mod_archs.py` | Common module: archiver lists and extensions, compression parameters, pack commands (`packcmds`), version determination (`get_info_arch`, `get_arr_info`, `get_arr_filtered_version`). When run directly, prints archiver information |
| `mod/mod_cfgexamples.py` | Split/merge configurations (`CFGDROP_S`, `CFGDROP_M`) formed from `scripts/examples.json` (`size`/`block_size`/`laysmax`), and helper functions: configuration lookup, `*.bin` list, copying and clearing the results directory |
| `mod/mod_examples.py` | Unified `scripts/examples.json` metadata loader: example lookup, `count` calculation, result name formation, and file verification by `size`/`md5` |
| `mod/mod_exec.py` | Unified parameter and utility launch module: path to `pushk2pre3rdrop`, CLI flag constants, argument building (`build_split_args`, `build_merge_args`), launch wrappers (`run_command`, `run_rdrop`, `run_split`, `run_merge`) |
| `mod/mod_fnames.py` | Formation of transformed (`*d`) and restored (`*r`) file names, `results/` subfolder preparation, search for result files and `*.rdrop.bin` tables |
| `mod/mod_gen_md_tbl.py` | Common Markdown table generation module: cell validation, table assembly, atomic write, archiver version/parameter tables and benchmark log tables |
| `mod/mod_glbdefs.py` | Global project paths (`ROOT_DIR`, `BUILD_DIR`, `EXMPLS_DIR`, `RESULTS_DIR`, `DOCS_DIR`) and source example list from `scripts/examples.json` |
| `mod/mod_logs.py` | Orchestration of Markdown benchmark log writing (`docs/generated/srcfiles.md`, `docs/generated/rtblfiles.md`, `docs/generated/transfiles.md`, `docs/generated/restored.md`, `docs/generated/origpacked.md`, `docs/generated/transbench.md`, `docs/generated/arch_ver.md`) with sizes and MD5 (table formation in `mod/mod_gen_md_tbl.py`) |
| `mod/mod_md5.py` | MD5 hash calculation for a file (`file_md5`, streaming read); used by logs, merge scripts, and tests |
| `mod/mod_pack.py` | Common function for packing files with all archivers (`pack_files`) returning the list of source files and created archives |
| `mod/mod_tmp.py` | Draft/archive of commented-out old tests and code fragments (contains no logic) |
