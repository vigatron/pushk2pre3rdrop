/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropPreMeta/VHRDropPreMeta.cpp
 * Content size  : 479
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : de3638defd37136eafde9e13b33d8946
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHRDropPreMeta.hpp"

void VHRDropPreMeta::set(const std::array<uint8_t, 32> &arrmeta) {
  uint8_t msk = 0x80;
  uint8_t pos = 0;
  for (int i = 0; i < 32; i++) {
    if (arrmeta[i])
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

bool VHRDropPreMeta::empty() const { return arr == std::array<uint8_t, 4>{}; }

const std::array<uint8_t, 4> &VHRDropPreMeta::getarr() const { return arr; }
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropPreMeta/VHRDropPreMeta.cpp
 * Revision         : 0.2.1
 * Content size     : 479
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : de3638defd37136eafde9e13b33d8946
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */