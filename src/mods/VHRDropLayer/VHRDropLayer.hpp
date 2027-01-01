/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropLayer/VHRDropLayer.hpp
 * Content size  : 1072
 * Date / Time   : 01-01-2027 22:49:29
 * MD5           : a0950162d1bce57aa4108bdac534cefa
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <array>
#include <cstdint>

/**
 * @brief Single RDROP layer table (256 bytes).
 */
class VHRDropLayer {
public:
  VHRDropLayer();

  /** @brief Reset all layer entries to zero. */
  void clear();

  /**
   * @brief Access layer entry by index.
   * @param idx Entry index.
   * @return Reference to entry value.
   */
  uint8_t &operator[](uint8_t idx);

  /**
   * @brief Read layer entry by index.
   * @param idx Entry index.
   * @return Entry value.
   */
  uint8_t operator[](uint8_t idx) const;

  /**
   * @brief Set layer entry value.
   * @param idx Entry index.
   * @param v Value to store.
   */
  void set(int idx, uint8_t v);

  /**
   * @brief Count non-zero entries in the layer.
   * @return Number of non-zero entries.
   */
  uint16_t nonzerocnt() const;

  /** @brief Get raw pointer to layer data. */
  const uint8_t *ptr() const;

  /** @brief Get layer size in bytes. */
  int size() const;

  /** @brief Get layer data array. */
  const std::array<uint8_t, 256> &data() const;

private:
  std::array<uint8_t, 256> arr{};
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropLayer/VHRDropLayer.hpp
 * Revision         : 0.2.1
 * Content size     : 1072
 * Date / Time      : 01-01-2027 22:49:29
 * MD5              : a0950162d1bce57aa4108bdac534cefa
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */