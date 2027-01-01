/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/appargs/VHAppArgs.hpp
 * Content size  : 2817
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : 0b7479a274e5cffe29a038bbe04e5bbd
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

// vhplatform.hpp must be included before argsparser.hpp: it defines
// VHPLATFORM_INCLUDED and the global verr/vok/verrmsg used by vhlibargs.
#include "vhplatform.hpp"
#include "argsparser.hpp"

#include <string>
#include <vector>

/**
 * @brief Command-line arguments wrapper around vhlibargs.
 *
 * @details Registers all supported CLI keys of pushk2pre3rdrop and exposes
 *          typed getters for split/merge parameters and meta flags.
 */
class VHAppArgs
{
public:
    /**
     * @brief Constructs parser and registers all CLI keys.
     * @param argc Argument count.
     * @param argv Argument vector.
     * @param version Application version string.
     */
    VHAppArgs(int argc, char **argv, const std::string &version);

    /**
     * @brief Parses command line arguments.
     * @return vok on success, non-zero error code otherwise.
     */
    verr Parse();

    /**
     * @brief Checks whether version flag was requested.
     * @return true if -v or --version was passed.
     */
    bool IsVersion() const;

    /**
     * @brief Checks whether help flag was requested.
     * @return true if -h or --help was passed.
     */
    bool IsHelp() const;

    /**
     * @brief Returns activated command.
     * @return "-split", "-merge" or empty string.
     */
    std::string Command() const;

    /**
     * @brief Returns validated file argument value.
     * @param key Argument name.
     * @return File path or empty string.
     */
    std::string GetFile(const std::string &key) const;

    /**
     * @brief Returns integer argument value.
     * @param key Argument name.
     * @return Integer value or 0.
     */
    int GetInt(const std::string &key) const;

    /**
     * @brief Returns format version parameter (-fmtver): 1 = std, 2 = fpga.
     * @return Format version value (1 or 2).
     */
    int GetFmtVer() const;

    /**
     * @brief Checks whether quiet flag was requested.
     * @return true if -quiet was passed.
     */
    bool IsQuiet() const;

    /**
     * @brief Checks whether positional (non-key) arguments were given.
     * @return true if at least one positional argument exists.
     */
    bool HasPositional() const;

    /**
     * @brief Checks whether the key was explicitly passed on the command line.
     * @param key Argument name.
     * @return true if the key was present in argv.
     */
    bool Given(const std::string &key) const;

    /**
     * @brief Prints usage information for all registered keys.
     */
    void ShowUsage();

private:
    /**
     * @brief Registers all supported command line arguments.
     */
    void RegisterKeys();

    VHArgsParser::VHCmdLineParser parser_;          ///< Underlying parser
    std::vector<VHArgsParser::VHArgTypeBase> keys_; ///< Registered argument descriptors
    int argc_;                                      ///< Argument count
    char **argv_;                                   ///< Argument vector
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/appargs/VHAppArgs.hpp
 * Revision         : 0.2.1
 * Content size     : 2817
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : 0b7479a274e5cffe29a038bbe04e5bbd
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */