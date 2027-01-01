# RDROP Table File Format v2 (`*.rdrop.bin`)

Format version: **v2** — FPGA Friendly  
Library revision: **0.2.1**  
Language: English

---

## 1. Purpose

The RDROP table file v2 (`-rdroptbl`, extension `.rdrop.bin`) contains serialized transformation tables of the `rdrop` filter in the variant oriented towards hardware implementation (FPGA).

Differences from v1:
- zero-stripping is preserved (zero bytes of `meta` and `droptbl` are not written),
- after writing non-zero sections `meta` and `vals`, alignment (padding) to a 16-bit boundary is added — filled with zero when the number of bytes is odd,
- file size remains variable, but each layer starts at an even offset, which simplifies addressing in hardware.

Together — the table and the transformed file — allow unambiguous restoration of the original file (the transformation is reversible).

---

## 2. File Header (strictly 2 bytes)

The file contains no magic bytes, signature, or version field. The version is determined by external context.

| Offset | Size | Field | Value | Actual size |
|--------|------|-------|-------|-------------|
| +0 | 1 byte | `laycount_exp` | exponent of two for the number of layers | `laycount = 1 << laycount_exp`, max 32 |
| +1 | 1 byte | `bsize_exp` | exponent of two for block size | `bsize = 1 << bsize_exp`, max 4096 (4 KiB) |

Allowed ranges:
- `laycount_exp` ∈ {0..5} → `laycount` ∈ {1, 2, 4, 8, 16, 32}
- `bsize_exp` ∈ {0..12} → `bsize` ∈ {1, 2, 4, …, 4096}

Bytes are stored in the order indicated (without additional reordering).

---

## 3. Structure of One Layer (zero-stripping + 16-bit alignment)

Each layer is written in the following order:

| Field | Write | Size | Alignment |
|-------|-------|------|-----------|
| `premeta` | 4 bytes, full mask (MSB-first) | 4 bytes | already even |
| `meta_nonzero` | only bytes `meta[i] != 0`, i = 0..31 | 0..32 bytes | padding 0..1 byte after field, filled with `0` |
| `vals_nonzero` | only bytes `droptbl[j] != 0`, j = 0..255 | 0..256 bytes | padding 0..1 byte after field, filled with `0` |

### Bit Order

All bits are numbered **MSB-first**: bit 0 is the most significant bit (`0x80`) of the first byte of the field.

- `premeta`-bit `i` equals `1` if `meta[i] != 0` (i = 0..31).
- `meta`-bit `j` equals `1` if `droptbl[j] != 0` (j = 0..255).

### How the reader determines the length of zero-stripped sections

1. Reads `premeta` (4 bytes) → from set bits knows how many non-zero `meta` bytes to read.
2. Reads exactly as many `meta` bytes as bits are set in `premeta`.
3. If the number of read `meta` bytes is odd — reads 1 padding byte (filled with `0`) and ignores it.
4. From `meta` bits knows how many non-zero `vals` (droptbl) bytes to read.
5. Reads exactly as many `vals` bytes as bits are set in `meta`.
6. If the number of read `vals` bytes is odd — reads 1 padding byte (filled with `0`) and ignores it.

---

## 4. Overall File Byte Map

```
+0          laycount_exp   (1 byte)
+1          bsize_exp      (1 byte)
+2 ..       layer 0:
              premeta[4]
              meta_nonzero[0..32] + pad[0..1]
              vals_nonzero[0..256] + pad[0..1]
+...        layer 1 (same)
...
          layer (laycount - 1) (last)
```

Each layer starts at an even offset because the header (2 bytes) is even, and all fields inside a layer are aligned to even length with a padding byte.

File size is variable and depends on the number of non-zero bytes in `meta` and `droptbl` of each layer.

---

## 5. Value Semantics and Recovery

Each non-zero record `droptbl[lay][j] = delta` means a "shift" by value `delta` for cell `j` on layer `lay`.

During recovery (`-merge`) layers are applied **from highest to lowest** (`lay = laycount-1` down to 0):

```
for lay from laycount-1 downto 0:
    upval = droptbl[lay][celln]
    if upval != 0:
        for each byte ptr[i] in the cell:
            if ptr[i] >= lay:
                ptr[i] += upval
```

Where `celln` is the cell (block) index within the processed range.

---

## 6. Limits and Constraints

| Parameter | Limit | Header encoding |
|-----------|-------|-----------------|
| Number of layers (`laycount`) | 1, 2, 4, 8, 16, 32 | `laycount_exp` ∈ {0..5} |
| Block size (`bsize`) | 1..4096 bytes (power of two) | `bsize_exp` ∈ {0..12} |
| `meta` size per layer | 32 bytes (256 bits) | fixed |
| Drop table size per layer | 256 records | fixed |
| `premeta` size per layer | 4 bytes (32 bits) | fixed |

---

## 7. Differences v1 → v2

| Attribute | v1 | v2 |
|-----------|-----|-----|
| Header | 1 byte `laycount` | 2 bytes (`laycount_exp`, `bsize_exp`) |
| Zero-stripping | Yes | Yes |
| Alignment | None | 16-bit after `meta` and after `vals` (padding `0`) |
| Max layers | 32 | 32 |
| Max bsize | 16384 | 4096 |
| Field length inside layer | Variable, no padding | Variable, with padding to even length |
| File extension | `.rdrop.bin` | `.rdrop.bin` |

---

## 8. Relation to Code (v1 prototype)

Format v2 is a planned evolution of v1. Prototype semantics are implemented in existing v1 modules:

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

## 9. Notes

1. **Zero-stripping with padding.** Zero bytes in `meta` and `droptbl` are not written. After each non-zero section (`meta_nonzero`, `vals_nonzero`), 1 padding byte with value `0` is added if the section length is odd, so the next block starts at an even offset.
2. **Byte order.** The file contains no fields larger than 1 byte inside layers; the header is stored in the indicated byte order without reordering.
3. **Reversibility.** With the same parameters (`-offset`, `-count`, `-blocksize`), the pair "transformed file + table" allows restoring the original file byte-for-byte.
4. **Format version.** Format is tied to library revision `0.2.1`. Changes in table assembly/parsing logic may require updating this document.
