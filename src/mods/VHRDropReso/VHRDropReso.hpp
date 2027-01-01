/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropReso/VHRDropReso.hpp
 * Content size  : 3497
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : e1c1689eab48692a867bc044cd95e460
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "vhplatform.hpp"

#include <cstdint>
#include <vector>

/**
 * @brief Restores cells from a serialized RDROP transformation table.
 */
class VHRDropReso {
public:
  VHRDropReso();

  /**
   * @brief Parse serialized RDROP table into internal layer tables.
   * @param memblkrtbl Serialized RDROP table bytes.
   * @param fmtver Format version (1 = std, 2 = fpga).
   * @return vok on success.
   */
  verr RestoreTable(const std::vector<uint8_t> &memblkrtbl, int fmtver);

  /**
   * @brief Get block size exponent from v2 header (bsize = 1 << bsize_exp).
   * @return bsize_exp value from v2 header, 0 for v1.
   */
  int GetBsizeExp() const;

  /**
   * @brief Apply restoration to all cells of the transformed buffer.
   * @param memblksrc Transformed data buffer (modified in place).
   * @param offset Start offset in bytes.
   * @param cnt Cells count.
   * @param blen Cell length in bytes.
   * @return vok on success, error code otherwise.
   */
  verr Apply(std::vector<uint8_t> &memblksrc, size_t offset, int cnt, int blen);

private:
  const uint8_t *bptr = nullptr;
  size_t tblsize = 0;
  size_t bitpos = 0;
  int layerscount = 0;
  bool tbleof = false;
  int fmtver_ = 1;   ///< Format version (1 = std, 2 = fpga)
  int bsize_exp_ = 0;///< Block size exponent from v2 header

  static constexpr int LAYS_CNT = 32;
  static constexpr int SIZE_META = 32;
  static constexpr int SIZE_RESO = 256;

  uint8_t metatbl[SIZE_META * LAYS_CNT] = {};
  uint8_t resotbl[SIZE_RESO * LAYS_CNT] = {};

  /**
   * @brief Decode all layers from the table buffer (v1).
   * @return vok on success, error code otherwise.
   */
  verr DecodeLayers();

  /**
   * @brief Decode all layers from the table buffer (v2).
   * @return vok on success, error code otherwise.
   */
  verr DecodeLayersV2();

  /**
   * @brief Decode one layer from the table buffer (v1).
   * @param layn Layer index.
   * @return vok on success.
   */
  verr DecodeLayer(int layn);

  /**
   * @brief Decode one layer from the table buffer (v2).
   * @param layn Layer index.
   * @return vok on success.
   */
  verr DecodeLayerV2(int layn);

  /**
   * @brief Read and log 4-byte layer premeta mask.
   * @param layn Layer index.
   * @param premeta Output premeta bytes.
   */
  void ReadPremeta(int layn, uint8_t *premeta);

  /**
   * @brief Decode layer metadata bytes using premeta mask.
   * @param premeta Layer premeta mask.
   * @param layn Layer index.
   */
  void DecodeMetaBytes(const uint8_t *premeta, int layn);

  /**
   * @brief Decode layer drop table bytes using metadata mask.
   * @param layn Layer index.
   */
  void DecodeResoBytes(int layn);

  /**
   * @brief Read one bit from buffer at current bit position and advance it.
   * @param ptr Buffer pointer.
   * @param pos Bit position counter (MSB-first within each byte).
   * @return true if bit is set, false otherwise.
   */
  static bool ReadBit(const uint8_t *ptr, size_t &pos);

  /**
   * @brief Read one byte from the table buffer at current bit position.
   * @return Read byte value, or 0 if the table buffer is exhausted.
   */
  uint8_t ReadTableByte();

  /**
   * @brief Restore one cell values from layer tables.
   * @param memblksrc Transformed data buffer.
   * @param offset Start offset in bytes.
   * @param celln Cell index.
   * @param blen Cell length in bytes.
   * @return vok on success, error code otherwise.
   */
  verr RecoverCell(std::vector<uint8_t> &memblksrc, size_t offset, int celln, int blen);
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropReso/VHRDropReso.hpp
 * Revision         : 0.2.1
 * Content size     : 3497
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : e1c1689eab48692a867bc044cd95e460
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */