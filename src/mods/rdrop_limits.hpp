/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.0
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/rdrop_limits.hpp
 * Content size  : 209
 * Date / Time   : 27-12-2026 04:45:00
 * MD5           : ca2f758e68b623a86fac56d250a0935d
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

/** @brief Minimum RDROP block size in bytes. */
constexpr int RDROP_BLOCK_SIZE_MIN = 1;

/** @brief Maximum RDROP block size in bytes (16 KiB). */
constexpr int RDROP_BLOCK_SIZE_MAX = 16 * 1024;
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/rdrop_limits.hpp
 * Revision         : 0.2.0
 * Content size     : 209
 * Date / Time      : 27-12-2026 04:45:00
 * MD5              : ca2f758e68b623a86fac56d250a0935d
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */