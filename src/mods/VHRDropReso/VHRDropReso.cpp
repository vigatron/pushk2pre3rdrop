/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.0
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropReso/VHRDropReso.cpp
 * Content size  : 4706
 * Date / Time   : 27-12-2026 04:45:00
 * MD5           : 88d5be0ff773d0599862a1375bb85919
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHRDropReso.hpp"

#include "errors.hpp"
#include "RDBG/RDBG.hpp"
#include "vhbits.hpp"

#include <algorithm>
#include <cstring>

VHRDropReso::VHRDropReso() {}

verr VHRDropReso::RestoreTable(const std::vector<uint8_t> &memblkrtbl) {
  if (memblkrtbl.empty())
    return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: empty RDROP table");

  bptr = memblkrtbl.data();
  tblsize = memblkrtbl.size();
  bitpos = 0;
  tbleof = false;
  layerscount = ReadTableByte();
  if (tbleof)
    return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: truncated RDROP table");

  if (layerscount > LAYS_CNT)
    return verrmsg(eError_InvalidFile_rtbl, "VHRDropReso: invalid layers count");

  return DecodeLayers();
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
 * Revision         : 0.2.0
 * Content size     : 4706
 * Date / Time      : 27-12-2026 04:45:00
 * MD5              : 88d5be0ff773d0599862a1375bb85919
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */