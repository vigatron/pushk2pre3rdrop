
# PUSHK Archiver: representation-first compression filter `rdrop`


[![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![Version](https://img.shields.io/badge/version-0.2.1-blue.svg)](README.md)
[![CMake](https://img.shields.io/badge/CMake-3.16+-green.svg)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Author](https://img.shields.io/badge/Author-Viktor%20Glebov-blue.svg)](https://github.com/vigatron)
[![Date](https://img.shields.io/badge/Date-2026-blue.svg)](https://github.com/vigatron/pushk2pre3rdrop)


**Filter name** `pushk2pre3rdrop`  

**Author** V01G04A81 Viktor Glebov


---

## Description

`pushk2pre3rdrop` — representation-first compression filter `rdrop` for the PUSHK archiver.  
It splits an input file into an RDROP transformation table and a transformed file (`-split` mode), and restores the original file from them (`-merge` mode).

---

## Usage

```bash
pushk2pre3rdrop -split -infile <file_name_input> -rdroptbl <file_name_rdroptbl> -outfile <file_name_output> \
                [-count <count>] -blocksize <block_size> [-offset <start_offset>] [-laysmax <laysmax>] [-fmtver <format_version>] \
                [-outlogfolder <log_folder>] [-quiet]

pushk2pre3rdrop -merge -infile <file_name_input> -rdroptbl <file_name_rdroptbl> -outfile <file_name_output> \
                -count <count> -blocksize <block_size> [-offset <start_offset>] [-fmtver <format_version>] [-quiet]

pushk2pre3rdrop -v | --version
pushk2pre3rdrop -h | --help
```

### Command Line Parameters

| Parameter            | Description |
|---------------------|-------------|
| `-split`, `-merge`  | Operation mode: split or merge (mutually exclusive, one required) |
| `-infile`           | Path to input file (required) |
| `-rdroptbl`         | Path to RDROP table file (required) |
| `-outfile`          | Path to output file (required) |
| `-offset`           | Start offset in bytes, default `0` |
| `-count`            | Number of blocks to process, `1..256`; for `-split`, `0` or omitted = auto-calculate from file size (`-merge` requires explicit `1..256`) |
| `-blocksize`        | Size of each block in bytes, `1..16384` (max 16 KiB, required) |
| `-laysmax`          | Maximum number of RDROP layers for split, `1..32`, default `16` (`-split` only) |
| `-fmtver`           | RDROP table format version: `1` = std, `2` = fpga, default `1` (both `-split` and `-merge`) |
| `-outlogfolder`     | Folder for split logs and unpacked layer tables, default: next to `-outfile` (`-split` only) |
| `-quiet`            | Suppress all debug output (RDBG console + log file) |
| `-v`, `--version`   | Print version and exit |
| `-h`, `--help`      | Print version and usage and exit |

### RDROP Table Format Versions (`-fmtver`)

| Version | Description | Header | Block size | Notes |
|---------|-------------|--------|------------|-------|
| `1` (std) | Standard format | 1 byte: layer count | `1..16384` (required) | Zero-stripping, no padding |
| `2` (fpga) | FPGA-friendly format | 2 bytes: `laycount_exp`, `bsize_exp` | power of 2, `1..4096` | Zero-stripping + 16-bit alignment padding; `-blocksize` and `-count` optional for `-merge` (read from header / file size) |

- **v1** — classic RDROP table format. Header: 1 byte (`laycount`). Layers are written without alignment.
- **v2** — format oriented towards hardware implementation (FPGA). Header: 2 bytes (`laycount_exp`, `bsize_exp`, where `laycount = 1 << laycount_exp`, `bsize = 1 << bsize_exp`). After fields `meta` and `vals` of each layer, a 1-byte padding (zero) is added when length is odd, so each layer starts at an even offset.

Detailed specification: [docs/format/format_v1.md](docs/format/format_v1.md) and [docs/format/format_v2.md](docs/format/format_v2.md).

Example of v2 usage:

```bash
pushk2pre3rdrop -split -infile data.bin -rdroptbl data.rdrop.bin -outfile data.out.bin -blocksize 64 -fmtver 2
pushk2pre3rdrop -merge -infile data.out.bin -rdroptbl data.rdrop.bin -outfile data.restored.bin -fmtver 2
```

Note: for v2, `-blocksize` and `-count` are not required to be specified for `-merge` — block size and number of blocks are read from the table header and file size. If specified, they must match the table header and file size.



### Build

```
git clone --recurse-submodules https://github.com/vigatron/pushk2pre3rdrop
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j
```

### Example

example:

```
pushk2pre3rdrop -split -infile example10b.bin -rdroptbl example10bd.bin.rdrop.bin -outfile example10bd.bin -offset 0 -count 256 -blocksize 64
```

where :


| Parameter / Value                 | Description |
|----------------------------------|-------------|
| `-split`                         | Split command |
| `example10b.bin`                 | Source file |
| `example10bd.bin.rdrop.bin`      | Output RDROP table file name |
| `example10bd.bin`                | Output transformed file name |
| `0`                              | Offset |
| `256`                            | Count |
| `64`                             | Block size |


---

## External Dependencies

External libraries are provided as git submodules in `src/extmods/` (read-only — do not edit):

| Library | Version | Link | CMake target |
| --- | --- | --- | --- |
| vhlibplatform | 0.5.0 | <https://github.com/vigatron/vhlibplatform> | `vhlib_platform` |
| vhlibargs | 0.2.1 | <https://github.com/vigatron/vhlibargs> | `vhlib_args` |
| vhlibfsys | 0.1.4 | <https://github.com/vigatron/vhlibfsys> | `vhlib_fsys` |

| Library | Purpose |
| --- | --- |
| vhlibplatform | Platform utilities: `verr`/`vok`/`verrmsg`, `VHBits`, assertions, constants |
| vhlibargs | Header-only C++17 command-line arguments parser (`argsparser.hpp`) |
| vhlibfsys | Filesystem helpers and 64-bit binary file I/O (`VHFile`, `VHFSYS`) |

Clone with `git clone --recurse-submodules …` or fetch them with `git submodule update --init --recursive`. See [docs/extmods.md](docs/extmods.md) for details.

---

## Tests

| Preview                                     | File            | Author     |
| ------------------------------------------- | --------------- | ---------- |
| <img src="docs/example7.png" width="600">   | `example7b.bin`  | V01G04A81  |
| <img src="docs/example8.png" width="600">   | `example8.bin`   | V01G04A81  |
| <img src="docs/example9.png" width="600">   | `example9b.bin`  | V01G04A81  |
| <img src="docs/example10.png" width="600">  | `example10b.bin` | V01G04A81  |

### Utility scripts

Helper scripts for tests, benchmarks and table generation are located in `scripts/` and described in [docs/scripts.md](docs/scripts.md).

---
## 🔄 Data Flow

---
### Encoding (Split mode)
📁 **OriginalFile** is split according to *filter configuration parameters* into:

➡️ `RDropTable + TransformedFile`

---

### Decoding (Merge mode)
📁 **OriginalFile** can be fully restored from:

⬅️ `RDropTable + TransformedFile`

using the same *filter configuration parameters*.


---

### Pipeline Results

| Input file        | Operation | Config / Mode        | Output file(s) |
|------------------|----------|----------------------|----------------|
| example7.bin     | [move]   | cl_filter_b.yaml     | example7b.bin |
| example7b.bin    | [rdrop]  | 64                   | example7bd.bin + example7bd.bin.rdrop.bin |
| example8.bin     | [rdrop]  | 2048                 | example8d.bin + example8d.bin.rdrop.bin |
| example8d.bin    | [move]   | cl_filter_b.yaml     | example8db.bin |
| example9.bin     | [move]   | cl_filter_b.yaml     | example9b.bin |
| example9b.bin    | [rdrop]  | 64                   | example9bd.bin + example9bd.bin.rdrop.bin |
| example10.bin    | [move]   | cl_filter_b.yaml     | example10b.bin |
| example10b.bin   | [rdrop]  | 64                   | example10bd.bin + example10bd.bin.rdrop.bin |

---

### Archiving Tools

Table sources: [docs/generated/arch_ver.md](docs/generated/arch_ver.md), [docs/generated/arch_params.md](docs/generated/arch_params.md).

|  Archiver  |  Version  |  Info  |
|--------|-----------|--------|
|  zip  |  3.0  |  This is Zip 3.0<br>(July 5th 2008), by Info-ZIP.  |
|  rar  |  7.00  |  RAR 7.00<br>Copyright (c) 1993-2024 Alexander Roshal<br>26 Feb 2024  |
|  lzma  |  5.4.5  |  xz (XZ Utils) 5.4.5  |
|  7z  |  23.01  |  7-Zip 23.01 (x64) :<br>Copyright (c) 1999-2023 Igor Pavlov :<br>2023-06-20  |
|  xz  |  5.4.5  |  xz (XZ Utils) 5.4.5  |
|  zstd  |  1.5.5  |  Zstandard CLI (64-bit)<br>v1.5.5, by Yann Collet  |
|  brotli  |  1.1.0  |  brotli 1.1.0  |
|  bzip2  |  1.0.8  |  bzip2, a block-sorting file compressor.<br>Version 1.0.8, 13-Jul-2019.  |
|  gzip  |  1.12  |  gzip 1.12  |
|  arj  |  3.10  |  ARJ32 v 3.10,<br>Copyright (c) 1998-2004, ARJ Software Russia.  |

#### Archiver Parameters

Maximum compression rate parameters:

|  Archiver  |  Parameters  |
|--------|------------|
|  zip  |  -9  |
|  rar  |  -m5  |
|  lzma  |  -9  |
|  7z  |  -mx9  |
|  xz  |  -9  |
|  zstd  |  --ultra -22  |
|  brotli  |  -q 11  |
|  bzip2  |  -9  |
|  gzip  |  -9  |
|  arj  |  -jm  |

---

### Original files before conversions

| Source File Name | Size   | MD5    |
|------------------|--------|--------|
| example7b.bin | 16384 | 37fb285e628b0c085f5581bc3d340d24 |
| example8.bin | 16384 | dca17a92e634a3c93a458f37ea6629bb |
| example9b.bin | 16384 | a330ae5d3aa4ebedd31a93f2747c5b7a |
| example10b.bin | 16384 | a1143482d7b07abd139c14b593164601 |


### RDrop Transformation table V1 / V2

| Example | RDrop V1 size | RDrop V2 size |
|---------|---------------|---------------|
| example7b.bin |         398 B |         400 B |
| example8.bin  |          18 B |          20 B |
| example9b.bin |         358 B |         362 B |
| example10b.bin|         212 B |         222 B |


### Transformed files

| File Name  | Size   | MD5    |
|------------|--------|--------|
| example7bd.bin | 16384 | 66d7fe46c034e5f76db8c56a1cccbaee |
| example8d.bin | 16384 | 6574903a25e6871026793db046721686 |
| example9bd.bin | 16384 | f3ab932958511f8c1e5682545414a466 |
| example10bd.bin | 16384 | 43fdfe3c995b48a50ed100a3a647fdfc |


### Restored files V1 / V2

| File Name  | Size   | MD5    |
|------------|--------|--------|
| example7bdr.bin | 16384 | 37fb285e628b0c085f5581bc3d340d24 |
| example8dr.bin | 16384 | dca17a92e634a3c93a458f37ea6629bb |
| example9bdr.bin | 16384 | a330ae5d3aa4ebedd31a93f2747c5b7a |
| example10bdr.bin | 16384 | a1143482d7b07abd139c14b593164601 |

***Verification notes:***  
*Restored files are byte-identical to the original source files (MD5 verified).*  
*All transformations are reversible!*  

---

### Compression benchmark — original files

| File Name  | bin    | zip |rar |lzma |7z |xz |zstd |brotli |bzip2 |gzip |arj |
|------------|--------|---|---|---|---|---|---|---|---|---|---|
| example7b.bin | 16384 | 2908 |2784 |1723 |1828 |1768 |2550 |2033 |3381 |2764 |2940 |
| example8.bin | 16384 | 2096 |1906 |1688 |1780 |1736 |1691 |1728 |1949 |1953 |2071 |
| example9b.bin | 16384 | 1584 |1384 |1229 |1347 |1276 |1252 |1210 |1673 |1441 |1553 |
| example10b.bin | 16384 | 1717 |1546 |1370 |1474 |1416 |1301 |1342 |1619 |1572 |1682 |


### Compression benchmark — transformed files

| File Name  | bin    | zip |rar |lzma |7z |xz |zstd |brotli |bzip2 |gzip |arj |
|------------|--------|---|---|---|---|---|---|---|---|---|---|
| example7bd.bin | 16384 | 902 |760 |690 |814 |736 |678 |628 |760 |757 |874 |
| example8d.bin | 16384 | 1735 |1557 |1380 |1481 |1428 |1371 |1341 |1618 |1591 |1716 |
| example9bd.bin | 16384 | 1194 |1013 |933 |1057 |980 |865 |858 |1142 |1049 |1169 |
| example10bd.bin | 16384 | 898 |741 |689 |813 |736 |663 |672 |883 |752 |876 |


### Compression benchmark — RDrop tables V1

Source: [docs/generated/pack_rdrop_v1.md](docs/generated/pack_rdrop_v1.md).

| File Name  | bin    | zip |rar |lzma |7z |xz |zstd |brotli |bzip2 |gzip |arj |
|------------|--------|---|---|---|---|---|---|---|---|---|---|
| example7b.bin.out.bin.rdropv1.bin | 398 | 555 |471 |326 |485 |372 |356 |358 |490 |391 |545 |
| example8.bin.out.bin.rdropv1.bin | 18 | 231 |116 |39 |192 |76 |31 |23 |57 |68 |194 |
| example9b.bin.out.bin.rdropv1.bin | 358 | 445 |345 |240 |398 |284 |242 |239 |301 |281 |405 |
| example10b.bin.out.bin.rdropv1.bin | 212 | 347 |254 |138 |305 |184 |147 |147 |183 |182 |318 |

### Compression benchmark — RDrop tables V2

Source: [docs/generated/pack_rdrop_v2.md](docs/generated/pack_rdrop_v2.md).

| File Name  | bin    | zip |rar |lzma |7z |xz |zstd |brotli |bzip2 |gzip |arj |
|------------|--------|---|---|---|---|---|---|---|---|---|---|
| example7b.bin.out.bin.rdropv2.bin | 400 | 557 |472 |328 |487 |376 |358 |360 |493 |393 |549 |
| example8.bin.out.bin.rdropv2.bin | 20 | 233 |118 |40 |194 |76 |33 |25 |59 |70 |196 |
| example9b.bin.out.bin.rdropv2.bin | 362 | 449 |352 |243 |402 |288 |245 |243 |305 |285 |409 |
| example10b.bin.out.bin.rdropv2.bin | 222 | 355 |259 |145 |311 |192 |154 |158 |197 |190 |324 |

---

### Links & References

Related projects, format specifications, and project resources.

#### Related projects

| Project | Description | Link |
|---------|-------------|------|
| **vhlibvrdrop** | FPGA-oriented Verilog RTL port | [vigatron/vhlibvrdrop](https://github.com/vigatron/vhlibvrdrop) |
| **PUSHK "MOVE" Filter** | Companion prefilter in the PUSHK archiver family | [pushk2pre1move](https://vigatron.github.io/pushk2pre1move/) |

**vhlibvrdrop** — Verilog-optimised BF16 realisation of Blockwise Histogram Packing via Layered Gap-Drop — reversible compression prefilter.

#### Format specs

| Format | Description | Link |
|--------|-------------|------|
| **.cells** | Low-level cell format description | [vigatron.github.io/formats/cells/](https://vigatron.github.io/formats/cells/) |
| **RDROP v1** | Standard RDROP table format (`docs/format/format_v1.md`) | [format_v1.md](docs/format/format_v1.md) |
| **RDROP v2** | FPGA-friendly RDROP table format (`docs/format/format_v2.md`) | [format_v2.md](docs/format/format_v2.md) |

#### Project resources

- [Releases](https://github.com/vigatron/pushk2pre3rdrop/releases) — changelogs and binaries
- [Issues](https://github.com/vigatron/pushk2pre3rdrop/issues) — bug reports and feature requests

If you run into something unexpected or have a suggestion, feel free to open an issue.

---

## License

MIT — see [LICENSE](LICENSE).

Copyright 2026 V01G04A81