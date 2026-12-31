# Building a PalletStudio Software Update Package (`.ducoserv`)

English | [简体中文](./README.zh-CN.md)

This guide describes how to assemble a PalletStudio software update package and produce the `.ducoserv` archive that is deployed to robot workstations.

A `.ducoserv` file is a gzip-compressed tar archive of the `PalletStudio/` directory. It is created by `update_package.sh` and applied on the target workstation by `PalletStudio/.script/update.sh`.

## Prerequisites

- A complete `package/` release staging directory containing `PalletStudio/` and `update_package.sh`.
- Build artifacts ready: the compiled shared libraries (`.so` / versioned `.so.*` files), the `palletstation` executable, and the built front-end `dist/` directory.
- (Only if the collaborative robot SDK changed) The updated SDK libraries and headers.
- All palletizing jobs stopped on any workstation used for testing.

### Directory Layout

Paths below are relative to the `package/` directory (the directory that contains `update_package.sh`):

```text
package/
├── update_package.sh                       Packaging script
└── PalletStudio/
    ├── palletstation                       Main executable
    ├── run_lib/                            Compiled runtime libraries
    ├── DMPallectFileSystem/
    │   └── dist/                           Compiled front-end files
    ├── 3rdparty/
    │   └── ducocobot/
    │       ├── lib/                        Cobot SDK libraries
    │       └── include/                    Cobot SDK headers
    ├── .config/
    ├── .script/
    └── update/                             Must be empty before packaging
```

## Step 1: Copy the Compiled Libraries

Copy the compiled `.lib` (shared library) files produced by the build into:

```text
PalletStudio/run_lib/
```

Place the files at the same level as the existing libraries in that folder, for example:

```text
PalletStudio/run_lib/
├── libpallect_config_plugin.so -> libpallect_config_plugin.so.1.0.0
├── libpallect_config_plugin.so.1.0.0
├── libpluma.so -> libpluma.so.1.0.0
├── libpluma.so.1.0.0
├── lib_sapp_common.so -> lib_sapp_common.so.1.0.0
├── lib_sapp_common.so.1.0.0
├── libsapp.so -> libsapp.so.1.0.0
├── libsapp.so.1.0.0
├── libs_common.so -> libs_common.so.1.0.0
└── libs_common.so.1.0.0
```

> **Note:** `run_lib/` uses versioned `.so.*` files together with unversioned symbolic links (`libxxx.so -> libxxx.so.1.0.0`). When replacing a library, make sure both the versioned file and its symlink are present and point to the new version, otherwise the executable may fail to load the library at startup.

## Step 2: Copy the `palletstation` Executable

Copy the compiled `palletstation` executable into:

```text
PalletStudio/
```

Put it at the top level of `PalletStudio/`, alongside `run_lib/`, `DMPallectFileSystem/`, `.config/`, `.script/`, and `README.md` — **not** inside a subdirectory.

Ensure the executable permission is preserved:

```bash
chmod +x PalletStudio/palletstation
```

## Step 3: Copy the Front-End `dist` Directory

Copy the compiled front-end `dist` directory into:

```text
PalletStudio/DMPallectFileSystem/
```

Put it at the same level as `config/`, `globalization/`, `project/`, `logs/`, `.info`, and `.settings.json`, so the resulting layout is:

```text
PalletStudio/DMPallectFileSystem/dist/
├── index.html
├── favicon.ico
├── css/
├── js/
└── img/
```

Replace the existing `dist/` contents with the new build. The directory itself must be named `dist` and must contain `index.html` and the asset folders directly — do not nest an extra `dist/dist/` level. The update script removes and recreates `DMPallectFileSystem/dist` on the target workstation, so all front-end files must be inside this directory.

## Step 4 (Conditional): Update the Collaborative Robot SDK

**Only perform this step if the collaborative robot SDK files have been updated.** Otherwise leave `3rdparty/ducocobot/` unchanged.

Place the updated SDK library files in:

```text
PalletStudio/3rdparty/ducocobot/lib/
```

Place the updated SDK header files in:

```text
PalletStudio/3rdparty/ducocobot/include/
```

For example:

```text
PalletStudio/3rdparty/ducocobot/
├── lib/
│   ├── libDucoCobotAPI.a
│   └── libDucoCobotAPI.so
└── include/
    └── DucoCobot.h
```

Replace the corresponding files in place and keep the same file names, as the build/runtime setup expects the libraries under `lib/` and the headers under `include/`.

## Step 5: Generate the `.ducoserv` Package

Open a terminal in the `package/` directory (the directory containing both `PalletStudio/` and `update_package.sh`) and run:

```bash
cd /path/to/package
./update_package.sh
```

The script contains:

```bash
tar -czvf PalletStudio-V2.1.6.ducoserv ./PalletStudio
```

It compresses the `./PalletStudio` directory into a `.ducoserv` archive in the current directory, for example:

```text
package/PalletStudio-V2.1.6.ducoserv
```

> **Important:** Run the script from `package/`. If you run it from another working directory, `./PalletStudio` will not be found or the archive will contain the wrong path structure.

### Set the Release Version

Before packaging a new release, update the output archive name in `update_package.sh` to match the release version (for example, `PalletStudio-V2.1.7.ducoserv`). Keep the version string consistent with:

- `PalletStudio/.config/config.json` — the `version` field
- `PalletStudio/DMPallectFileSystem/.info` — the `version` value

## Pre-Packaging Checklist

- [ ] All updated `.so` files are in `PalletStudio/run_lib/` and their `.so` symlinks resolve correctly.
- [ ] `PalletStudio/palletstation` is at the top level and has executable permissions (`.script/update.sh` copies it without setting `+x`).
- [ ] The new front-end build is in `PalletStudio/DMPallectFileSystem/dist/` with `index.html` at its root.
- [ ] If the cobot SDK changed, updated libraries are in `3rdparty/ducocobot/lib/` and headers in `3rdparty/ducocobot/include/`.
- [ ] `PalletStudio/update/` is empty (no stale `.ducoserv` files).
- [ ] The archive name in `update_package.sh` matches the intended release version and matches `.config/config.json` and `DMPallectFileSystem/.info`.
- [ ] The generated `.ducoserv` file is extracted and tested on a workstation before distribution.

## Verifying the Archive

Check the archive contents and structure before delivery:

```bash
tar -tzf PalletStudio-V2.1.6.ducoserv | head -n 30
```

Confirm that entries start with `PalletStudio/` and that `PalletStudio/palletstation`, `PalletStudio/run_lib/`, `PalletStudio/DMPallectFileSystem/dist/`, and `PalletStudio/3rdparty/ducocobot/` are present.

