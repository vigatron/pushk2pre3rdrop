/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.0
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/errors.hpp
 * Content size  : 401
 * Date / Time   : 27-12-2026 04:45:00
 * MD5           : 813381c8d6c99102179597fc00729efc
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

enum enError {
  eOk = 0,
  eUnsupported,
  eError_NoParams,
  eError_InvalidCommand,
  eError_InvalidParam_Offset,
  eError_InvalidParamsCount,
  eError_InvalidParams,
  eError_InvalidFile_Input,
  eError_InvalidFile_rtbl,
  eError_InvalidFile_Output,
  eError_EmptySourceFile,
  eError_BoundsCheckFailed,
  eError_ProcessError,
  eError_CantWrite_Outfile,
  eError_CantWrite_Outtbl,
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/errors.hpp
 * Revision         : 0.2.0
 * Content size     : 401
 * Date / Time      : 27-12-2026 04:45:00
 * MD5              : 813381c8d6c99102179597fc00729efc
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */