# RDROP Table File Format (`*.rdrop.bin`)

Format version: **v1**  
Library revision: **0.2.1**  
Language: English

---

## 1. Purpose

The RDROP table file (`-rdroptbl`, extension `.rdrop.bin`) contains serialized transformation tables of the `rdrop` filter.

- In **`-split`** mode the file is created from the input file: data is split into blocks, "drops" (deltas) are computed per block per layer, and the result is written to the table.
- In **`-merge`** mode the table is read and used to restore original bytes from the transformed file.

Together — the table and the transformed file — allow unambiguous restoration of the original file (the transformation is reversible).

---

## 2. Relation to Command-Line Parameters

| Parameter | Value in table context |
|-----------|------------------------|
| `-rdroptbl` | Path to RDROP table file (required in both modes) |
| `-blocksize` | Size of one block (cell) in bytes, `1..16384` (max 16 KiB) |
| `-count` | Number of blocks, `1..256` (`-split`: `0` or omitted = auto-calculate; `-merge`: required `1..256`) |
| `-offset` | Start offset in the source file, bytes, default `0` |
| `-laysmax` | Maximum number of layers, `1..32`, default `16` (`-split` only) |
| `-fmtver` | Table format version: `1` = std, `2` = fpga, default `1` |

Example file name in the project: `example10bd.bin.rdrop.bin`.

---

## 3. Overall File Byte Layout

The file contains no magic bytes, signature, or version field. The version is determined by external context (documentation and application version).

```
+0        1 byte  laycnt        — number of non-empty layers (1..32)
+1...     N bytes layer 0
+...      N bytes layer 1
...                 ...
          layer (laycnt - 1)
```

Layers follow one after another. Inside each layer, non-zero sections are compressed using zero-stripping: bytes equal to `0` are not written.

Maximum file size without zero-stripping:

```
1 + 32 × (4 + 32 + 256) = 9345 bytes
```

---

## 4. Structure of One Layer

Each layer is written in the following order:

| Field | Size | Description |
|-------|------|-------------|
| `premeta` | 4 bytes | 32-bit mask (MSB-first). Bit `i` equals `1` if `meta[i] != 0` (i.e. if the 32-byte meta-layer array contains non-zero bytes) |
| `meta` (non-zero bytes only) | 0..32 bytes | Meta-mask bytes over 256 drop table records (256 bits, MSB-first). Only bytes are written for which the corresponding bit in `premeta` is set |
| `droptbl` (non-zero bytes only) | 0..256 bytes | "Drop" values for records `j = 0..255`. Only bytes are written for which the corresponding bit in `meta` is set |

### Bit Order

All bits are numbered **MSB-first**: bit `0` is the most significant bit (`0x80`) of the first byte of the field. Implemented in `VHBits::BitVal` / `VHBits::splidx`.

Example for `premeta` (4 bytes = 32 bits):

```
premeta[0]: bit 0..7  correspond to meta[0] .. meta[7]
premeta[1]: bit 8..15 correspond to meta[8] .. meta[15]
premeta[2]: bit 16..23 correspond to meta[16] .. meta[23]
premeta[3]: bit 24..31 correspond to meta[24] .. meta[31]
```

For `meta` (32 bytes = 256 bits): bit `j` corresponds to record `droptbl[j]`.

---

## 5. Value Semantics and Recovery

Each non-zero record `droptbl[lay][j] = delta` means a "shift" by value `delta` for cell `j` on layer `lay`.

During recovery (`-merge`, `VHRDropReso::RecoverCell`), layers are applied **from highest to lowest** (`lay = layerscount - 1` down to `0`):

```
for lay from layerscount-1 downto 0:
    upval = droptbl[lay][celln]
    if upval != 0:
        for each byte ptr[i] in the cell:
            if ptr[i] >= lay:
                ptr[i] += upval
```

Where `celln` is the cell (block) index within the processed range.

---

## 6. Limits and Constraints

| Parameter | Limit | Source |
|-----------|-------|--------|
| Block size (`-blocksize`) | `1..16384` bytes | `RDROP_BLOCK_SIZE_MIN / MAX` |
| Number of blocks (`-count`) | `1..256` | `VHRDropLayers::Process` |
| Number of layers (`laycnt`) | `1..32` | `LAY_COUNT_MAX` |
| `meta` size per layer | 32 bytes (256 bits) | `SIZE_META` |
| Drop table size per layer | 256 records | `SIZE_RESO` |
| `premeta` size per layer | 4 bytes (32 bits) | `VHRDropPreMeta` |

---

## 7. Relation to Source Code

| Component | File | Function |
|-----------|------|---------|
| Table assembly (split) | `src/mods/VHRDropLayers/VHRDropLayers.cpp` | `AssembleTable()` / `AssembleLayer(int ll)` |
| Layer assembly | `src/mods/VHRDropLayers/VHRDropLayers.cpp` | `AssembleLayer(int ll)` |
| Table parsing (merge) | `src/mods/VHRDropReso/VHRDropReso.cpp` | `RestoreTable()` / `DecodeLayers()` |
| Decoding a single layer | `src/mods/VHRDropReso/VHRDropReso.cpp` | `DecodeLayer(int layn)` |
| Reading premeta | `src/mods/VHRDropReso/VHRDropReso.cpp` | `ReadPremeta(int layn, uint8_t *premeta)` |
| Cell recovery | `src/mods/VHRDropReso/VHRDropReso.cpp` | `RecoverCell(...)` |
| Bit operations | `src/extmods/vhlibplatform/src/vhbits.hpp` | `VHBits::BitVal`, `VHBits::splidx` |
| Block limits | `src/mods/rdrop_limits.hpp` | `RDROP_BLOCK_SIZE_MIN / MAX` |

---

## 8. Schematic Byte Map (example, 2 layers)

Without hex dumps, only field layout:

```
+0  [01]              laycnt = 2
+1  [04]              premeta[0..3]   layer 0
+5  [..]              non-zero meta bytes    layer 0
+.. [..]              non-zero droptbl bytes layer 0
+.. [04]              premeta[0..3]   layer 1
+.. [..]              non-zero meta bytes    layer 1
+.. [..]              non-zero droptbl bytes layer 1 (end of file)
```

Exact offsets depend on the number of non-zero bytes in `meta` and `droptbl` of each layer (zero-stripping).

---

## 9. Notes

1. **Zero-stripping.** Zero bytes in `meta` and `droptbl` are not written. Their positions can be restored from the `premeta` and `meta` mask bits. Therefore the file size is variable and depends on the data.
2. **Byte order.** The file contains no fields larger than 1 byte, so byte order (endianness) does not matter; data is written in memory order.
3. **Reversibility.** With the same parameters (`-offset`, `-count`, `-blocksize`), the pair "transformed file + table" allows restoring the original file byte-for-byte.
4. **Format version.** Format is tied to library revision `0.2.1`. Changes in table assembly/parsing logic may require updating this document.
