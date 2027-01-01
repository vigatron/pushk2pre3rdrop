/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/main.cpp
 * Content size  : 2024
 * Date / Time   : 01-01-2027 22:38:04
 * MD5           : 124ca6feb9751ce630fb96ee65f75eb3
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "vhplatform.hpp"

#include "app_version.hpp"
#include "VHAppArgs.hpp"
#include "errors.hpp"
#include "RDBG/RDBG.hpp"

#include <iostream>
#include <string>

#ifdef APP_NAME_STR
const std::string APP_NAME = APP_NAME_STR;
#else
const std::string APP_NAME = "pushk2pre3rdrop";
#endif

verr func_split(const VHAppArgs &args);
verr func_merge(const VHAppArgs &args);

/**
 * @brief Prints application name and version.
 */
void ShowVersion()
{
    std::cout << "AppName: " << APP_NAME << " ver " << APP_VERSION << std::endl;
}

/**
 * @brief Application entry point.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return Process exit code (0 on success, non-zero on error).
 */
int main(int argc, char *argv[])
{
    VHAppArgs args(argc, argv, APP_VERSION);

    // No params
    if (argc < 2)
    {
        ShowVersion();
        args.ShowUsage();
        return eOk;
    }

    verr rret = args.Parse();
    if (rret != vok)
    {
        std::cerr << "Error: failed to parse command-line arguments (code " << rret << ")" << std::endl;
        return static_cast<int>(rret);
    }

    if (args.IsQuiet())
        dbg.setEnabled(false);

    if (args.IsVersion())
    {
        ShowVersion();
        return eOk;
    }

    if (args.IsHelp())
    {
        ShowVersion();
        args.ShowUsage();
        return eOk;
    }

    if (args.HasPositional())
    {
        std::cout << "Unexpected positional arguments. Use -split or -merge." << std::endl;
        args.ShowUsage();
        return eError_InvalidParams;
    }

    const std::string cmd = args.Command();

    if (cmd == "-split")
        rret = func_split(args);
    else if (cmd == "-merge")
        rret = func_merge(args);
    else
    {
        std::cout << "Invalid command. Use -split or -merge." << std::endl;
        args.ShowUsage();
        return eError_InvalidCommand;
    }

    // Error ?
    if (rret != vok)
        std::cout << "Error code: " << std::to_string(rret) << std::endl;

    return static_cast<int>(rret);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/main.cpp
 * Revision         : 0.2.1
 * Content size     : 2024
 * Date / Time      : 01-01-2027 22:38:04
 * MD5              : 124ca6feb9751ce630fb96ee65f75eb3
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */