/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/funcmerge.cpp
 * Content size  : 4996
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : 0c4211f6bfbb6d40fd560d212612d22d
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHAppArgs.hpp"
#include "errors.hpp"
#include "rdrop_limits.hpp"
#include "vhfsys.hpp"

#include "VHRDropReso/VHRDropReso.hpp"

#include "vhplatform.hpp"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

//-----------------------------------------------------------
/**
 * @brief Runs RDROP merge mode using parsed command line parameters.
 * @param args Parsed command line arguments.
 * @return vok on success, non-zero error code otherwise.
 */
verr func_merge(const VHAppArgs &args)
{
    if (args.Given("-laysmax"))
        return verrmsg(eError_InvalidParams, "func_merge: -laysmax is only valid with -split");
    if (args.Given("-outlogfolder"))
        return verrmsg(eError_InvalidParams, "func_merge: -outlogfolder is only valid with -split");

    // Format version
    const int fmtver = args.GetInt("-fmtver");
    if (fmtver < 1 || fmtver > 2)
        return verrmsg(eError_InvalidParams, "func_merge: -fmtver must be 1 (std) or 2 (fpga)");

    const std::string fname_inp = args.GetFile("-infile");
    const std::string fname_tbl = args.GetFile("-rdroptbl");
    const std::string fname_out = args.GetFile("-outfile");

    if (fname_inp.empty())
        return verrmsg(eError_InvalidParams, "func_merge: -infile is required");
    if (fname_tbl.empty())
        return verrmsg(eError_InvalidParams, "func_merge: -rdroptbl is required");
    if (fname_out.empty())
        return verrmsg(eError_InvalidParams, "func_merge: -outfile is required");

    // Check source file
    if (!VHFSYS::FileExist(fname_inp))
        return eError_InvalidFile_Input;

    // Guard against files too large to hold in memory (max 256 blocks x 16 KiB = 4 MiB)
    constexpr std::uint64_t MAX_FILE_SIZE = 4ull * 1024ull * 1024ull;
    try
    {
        std::uint64_t fsize = std::filesystem::file_size(fname_inp);
        if (fsize > MAX_FILE_SIZE)
            return verrmsg(eError_InvalidFile_Input,
                           "func_merge: source file too large (" +
                           std::to_string(fsize) + " bytes, max " +
                           std::to_string(MAX_FILE_SIZE) + ")");
    }
    catch (const std::filesystem::filesystem_error &)
    {
        return verrmsg(eError_InvalidFile_Input, "func_merge: cannot determine source file size");
    }

    // Check rtable file
    if (!VHFSYS::FileExist(fname_tbl))
        return eError_InvalidFile_rtbl;

    const int offset_arg = args.GetInt("-offset");
    int count = args.GetInt("-count");
    const int blen_arg = args.GetInt("-blocksize");

    if (offset_arg < 0)
        return verrmsg(eError_InvalidParams, "func_merge: invalid -offset");

    // Check source file
    if (!VHFSYS::FileExist(fname_inp))
        return eError_InvalidFile_Input;

    // Check rtable file
    if (!VHFSYS::FileExist(fname_tbl))
        return eError_InvalidFile_rtbl;

    std::vector<uint8_t> memblksrc = VHFSYS::ReadVectorFromFile(fname_inp);
    if (memblksrc.empty())
        return verrmsg(eError_InvalidFile_Input, "source file read issue");

    const size_t offset = static_cast<size_t>(offset_arg);
    if (offset >= memblksrc.size())
        return verrmsg(eError_InvalidParam_Offset,
                       "func_merge: invalid -offset, offset over file size");

    // Load RDROP table first (needed for v2 blocksize from header)
    std::vector<uint8_t> memblkreso = VHFSYS::ReadVectorFromFile(fname_tbl);
    if (memblkreso.empty())
        return verrmsg(eError_InvalidFile_rtbl, "reso table read issue");

    VHRDropReso reso;
    if (reso.RestoreTable(memblkreso, fmtver) != vok)
        return verrmsg(eError_InvalidFile_rtbl, "func_merge: invalid RDROP table");

    // Resolve blocksize: for v2, can be read from table header if not provided
    int blen = blen_arg;
    if (fmtver == 2)
    {
        const int bsize_from_header = 1 << reso.GetBsizeExp();
        if (blen_arg == 0)
        {
            // Not provided: use value from table header
            blen = bsize_from_header;
        }
        else if (blen_arg < RDROP_BLOCK_SIZE_MIN || blen_arg > RDROP_BLOCK_SIZE_MAX)
        {
            return verrmsg(eError_InvalidParams, "func_merge: -blocksize must be in 1..16384");
        }
        else if (blen_arg != bsize_from_header)
        {
            return verrmsg(eError_InvalidParams,
                           "func_merge: -blocksize does not match table header (expected " +
                           std::to_string(bsize_from_header) + ")");
        }
    }
    else
    {
        // v1: blocksize is required
        if (blen_arg < RDROP_BLOCK_SIZE_MIN || blen_arg > RDROP_BLOCK_SIZE_MAX)
            return verrmsg(eError_InvalidParams, "func_merge: -blocksize must be in 1..16384");
        blen = blen_arg;
    }

    // Resolve count
    if (fmtver == 1)
    {
        // v1: count is required explicitly (per format_v1.md / README)
        if (count == 0)
            return verrmsg(eError_InvalidParams, "func_merge: -count is required for v1 format");
    }
    else
    {
        // v2: auto-calculate from file size if not provided
        if (count == 0)
        {
            const size_t remaining = memblksrc.size() - offset;
            count = static_cast<int>((remaining + static_cast<size_t>(blen) - 1) / static_cast<size_t>(blen));
        }
    }

    if (count < 1 || count > 256)
        return verrmsg(eError_InvalidParams, "func_merge: -count must be in 1..256");

    const size_t last_start =
        offset + static_cast<size_t>(count - 1) * static_cast<size_t>(blen);
    if (last_start >= memblksrc.size())
        return verrmsg(eError_InvalidParams,
                       "func_merge: -count/-blocksize exceed input file size");

    if (reso.Apply(memblksrc, offset, count, blen) != vok)
        return verrmsg(eError_ProcessError, "func_merge: restore process failed");

    if (VHFSYS::WriteVectorToFile(fname_out, memblksrc) != VHFSYS::vok)
        return verrmsg(eError_CantWrite_Outfile, "save results issue");

    return eOk;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/funcmerge.cpp
 * Revision         : 0.2.1
 * Content size     : 4996
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : 0c4211f6bfbb6d40fd560d212612d22d
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */