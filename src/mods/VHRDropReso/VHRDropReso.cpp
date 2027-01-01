/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropReso/VHRDropReso.cpp
 * Content size  : 7872
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : 5a2db38385a8be043f5e69a7077c4b4e
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHRDropReso.hpp"

#include "errors.hpp"
#include "RDBG/RDBG.hpp"
#include "vhbits.hpp"

#include <algorithm>
#include <cstring>

namespace {
uint8_t popcount8(uint8_t v) {
    uint8_t c = 0;
    while (v) {
        c += static_cast<uint8_t>(v & 1);
        v = static_cast<uint8_t>(v >> 1);
    }
    return c;
}
} // namespace

VHRDropReso::VHRDropReso() {}

verr VHRDropReso::RestoreTable(const std::vector<uint8_t> &memblkrtbl, int fmtver) {
  if (memblkrtbl.empty())
    return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: empty RDROP table");

  fmtver_ = fmtver;
  bptr = memblkrtbl.data();
  tblsize = memblkrtbl.size();
  bitpos = 0;
  tbleof = false;

  if (fmtver == 2)
  {
    // v2 header: 2 bytes (laycount_exp, bsize_exp)
    if (tblsize < 2)
      return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: v2 table too short for header");

    uint8_t laycount_exp = ReadTableByte();
    uint8_t bsize_exp_byte = ReadTableByte();
    if (tbleof)
      return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: truncated v2 header");

    if (laycount_exp > 5)
      return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: invalid laycount_exp");

    layerscount = 1 << laycount_exp;
    bsize_exp_ = bsize_exp_byte;

    if (bsize_exp_ > 12)
        return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: invalid bsize_exp");

    if (layerscount > LAYS_CNT)
      return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: invalid layers count");

    return DecodeLayersV2();
  }
  else
  {
    // v1
    layerscount = ReadTableByte();
    if (tbleof)
      return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: truncated RDROP table");

    if (layerscount > LAYS_CNT)
      return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: invalid layers count");

    return DecodeLayers();
  }
}

int VHRDropReso::GetBsizeExp() const {
  return bsize_exp_;
}

verr VHRDropReso::Apply(std::vector<uint8_t> &memblksrc, size_t offset, int cnt, int blen) {
  if (cnt < 1 || blen < 1)
    return verrmsg(eError_InvalidParams, "VHRDropReso: invalid apply parameters");
  if (offset >= memblksrc.size())
    return verrmsg(eError_InvalidParam_Offset, "VHRDropReso: offset beyond buffer");

  for (int i = 0; i < cnt; i++) {
    const verr res = RecoverCell(memblksrc, offset, i, blen);
    if (res != vok)
      return res;
  }
  return vok;
}

// -----------------------------------------------------------------------------
verr VHRDropReso::DecodeLayers() {
  for (int i = 0; i < layerscount; i++) {
    if (vok != DecodeLayer(i))
      return verrmsg(eError_InvalidFile_rtbl, "DecodeLayers issue");
  }
  return vok;
}

// -----------------------------------------------------------------------------
verr VHRDropReso::DecodeLayer(int layn) {
  uint8_t premeta[4];
  ReadPremeta(layn, premeta);
  DecodeMetaBytes(premeta, layn);
  DecodeResoBytes(layn);
  if (tbleof)
    return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: truncated RDROP layer");
  return vok;
}

// -----------------------------------------------------------------------------
verr VHRDropReso::DecodeLayersV2() {
  for (int i = 0; i < layerscount; i++) {
    if (vok != DecodeLayerV2(i))
      return verrmsg(eError_InvalidFile_rtbl, "DecodeLayersV2 issue");
  }
  return vok;
}

// -----------------------------------------------------------------------------
verr VHRDropReso::DecodeLayerV2(int layn) {
  // Read premeta (4 bytes, full mask — always present even if zero)
  uint8_t premeta[4];
  for (int i = 0; i < 4; i++) {
    premeta[i] = ReadTableByte();
    if (tbleof)
      return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: truncated v2 premeta");
  }

  // Count set bits in premeta -> number of non-zero meta bytes
  int meta_nz_count = 0;
  for (int i = 0; i < 4; i++)
    meta_nz_count += popcount8(premeta[i]);

  // Reconstruct meta array (32 bytes), placing bytes at positions indicated by premeta bits
  size_t metapos = 0;
  uint8_t *ptrmeta = metatbl + SIZE_META * layn;
  memset(ptrmeta, 0, SIZE_META);

  int meta_read = 0;
  for (int i = 0; i < 32 && meta_read < meta_nz_count; i++) {
    int pbyte = i >> 3;
    uint8_t pmask = static_cast<uint8_t>(0x80 >> (i % 8));
    if (premeta[pbyte] & pmask) {
      ptrmeta[i] = ReadTableByte();
      if (tbleof)
        return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: truncated v2 meta");
      meta_read++;
    }
  }

  // Padding after meta to even length
  if (meta_nz_count % 2 != 0)
    ReadTableByte();

  // Count set bits in meta -> number of non-zero vals bytes
  int vals_nz_count = 0;
  for (int i = 0; i < 32; i++)
    vals_nz_count += popcount8(ptrmeta[i]);

  // Reconstruct reso array (256 bytes), placing bytes at positions indicated by meta bits
  uint8_t *ptrreso = resotbl + SIZE_RESO * layn;
  memset(ptrreso, 0, SIZE_RESO);

  int val_read = 0;
  for (int i = 0; i < 256 && val_read < vals_nz_count; i++) {
    int mbyte = i >> 3;
    uint8_t mmask = static_cast<uint8_t>(0x80 >> (i % 8));
    if (ptrmeta[mbyte] & mmask) {
      ptrreso[i] = ReadTableByte();
      if (tbleof)
        return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: truncated v2 vals");
      val_read++;
    }
  }

  // Padding after vals to even length
  if (vals_nz_count % 2 != 0)
    ReadTableByte();

  return vok;
}

// -----------------------------------------------------------------------------
void VHRDropReso::ReadPremeta(int layn, uint8_t *premeta) {
  dbg.nwl();
  dbg.i1t("PREMETA %d : ", layn);

  for (int i = 0; i < 4; i++) {
    premeta[i] = ReadTableByte();
    dbg.hx8(premeta[i]);
    dbg.sep();
  }
}

// -----------------------------------------------------------------------------
void VHRDropReso::DecodeMetaBytes(const uint8_t *premeta, int layn) {
  dbg.msg("      META : ");

  size_t metapos = 0;
  uint8_t *ptrmeta = metatbl + SIZE_META * layn;
  memset(ptrmeta, 0, SIZE_META);

  for (int i = 0; i < SIZE_META; i++) {
    if (ReadBit(premeta, metapos)) {
      ptrmeta[i] = ReadTableByte();
    }
    if (!(i % 8))
      dbg.sep();
    dbg.hx8(ptrmeta[i]);
    dbg.sep();
  }
  dbg.nwl();
}

// -----------------------------------------------------------------------------
void VHRDropReso::DecodeResoBytes(int layn) {
  size_t resopos = 0;
  uint8_t *ptrmeta = metatbl + SIZE_META * layn;
  uint8_t *ptrreso = resotbl + SIZE_RESO * layn;
  memset(ptrreso, 0, SIZE_RESO);

  for (int i = 0; i < SIZE_RESO; i++) {
    if (ReadBit(ptrmeta, resopos)) {
      ptrreso[i] = ReadTableByte();
    }
    if (!(i % 32))
      dbg.nwl();
    if (!(i % 8))
      dbg.sep();
    dbg.hx8(ptrreso[i]);
    dbg.sep();
  }
  dbg.nwl();
}

// -----------------------------------------------------------------------------
bool VHRDropReso::ReadBit(const uint8_t *ptr, size_t &pos) {
  return VHBits::BitVal(ptr, static_cast<int>(pos++));
}

// -----------------------------------------------------------------------------
uint8_t VHRDropReso::ReadTableByte() {
  if (!bptr || bitpos + 8 > tblsize * 8) {
    tbleof = true;
    return 0;
  }

  uint8_t r = 0;
  for (int i = 0; i < 8; i++) {
    r = static_cast<uint8_t>((r << 1) | (ReadBit(bptr, bitpos) ? 1 : 0));
  }
  return r;
}

// -----------------------------------------------------------------------------
verr VHRDropReso::RecoverCell(std::vector<uint8_t> &memblksrc, size_t offset,
                              int celln, int blen) {
  if (celln < 0 || blen < 1)
    return verrmsg(eError_InvalidParams, "VHRDropReso: invalid cell parameters");

  const size_t start =
      offset + static_cast<size_t>(celln) * static_cast<size_t>(blen);
  if (start >= memblksrc.size())
    return verrmsg(eError_BoundsCheckFailed,
                   "VHRDropReso: cell start beyond buffer");

  const size_t cell_len =
      std::min(static_cast<size_t>(blen), memblksrc.size() - start);
  uint8_t *ptr = memblksrc.data() + start;

  for (int lay = layerscount - 1; lay >= 0; lay--) {
    const uint8_t upval =
        resotbl[static_cast<size_t>(celln) + SIZE_RESO * static_cast<size_t>(lay)];
    if (upval)
      for (size_t i = 0; i < cell_len; i++) {
        if (ptr[i] >= lay) {
          ptr[i] += upval;
        }
      }
  }
  return vok;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropReso/VHRDropReso.cpp
 * Revision         : 0.2.1
 * Content size     : 7872
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : 5a2db38385a8be043f5e69a7077c4b4e
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */