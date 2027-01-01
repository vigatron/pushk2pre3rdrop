/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropMeta/VHRDropMeta.cpp
 * Content size  : 975
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : c7bdd99abbc38b89a160f2ba9446cb88
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHRDropMeta.hpp"

int VHRDropMeta::CalcCount() {
  int r = 0;
  uint8_t msk = 0x80;
  uint8_t pos = 0;
  for (int i = 0; i < 256; i++) {
    if (arr[pos] & msk) {
      r++;
    }
    msk >>= 1;
    if (!msk) {
      msk = 0x80;
      pos++;
    }
  }
  return r;
}

uint8_t VHRDropMeta::nonzerocnt() {
  uint8_t r = 0;
  for (int i = 0; i < 32; i++)
    if (arr[i])
      r++;
  return r;
}

bool VHRDropMeta::operator[](int i) const {
  int byten = i >> 3;
  int mask = 0x80 >> (i % 8);
  return (arr[byten] & mask) > 0;
}

uint8_t VHRDropMeta::byteval(int idx) const { return arr[idx]; }

void VHRDropMeta::GenerateMetaLayer(const std::array<uint8_t, 256> &dtbl) {
  uint8_t msk = 0x80;
  uint8_t pos = 0;
  for (int i = 0; i < 256; i++) {
    if (dtbl[i])
      arr[pos] |= msk;
    else
      arr[pos] &= ~msk;
    msk >>= 1;
    if (!msk) {
      msk = 0x80;
      pos++;
    }
  }
}

const std::array<uint8_t, 32> &VHRDropMeta::getarr() const { return arr; }
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropMeta/VHRDropMeta.cpp
 * Revision         : 0.2.1
 * Content size     : 975
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : c7bdd99abbc38b89a160f2ba9446cb88
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */