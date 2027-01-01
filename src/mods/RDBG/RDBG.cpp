/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/RDBG/RDBG.cpp
 * Content size  : 3134
 * Date / Time   : 01-01-2027 22:49:29
 * MD5           : 7bbc32c39a60edb7ea6344c0703f9b47
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "RDBG.hpp"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

#define OUT_BUF_MAX 512

static char outBuf[OUT_BUF_MAX];
static std::ofstream outFile;

namespace {

// Initialize the file stream
bool Init(const std::string &filename) {
  outFile.open(filename, std::ios::out | std::ios::trunc);
  if (!outFile.is_open()) {
    std::cerr << "Failed to open file: " << filename << "\n";
    return false;
  }
  return true;
}

// Master switch for all debug output (console + file)
bool g_dbg_enabled = true;

// Write a string to the file
void Write(const std::string &text) {
  if (!g_dbg_enabled)
    return;
  if (outFile.is_open()) {
    outFile << text;
  }
  std::cout << text;
}

// Write a char* to the file
void Write(const char *text) {
  if (!g_dbg_enabled)
    return;
  if (outFile.is_open()) {
    outFile << text;
  }
  std::cout << text;
}

// Close the file explicitly
void Close() {
  if (outFile.is_open()) {
    outFile.close();
  }
}

} // namespace

static const std::vector<std::string> arrhex = {"0", "1", "2", "3", "4", "5",
                                                "6", "7", "8", "9", "A", "B",
                                                "C", "D", "E", "F"};
static const std::string _nl = "\n";
static const std::string _sep = " ";

// --------------------------------------------------------------------------

RDBG::RDBG() : id(0) {}

RDBG::~RDBG() { Close(); }

void RDBG::setid(uint8_t idd, std::string fname) {
  id = idd;
  Close();
  Init(fname);
}

void RDBG::setEnabled(bool enabled) {
  g_dbg_enabled = enabled;
}

void RDBG::fls() {}

void RDBG::nwl() { Write(_nl); }

void RDBG::sep() { Write(_sep); }

void RDBG::hx8(uint8_t v) {
  Write(arrhex[(v >> 4) & 0xF]);
  Write(arrhex[v & 0xF]);
}

void RDBG::msg(std::string msg) {
  Write(msg);
  nwl();
}

void RDBG::ttt(std::string msg) { Write(msg); }

void RDBG::i1t(std::string msg, int val) {
  snprintf(outBuf, OUT_BUF_MAX, msg.c_str(), val);
  Write(outBuf);
}

void RDBG::i2t(std::string msg, int val1, int val2) {
  snprintf(outBuf, OUT_BUF_MAX, msg.c_str(), val1, val2);
  Write(outBuf);
}

void RDBG::i3t(std::string msg, int val1, int val2, int val3) {
  snprintf(outBuf, OUT_BUF_MAX, msg.c_str(), val1, val2, val3);
  Write(outBuf);
}

void RDBG::mem(const uint8_t *ptr, int length, int align) {
  for (int i = 0; i < length; i++) {
    hx8(ptr[i]);
    if (i != (length - 1))
      sep();
  }
  if (align != -1) {
    int ins = align - length;
    for (int i = 0; i < ins; i++) {
      msg("   ");
    }
  }
}

void RDBG::mem(const std::vector<uint8_t> &arr) {
  for (size_t i = 0; i < arr.size(); i++) {
    if (!(i % 8))
      sep();
    hx8(arr[i]);
    sep();
  }
}

void RDBG::blk(const uint8_t *ptr, int w, int icnt) {
  int rows = (w / icnt) + ((w % icnt) ? 1 : 0);
  for (int j = 0; j < rows; j++) {
    int offs = j * icnt;
    int cnt = (j != (rows - 1)) ? icnt : (w - offs);
    i2t("%8d %8X : ", offs, offs);
    for (int i = 0; i < cnt; i++) {
      uint8_t v = ptr[offs + i];
      if (!(i % 8)) {
        sep();
      }
      i1t("%.2x ", v);
    }
    nwl();
  }
  fls();
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/RDBG/RDBG.cpp
 * Revision         : 0.2.1
 * Content size     : 3134
 * Date / Time      : 01-01-2027 22:49:29
 * MD5              : 7bbc32c39a60edb7ea6344c0703f9b47
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */