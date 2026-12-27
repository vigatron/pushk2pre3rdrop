/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.0
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropSqueezeRange/VHRDropSqueezeRange.cpp
 * Content size  : 1003
 * Date / Time   : 27-12-2026 04:45:00
 * MD5           : 9b72c019ee0d8fc3a5f55be58fb22d8f
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHRDropSqueezeRange.hpp"

#include <array>

VHRDropSqueezeRange::VHRDropSqueezeRange(const std::vector<uint8_t> &arr) : cnt(0), dv(0) {
  std::array<uint8_t, 256> bytemap{};

  // Mark presence
  for (uint8_t v : arr) {
    bytemap[v] = 1;
  }

  // Collect sorted unique values
  for (size_t i = 0; i < bytemap.size(); ++i) {
    if (bytemap[i]) {
      sorted[cnt++] = static_cast<uint8_t>(i);
    }
  }
}

bool VHRDropSqueezeRange::islinear(uint8_t depth, int *ridx) {
  for (int i = 0; i < depth; i++)
    if (sorted[i] != i) {
      *ridx = i;
      return false;
    }
  return true;
}

int VHRDropSqueezeRange::count() { return cnt; }

uint8_t *VHRDropSqueezeRange::ptrsorted() { return sorted; }

void VHRDropSqueezeRange::ApplyColorDrop(uint8_t *ptr, int sz, uint8_t dropidx) {
  uint8_t srcval = sorted[dropidx];
  dv = srcval - dropidx;
  for (int i = 0; i < sz; i++) {
    if (*ptr >= dropidx)
      *ptr -= dv;
    ptr++;
  }
}

uint8_t VHRDropSqueezeRange::delta() { return dv; }
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropSqueezeRange/VHRDropSqueezeRange.cpp
 * Revision         : 0.2.0
 * Content size     : 1003
 * Date / Time      : 27-12-2026 04:45:00
 * MD5              : 9b72c019ee0d8fc3a5f55be58fb22d8f
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */