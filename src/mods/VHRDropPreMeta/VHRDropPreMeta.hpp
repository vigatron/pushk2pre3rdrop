/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.0
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropPreMeta/VHRDropPreMeta.hpp
 * Content size  : 587
 * Date / Time   : 27-12-2026 04:45:00
 * MD5           : 02dbe36dbea2ba1617c43935b17caec1
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <array>
#include <cstdint>

/**
 * @brief 4-byte bitmask marking non-zero metadata bytes of a layer.
 */
class VHRDropPreMeta {
public:
  /**
   * @brief Build premeta mask from layer metadata array.
   * @param arrmeta Layer metadata (32 bytes).
   */
  void set(const std::array<uint8_t, 32> &arrmeta);

  /** @brief Check if premeta mask is empty.
   * @return true when all mask bytes are zero.
   */
  bool empty() const;

  /** @brief Get raw premeta mask array. */
  const std::array<uint8_t, 4> &getarr() const;

private:
  std::array<uint8_t, 4> arr{};
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropPreMeta/VHRDropPreMeta.hpp
 * Revision         : 0.2.0
 * Content size     : 587
 * Date / Time      : 27-12-2026 04:45:00
 * MD5              : 02dbe36dbea2ba1617c43935b17caec1
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */