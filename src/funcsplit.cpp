/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/funcsplit.cpp
 * Content size  : 4395
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : e19f9d927a33c9ffcd00b7bc8c4f4024
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHAppArgs.hpp"
#include "errors.hpp"
#include "rdrop_limits.hpp"
#include "vhfsys.hpp"
#include "VHRDropLayers/VHRDropLayers.hpp"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

//-----------------------------------------------------------
/**
 * @brief Runs RDROP split mode using parsed command line parameters.
 * @param args Parsed command line arguments.
 * @return vok on success, non-zero error code otherwise.
 */
verr func_split(const VHAppArgs &args)
{
    const std::string fname_inp = args.GetFile("-infile");
    const std::string fname_tbl = args.GetFile("-rdroptbl");
    const std::string fname_out = args.GetFile("-outfile");

    // required always for `split`
    if (fname_inp.empty())
        return verrmsg(eError_InvalidParams, "func_split: -infile is required");
    if (fname_tbl.empty())
        return verrmsg(eError_InvalidParams, "func_split: -rdroptbl is required");
    if (fname_out.empty())
        return verrmsg(eError_InvalidParams, "func_split: -outfile is required");

    // Check & Load source file
    if (!VHFSYS::FileExist(fname_inp))
        return verrmsg(eError_InvalidFile_Input, "Source file not found: " + fname_inp);

    // Guard against files too large to hold in memory (max 256 blocks x 16 KiB = 4 MiB)
    constexpr std::uint64_t MAX_FILE_SIZE = 4ull * 1024ull * 1024ull;
    try
    {
        std::uint64_t fsize = std::filesystem::file_size(fname_inp);
        if (fsize > MAX_FILE_SIZE)
            return verrmsg(eError_InvalidFile_Input,
                           "func_split: source file too large (" +
                           std::to_string(fsize) + " bytes, max " +
                           std::to_string(MAX_FILE_SIZE) + ")");
    }
    catch (const std::filesystem::filesystem_error &)
    {
        return verrmsg(eError_InvalidFile_Input, "func_split: cannot determine source file size");
    }

    std::vector<uint8_t> arrsrc = VHFSYS::ReadVectorFromFile(fname_inp);
    if (!arrsrc.size())
        return verrmsg(eError_EmptySourceFile, "Empty source file");

    //
    const int param_offs = args.GetInt("-offset");
    if (param_offs < 0)
        return verrmsg(eError_InvalidParams, "func_split: invalid -offset");
    if (static_cast<size_t>(param_offs) >= arrsrc.size())
        return verrmsg(eError_InvalidParam_Offset, "Invalid param value - offset over fsize");

    //
    const uint32_t param_bsize = args.GetInt("-blocksize");
    if (param_bsize < RDROP_BLOCK_SIZE_MIN || param_bsize > RDROP_BLOCK_SIZE_MAX)
        return verrmsg(eError_InvalidParams, "func_split: -blocksize must be in 1..16384");

    // If count not set - autocalc
    const int count_arg = args.GetInt("-count");
    if (count_arg < 0 || count_arg > 256)
        return verrmsg(eError_InvalidParams, "func_split: -count must be in 1..256 or 0 for auto");

    // Blocks count, defined or auto-calculated if 0
    uint32_t param_bcount = static_cast<uint32_t>(count_arg);
    if (!param_bcount)
    {
        size_t rsize = arrsrc.size() - static_cast<size_t>(param_offs);
        int blkround = (rsize % static_cast<size_t>(param_bsize)) ? 1 : 0;
        param_bcount = static_cast<uint32_t>((rsize / static_cast<size_t>(param_bsize)) + blkround);
        if (param_bcount > 256)
            return verrmsg(eError_InvalidParams, "func_split: calculated -count exceeds 256");
    }

    const int laysmax = args.GetInt("-laysmax");

    // Format version
    const int fmtver = args.GetInt("-fmtver");
    if (fmtver < 1 || fmtver > 2)
        return verrmsg(eError_InvalidParams, "func_split: -fmtver must be 1 (std) or 2 (fpga)");

    // v2 requires blocksize to be a power of 2 and <= 4096
    if (fmtver == 2)
    {
        if (param_bsize < 1 || param_bsize > 4096)
            return verrmsg(eError_InvalidParams, "func_split: -blocksize must be 1..4096 for -fmtver 2");
        if ((param_bsize & (param_bsize - 1)) != 0)
            return verrmsg(eError_InvalidParams, "func_split: -blocksize must be a power of 2 for -fmtver 2");
    }

    // Process RDrop
    VHRDropLayers rdrp;

    std::string log_base = fname_out;
    const std::string log_folder = args.GetFile("-outlogfolder");
    if (!log_folder.empty())
    {
        if (VHFSYS::CreateNestedDir(log_folder) != VHFSYS::vok)
            return verrmsg(eError_CantWrite_Outfile,
                           "func_split: cannot create -outlogfolder: " + log_folder);
        log_base = (std::filesystem::path(log_folder) /
                    std::filesystem::path(fname_out).filename())
                       .string();
    }

    const std::string file_log = log_base + ".rdrop_log.txt";

    verr vRetCode = rdrp.Process(arrsrc, param_offs,
                                 static_cast<uint16_t>(param_bsize),
                                 static_cast<uint16_t>(param_bcount),
                                 laysmax, fmtver, file_log);
    if (vRetCode != vok)
        return vRetCode;

    if (!rdrp.writeVectorToFile(fname_out, rdrp.getResultBin()))
        return eError_CantWrite_Outfile;

    if (!rdrp.writeVectorToFile(fname_tbl, rdrp.getResultTbl()))
        return eError_CantWrite_Outtbl;

    // Store original unpacked tables
    if (!rdrp.SaveRDropLayersAsSingleFiles(log_base))
        return eError_CantWrite_Outfile;

    return eOk;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/funcsplit.cpp
 * Revision         : 0.2.1
 * Content size     : 4395
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : e19f9d927a33c9ffcd00b7bc8c4f4024
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */