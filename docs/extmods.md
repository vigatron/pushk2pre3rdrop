# External modules (`src/extmods`)

External libraries are attached to the project as git submodules in `src/extmods/`.

> **Read-only:** everything inside `src/extmods/` is third-party code.
> Submodules must not be modified or edited in this repository; they may only
> be used (including analysis) in read-only mode.

## Libraries

| Library | Version | Repository | CMake target | Purpose |
| --- | --- | --- | --- | --- |
| vhlibplatform | 0.5.0 | <https://github.com/vigatron/vhlibplatform> | `vhlib_platform` | Platform utilities: `verr`/`vok`/`verrmsg`, `VHBits`, assertions, constants |
| vhlibargs | 0.2.1 | <https://github.com/vigatron/vhlibargs> | `vhlib_args` | Header-only C++17 command-line arguments parser (`argsparser.hpp`) |
| vhlibfsys | 0.1.4 | <https://github.com/vigatron/vhlibfsys> | `vhlib_fsys` | Filesystem helpers and 64-bit binary file I/O (`VHFile`, `VHFSYS`) |

## Clone and update

Clone the project with submodules:

```bash
git clone --recurse-submodules git@github.com:vigatron/pushk2pre3rdrop.git
```

Fetch submodules in an existing checkout:

```bash
git submodule update --init --recursive
```

The exact versions used by the project are pinned by the submodule commits in
the repository. To update the working tree to those pinned commits:

```bash
git submodule update --recursive
```

## Adding submodules (if they are not connected yet)

Run from the repository root:

```bash
git submodule add https://github.com/vigatron/vhlibplatform src/extmods/vhlibplatform
git submodule add https://github.com/vigatron/vhlibargs src/extmods/vhlibargs
git submodule add https://github.com/vigatron/vhlibfsys src/extmods/vhlibfsys
```

## Build integration

At the moment `vhlibplatform`, `vhlibargs` and `vhlibfsys` are connected via
`add_subdirectory` and linked as `vhlib_platform`, `vhlib_args` and `vhlib_fsys`.
`vhlibargs` is used for command-line parsing in `src/mods/appargs/VHAppArgs`.
`vhlibfsys` is used for filesystem checks and binary file I/O in
`src/funcsplit.cpp`, `src/funcmerge.cpp` and `src/mods/VHRDropLayers/VHRDropLayers.cpp`.
