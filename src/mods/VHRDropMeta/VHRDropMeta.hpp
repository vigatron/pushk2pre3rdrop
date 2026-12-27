/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.0
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropMeta/VHRDropMeta.hpp
 * Content size  : 987
 * Date / Time   : 27-12-2026 04:45:00
 * MD5           : f3106597426d9d1dbf91366b4a8033fd
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <array>
#include <cstdint>

/**
 * @brief 32-byte metadata bitmap for one RDROP layer.
 */
class VHRDropMeta {
public:
  /**
   * @brief Count set bits in metadata bitmap.
   * @return Number of set bits.
   */
  int CalcCount();

  /**
   * @brief Count non-zero bytes in metadata bitmap.
   * @return Number of non-zero bytes.
   */
  uint8_t nonzerocnt();

  /**
   * @brief Test metadata bit by index.
   * @param i Bit index (0..255).
   * @return true if bit is set.
   */
  bool operator[](int i) const;

  /**
   * @brief Read raw metadata byte.
   * @param idx Byte index (0..31).
   * @return Byte value.
   */
  uint8_t byteval(int idx) const;

  /**
   * @brief Generate metadata bitmap from a layer drop table.
   * @param dtbl Layer drop table.
   */
  void GenerateMetaLayer(const std::array<uint8_t, 256> &dtbl);

  /** @brief Get raw metadata array. */
  const std::array<uint8_t, 32> &getarr() const;

private:
  std::array<uint8_t, 32> arr{};
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropMeta/VHRDropMeta.hpp
 * Revision         : 0.2.0
 * Content size     : 987
 * Date / Time      : 27-12-2026 04:45:00
 * MD5              : f3106597426d9d1dbf91366b4a8033fd
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */