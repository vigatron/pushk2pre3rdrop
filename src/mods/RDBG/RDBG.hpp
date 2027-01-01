/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/RDBG/RDBG.hpp
 * Content size  : 2232
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : f31eac9ca5c880c052fd158278d447d2
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <cstdint>
#include <string>
#include <vector>

/**
 * @brief Debug logger writing text to console and optional log file.
 */
class RDBG {
public:
  RDBG();
  ~RDBG();

  /**
   * @brief Set module id and open log file for writing.
   * @param idd Module identifier.
   * @param fname Path to log file.
   */
  void setid(uint8_t idd, std::string fname);

  /** @brief Enable or disable all debug output (console + file). */
  void setEnabled(bool enabled);

  /** @brief Flush pending output. */
  void fls();

  /** @brief Write newline. */
  void nwl();

  /** @brief Write single space separator. */
  void sep();

  /**
   * @brief Write value as two hexadecimal digits.
   * @param v Byte value.
   */
  void hx8(uint8_t v);

  /**
   * @brief Write message line with newline.
   * @param msg Message text.
   */
  void msg(std::string msg);

  /**
   * @brief Write message text without newline.
   * @param msg Message text.
   */
  void ttt(std::string msg);

  /**
   * @brief Write formatted message with one integer argument.
   * @param msg Format string.
   * @param val Integer value.
   */
  void i1t(std::string msg, int val);

  /**
   * @brief Write formatted message with two integer arguments.
   * @param msg Format string.
   * @param val1 First integer value.
   * @param val2 Second integer value.
   */
  void i2t(std::string msg, int val1, int val2);

  /**
   * @brief Write formatted message with three integer arguments.
   * @param msg Format string.
   * @param val1 First integer value.
   * @param val2 Second integer value.
   * @param val3 Third integer value.
   */
  void i3t(std::string msg, int val1, int val2, int val3);

  /**
   * @brief Dump memory buffer as hexadecimal bytes.
   * @param ptr Buffer pointer.
   * @param length Number of bytes.
   * @param align Alignment padding length, -1 to disable.
   */
  void mem(const uint8_t *ptr, int length, int align = -1);

  /**
   * @brief Dump byte vector as hexadecimal bytes.
   * @param arr Source vector.
   */
  void mem(const std::vector<uint8_t> &arr);

  /**
   * @brief Dump memory block as hexadecimal table.
   * @param ptr Buffer pointer.
   * @param w Number of bytes.
   * @param icnt Bytes per row.
   */
  void blk(const uint8_t *ptr, int w, int icnt = 32);

private:
  uint8_t id;
};

extern RDBG dbg;
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/RDBG/RDBG.hpp
 * Revision         : 0.2.1
 * Content size     : 2232
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : f31eac9ca5c880c052fd158278d447d2
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */