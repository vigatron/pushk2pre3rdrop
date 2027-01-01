# Project Scripts (`scripts/`) and Tests (`tests/`)

Auxiliary Python scripts for testing, table inspection/conversion, and benchmarks.
All scripts determine the project root relative to their own location
(`ROOT_DIR = parent(scripts/)`), so they can be run from any directory:

```bash
python3 scripts/<script_name>.py
```

Tests are run from the project root with `unittest`:

```bash
python3 -m unittest discover -s tests -v
python3 tests/test_all.py -v
```

Main directories: `examples/` — source files, `results/` — benchmark results,
`results_v1/`, `results_v2/` — split/merge test results for RDROP formats v1/v2,
`docs/` — Markdown reports, `build/` — built `pushk2pre3rdrop` binary.

## Tests (`tests/`)

| File | Purpose |
| --- | --- |
| `helper.py` | Shared helper functions for v1/v2 tests: path constants (`results_v1`, `results_v2`), table extensions (`.rdropv1.bin`, `.rdropv2.bin`), loading `scripts/examples.json`, CLI argument builders and run wrappers, v1/v2 header validation, MD5 calculation, results directory preparation |
| `test_all.py` | Unit tests (`unittest`) for CLI and core functionality: `-v`/`--version`, `-h`/`--help`, invocation without arguments, size/MD5 check of `example7b.bin` per `scripts/examples.json`, rejection of old positional syntax, argument error handling, auto-`count`, `-outlogfolder`, split → merge roundtrip, max blocksize roundtrip, `-laysmax 32` roundtrip, and split/merge roundtrips for all examples in both v1 and v2 |
| `test_split_v1.py` | Unit test (`unittest`) running `-split -fmtver 1` for all examples from `scripts/examples.json` into `results_v1/<example>_<blocksize>/`; checks return code, transformed file, `.rdropv1.bin` table, and v1 header (`laycount`). Run: `python3 tests/test_split_v1.py -v` |
| `test_merge_v1.py` | Unit test (`unittest`) running the full split v1 → merge v1 cycle for all examples into `results_v1/<example>_<blocksize>/`; checks return code, v1 header, restored file, and MD5 equality with the source. Run: `python3 tests/test_merge_v1.py -v` |
| `test_split_v2.py` | Unit test (`unittest`) running `-split -fmtver 2` for all examples into `results_v2/<example>_<blocksize>/`; checks return code, transformed file, `.rdropv2.bin` table, and v2 header (`laycount_exp`, `bsize_exp`, with `1 << bsize_exp == blocksize`). Run: `python3 tests/test_split_v2.py -v` |
| `test_merge_v2.py` | Unit test (`unittest`) running the full split v2 → merge v2 cycle for all examples into `results_v2/<example>_<blocksize>/`; checks return code, v2 header, restored file, and MD5 equality with the source. Run: `python3 tests/test_merge_v2.py -v` |
| `testdata/` | Reference artifacts for manual checks: `rdrp_tbl.bin`, `rdrp_tbl2.bin` (RDROP tables v1/v2) and `rdrp_out.log.txt` (table dump log) |

## Scripts (`scripts/`)

| File | Purpose |
| --- | --- |
| `pack_src.py` | Full benchmark pipeline: copies `*.bin` from `examples/` into separate `results/` subfolders, runs `-split` and `-merge` (with restore verification), packs source and transformed files with all archivers, and generates summary Markdown logs in `docs/generated/` |
| `genstat_pack_results.py` | Packs all archivers' transformed `-split` results (`-outfile`, `*d.*`) from `results/` and saves a report with archive sizes to `docs/generated/pack_results.md` |
| `genstat_pack_rdrop.py` | Packs all archivers' `-rdroptbl` tables from `results/` (default extension `.rdrop.bin`, configurable via `--tbl-ext`) and saves a report with archive sizes to `docs/generated/pack_rdrop.md` |
| `genstat_rdrop_sizes.py` | Builds a simple Markdown comparison table of RDROP table sizes v1 vs v2 from `results_v1/` and `results_v2/` (`*.rdropv1.bin` / `*.rdropv2.bin`) for inserting into `README.md`; prints to stdout or writes with `-o`/`--output` |
| `convert_rtbl_v1_to_v2.py` | Converts an RDROP table file from format v1 to v2: `python3 scripts/convert_rtbl_v1_to_v2.py <input_v1> <output_v2> [--bsize N]` (`--bsize` must be a power of two in `1..4096`, default `1`) |
| `dump_rtbl1.py` | Parses and dumps an RDROP v1 table file in the human-readable log format (`LAY #..`, premeta, meta, droptbl); prints to stdout or writes with `-o`/`--outfile` |
| `dump_rtbl2.py` | Parses and dumps an RDROP v2 table file (including `laycount_exp`/`bsize_exp` header and padding); prints to stdout or writes with `-o`/`--outfile` |
| `split/split_all.py` | Runs split for all examples from `scripts/examples.json` (block size and optional `laysmax` taken from configuration; sources verified by `size`/`md5` from metadata): creates `results/<base>_<blocksize>/`, runs `-split` and checks for result, `.rdrop.bin` table, and `.rdrop_log.txt`. Returns non-zero code if any file fails |
| `merge/merge_all.py` | Runs merge for all results prepared by `split/split_all.py` (per `scripts/examples.json`): restores `<name>r` into the same `results/` folder, `count` is calculated as `ceil(size / blocksize)`, checks restored file by `size`/`md5` against metadata from `scripts/examples.json`. Returns non-zero code if any file fails |
| `split/split_examples_example7.py` | Split `examples/example7b.bin` (blocksize 64) → `results/example7_64/example7bd.bin` + `.rdrop.bin` + `.rdrop_log.txt` |
| `split/split_examples_example7_partial.py` | Partial split of `examples/example7b.bin`: `offset=1152`, `count=1`, `blocksize=64` → `results/example7_partial_64/example7bd_partial.bin` + `.rdrop.bin` + `.rdrop_log.txt` |
| `split/split_examples_example8.py` | Split `examples/example8.bin` (blocksize 2048) → `results/example8_2048/example8d.bin` + `.rdrop.bin` + `.rdrop_log.txt` |
| `split/split_examples_example9.py` | Split `examples/example9b.bin` (blocksize 64) → `results/example9_64/example9bd.bin` + `.rdrop.bin` + `.rdrop_log.txt` |
| `split/split_examples_example10.py` | Split `examples/example10b.bin` (blocksize 64) → `results/example10_64/example10bd.bin` + `.rdrop.bin` + `.rdrop_log.txt` |
| `merge/merge_results_example7.py` | Merge `results/example7_64/example7bd.bin` + `.rdrop.bin` → `example7bdr.bin` with MD5 check against source |
| `merge/merge_results_example7_partial.py` | Merge partial result (`offset=1152`, `count=1`, `blocksize=64`) → `example7bd_partialr.bin` with MD5 check |
| `merge/merge_results_example8.py` | Merge `results/example8_2048/example8d.bin` (`count=8`, `blocksize=2048`) → `example8dr.bin` with MD5 check |
| `merge/merge_results_example9.py` | Merge `results/example9_64/example9bd.bin` (`count=256`, `blocksize=64`) → `example9bdr.bin` with MD5 check |
| `merge/merge_results_example10.py` | Merge `results/example10_64/example10bd.bin` (`count=256`, `blocksize=64`) → `example10bdr.bin` with MD5 check |
| `mod/mod_archs_params.py` | Generates `docs/generated/arch_params.md` — Markdown table "Archiver / Parameters" with maximum compression parameters from `mod.mod_archs.ARCHS_MAX_PARAMS` |
| `mod/mod_archs_table.py` | Generates `docs/generated/arch_ver.md` — Markdown table "Archiver / Version / Info" for archivers installed on the system |
| `mod/mod_archs.py` | Common module: archiver lists and extensions, compression parameters, pack commands (`packcmds`), version determination (`get_info_arch`, `get_arr_info`, `get_arr_filtered_version`). When run directly, prints archiver information |
| `mod/mod_cfgexamples.py` | Split/merge configurations (`CFGDROP_S`, `CFGDROP_M`) formed from `scripts/examples.json` (`offset=0`, `count=ceil(size/blocksize)`, `block_size`, optional `laysmax` for split), and helper functions: configuration lookup, `*.bin` list, copying and clearing the results directory |
| `mod/mod_examples.py` | Unified `scripts/examples.json` metadata loader: example lookup, `count` calculation, result name formation, and file verification by `size`/`md5` |
| `mod/mod_exec.py` | Unified parameter and utility launch module: path to `pushk2pre3rdrop`, CLI flag constants, argument building (`build_split_args`, `build_merge_args`), launch wrappers (`run_command`, `run_rdrop`, `run_split`, `run_merge`) |
| `mod/mod_fnames.py` | Formation of transformed (`*d`) and restored (`*r`) file names, `results/` subfolder preparation, search for result files and `*.rdrop.bin` tables |
| `mod/mod_gen_md_tbl.py` | Common Markdown table generation module: cell validation, table assembly, atomic write, archiver version/parameter tables and benchmark log tables |
| `mod/mod_glbdefs.py` | Global project paths (`ROOT_DIR`, `BUILD_DIR`, `EXMPLS_DIR`, `RESULTS_DIR`, `DOCS_DIR`) and source example list from `scripts/examples.json` |
| `mod/mod_logs.py` | Orchestration of Markdown benchmark log writing (`docs/generated/srcfiles.md`, `docs/generated/rtblfiles.md`, `docs/generated/transfiles.md`, `docs/generated/restored.md`, `docs/generated/origpacked.md`, `docs/generated/transbench.md`, `docs/generated/arch_ver.md`) with sizes and MD5 (table formation in `mod/mod_gen_md_tbl.py`) |
| `mod/mod_md5.py` | MD5 hash calculation for a file (`file_md5`, streaming read); used by logs, merge scripts, and tests |
| `mod/mod_pack.py` | Common function for packing files with all archivers (`pack_files`) returning the list of source files and created archives |
| `mod/mod_tmp.py` | Draft/archive of commented-out old tests and code fragments (contains no logic) |
