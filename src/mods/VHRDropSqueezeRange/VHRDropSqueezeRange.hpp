/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropSqueezeRange/VHRDropSqueezeRange.hpp
 * Content size  : 1101
 * Date / Time   : 01-01-2027 22:38:04
 * MD5           : 042614d24c922dc092499bbb8d14899e
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <cstdint>
#include <vector>

/**
 * @brief Sorted unique byte values of a cell and color drop operations.
 */
class VHRDropSqueezeRange {
public:
  /**
   * @brief Build sorted unique value set from cell data.
   * @param arr Cell bytes.
   */
  explicit VHRDropSqueezeRange(const std::vector<uint8_t> &arr);

  /**
   * @brief Check whether the lowest values form a linear range.
   * @param depth Number of values to check.
   * @param ridx Output index of first non-linear value.
   * @return true if range is linear.
   */
  bool islinear(uint8_t depth, int *ridx);

  /** @brief Get number of unique values in cell. */
  int count();

  /** @brief Get sorted unique values array. */
  uint8_t *ptrsorted();

  /**
   * @brief Shift cell values down by drop delta.
   * @param ptr Cell data pointer.
   * @param sz Cell length in bytes.
   * @param dropidx Index of dropped value.
   */
  void ApplyColorDrop(uint8_t *ptr, int sz, uint8_t dropidx);

  /** @brief Get last applied drop delta. */
  uint8_t delta();

private:
  int cnt;
  uint8_t dv;
  uint8_t sorted[256];
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropSqueezeRange/VHRDropSqueezeRange.hpp
 * Revision         : 0.2.1
 * Content size     : 1101
 * Date / Time      : 01-01-2027 22:38:04
 * MD5              : 042614d24c922dc092499bbb8d14899e
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */