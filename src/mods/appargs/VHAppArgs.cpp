/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/appargs/VHAppArgs.cpp
 * Content size  : 4449
 * Date / Time   : 01-01-2027 22:38:04
 * MD5           : 8ce76e1d30f36f601173c4929eddbe18
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHAppArgs.hpp"
#include "rdrop_limits.hpp"

#include <climits>

using namespace VHArgsParser;

/**
 * @brief Constructor. Stores argc/argv and configures application metadata.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @param version Application version string.
 */
VHAppArgs::VHAppArgs(int argc, char **argv, const std::string &version)
    : argc_(argc), argv_(argv)
{
    parser_.setAppName("pushk2pre3rdrop");
    parser_.setAppDesc("RDROP split/merge filter. V" + version);

    RegisterKeys();
}

/**
 * @brief Registers all supported command line arguments.
 */
void VHAppArgs::RegisterKeys()
{
    // Mutually exclusive commands
    keys_.push_back(VHCLIArgCmd("-split", "split source file into transformed file and RDROP table"));
    keys_.push_back(VHCLIArgCmd("-merge", "restore source file from transformed file and RDROP table"));

    // File parameters
    keys_.push_back(VHCLIArgFile("-infile", "", "input file (required)"));
    keys_.push_back(VHCLIArgFile("-rdroptbl", "", "RDROP table file (required)"));
    keys_.push_back(VHCLIArgFile("-outfile", "", "output file (required)"));
    keys_.push_back(VHCLIArgFile("-outlogfolder", "", "folder for split logs (optional, split only)"));

    // Integer parameters
    keys_.push_back(VHCLIArgInt("-offset", 0, 0, INT_MAX/2, "start offset in bytes (default 0)"));
    keys_.push_back(VHCLIArgInt("-count", 0, 0, INT_MAX/2, "number of blocks to process, 1..256, 0 = auto (default 0)"));
    keys_.push_back(VHCLIArgInt("-blocksize", 0, RDROP_BLOCK_SIZE_MIN, RDROP_BLOCK_SIZE_MAX, "block size in bytes, 1..16384 (required)"));
    keys_.push_back(VHCLIArgInt("-laysmax", 16, 1, 32, "maximum RDROP layers for split, 1..32 (default 16, split only)"));
    keys_.push_back(VHCLIArgInt("-fmtver", 1, 1, 2, "RDROP table format version: 1=std, 2=fpga (default 1)"));

    // Meta flags
    keys_.push_back(VHCLIArgOpt("-v", false, "print version and exit"));
    keys_.push_back(VHCLIArgOpt("--version", false, "print version and exit"));
    keys_.push_back(VHCLIArgOpt("-h", false, "print help and exit"));
    keys_.push_back(VHCLIArgOpt("--help", false, "print help and exit"));
    keys_.push_back(VHCLIArgOpt("-quiet", false, "suppress debug output"));
}

/**
 * @brief Parses the command line.
 * @return vok (0) on success, non-zero error code otherwise.
 */
verr VHAppArgs::Parse()
{
    return parser_.ParseCommandLine(keys_, argc_, argv_);
}

/**
 * @brief Checks whether the version flag was requested.
 * @return true if -v or --version is present.
 */
bool VHAppArgs::IsVersion() const
{
    return parser_.GetOpt("-v") || parser_.GetOpt("--version");
}

/**
 * @brief Checks whether the help flag was requested.
 * @return true if -h or --help is present.
 */
bool VHAppArgs::IsHelp() const
{
    return parser_.GetOpt("-h") || parser_.GetOpt("--help");
}

bool VHAppArgs::IsQuiet() const
{
    return parser_.GetOpt("-quiet");
}

/**
 * @brief Returns the activated operation command.
 * @return "-split", "-merge" or empty string.
 */
std::string VHAppArgs::Command() const
{
    return parser_.GetCommand();
}

/**
 * @brief Returns a validated file path argument.
 * @param key Argument name.
 * @return File path or empty string.
 */
std::string VHAppArgs::GetFile(const std::string &key) const
{
    return parser_.GetFileName(key);
}

/**
 * @brief Returns an integer argument.
 * @param key Argument name.
 * @return Integer value or 0.
 */
int VHAppArgs::GetInt(const std::string &key) const
{
    return parser_.GetInt(key);
}

/**
 * @brief Returns format version parameter (-fmtver).
 * @return Format version value (1 = std, 2 = fpga).
 */
int VHAppArgs::GetFmtVer() const
{
    return parser_.GetInt("-fmtver");
}

/**
 * @brief Checks whether unexpected positional arguments were given.
 * @return true if at least one positional argument exists.
 */
bool VHAppArgs::HasPositional() const
{
    return !parser_.singles().empty();
}

/**
 * @brief Checks whether the key was explicitly passed on the command line.
 * @param key Argument name.
 * @return true if the key was present in argv.
 */
bool VHAppArgs::Given(const std::string &key) const
{
    for (size_t i = 0; i < keys_.size(); ++i)
    {
        if (keys_[i].keyname == key)
            return parser_.GetKeyByIndex(i).isParsed();
    }

    return false;
}

/**
 * @brief Prints usage/help text.
 */
void VHAppArgs::ShowUsage()
{
    parser_.ShowUsage(keys_);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/appargs/VHAppArgs.cpp
 * Revision         : 0.2.1
 * Content size     : 4449
 * Date / Time      : 01-01-2027 22:38:04
 * MD5              : 8ce76e1d30f36f601173c4929eddbe18
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */