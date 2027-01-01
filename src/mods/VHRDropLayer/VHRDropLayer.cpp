/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropLayer/VHRDropLayer.cpp
 * Content size  : 713
 * Date / Time   : 01-01-2027 22:49:29
 * MD5           : df365cb762ed418f517f49ab9f556950
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHRDropLayer.hpp"

#include <algorithm>

VHRDropLayer::VHRDropLayer() { clear(); }

void VHRDropLayer::clear() { arr.fill(0); }

uint8_t &VHRDropLayer::operator[](uint8_t idx) { return arr[idx]; }

uint8_t VHRDropLayer::operator[](uint8_t idx) const { return arr[idx]; }

void VHRDropLayer::set(int idx, uint8_t v) { arr[idx] = v; }

uint16_t VHRDropLayer::nonzerocnt() const {
  return static_cast<uint16_t>(
    std::count_if(arr.begin(), arr.end(), [](uint8_t v) { return v != 0; }));
}

const uint8_t *VHRDropLayer::ptr() const { return arr.data(); }

int VHRDropLayer::size() const { return static_cast<int>(arr.size()); }

const std::array<uint8_t, 256> &VHRDropLayer::data() const { return arr; }
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropLayer/VHRDropLayer.cpp
 * Revision         : 0.2.1
 * Content size     : 713
 * Date / Time      : 01-01-2027 22:49:29
 * MD5              : df365cb762ed418f517f49ab9f556950
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */