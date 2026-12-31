# PalletStation

English | [简体中文](./README.zh-CN.md)

An integrated frontend and backend software system for collaborative robot palletizing workstations. It provides automatic pallet-pattern planning and 3D visual configuration, robot motion control, teach-point management, lifting-column and gripper/suction I/O control, palletizing state machine scheduling, and MES integration interfaces.

## Repository Structure

```text
.
├── palletstation/                # Backend control & planning service (Linux C++14 / CMake / WebSocket & HTTP MES)
├── palletstation-ui/             # Frontend HMI web application (Vue 3 / TypeScript / Element Plus / Three.js)
├── package/                      # Release staging directory, packaging script (`update_package.sh`), and packaging guide
├── LICENSE                       # Apache License, Version 2.0 full text
├── NOTICE                        # Apache-2.0 Section 4(d) attribution & embedded third-party notices
├── DISCLAIMER.md                 # Industrial application risk notice and liability limitation statement
├── THIRD_PARTY_NOTICES.md        # Third-party open-source & external dependency notices (English)
└── THIRD_PARTY_NOTICES.zh-CN.md  # Third-party open-source & external dependency notices (Simplified Chinese)
```

- **Backend documentation**: See [palletstation/README.md](./palletstation/README.md) for architecture, build requirements, runtime layout, and HMI/MES interfaces.
- **Frontend documentation**: See [palletstation-ui/README.md](./palletstation-ui/README.md) for tech stack, development setup, production build, and i18n scripts.
- **Packaging documentation**: See [package/README.md](./package/README.md) for assembling a `.ducoserv` software update package for robot workstations.

## Quick Start

### 1. Backend Build & Run (Linux x86_64)

The backend requires CMake 3.10+, a C++14 compiler, Boost, WebSocket++, Lua 5.3, Eigen3, zlib, RapidJSON, spdlog, libuuid, and the proprietary **Duco Cobot SDK** (obtained separately and placed under `palletstation/3rdparty/ducocobot/`). See [palletstation/README.md](./palletstation/README.md) for full details.

```bash
cd palletstation
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
./build/application/palletstation .
```

### 2. Frontend Development & Build

```bash
cd palletstation-ui
npm install
npm run serve   # Local development server with hot reload
npm run build   # Production build
```

### 3. Packaging & Update Archive (`.ducoserv`)

To assemble a deployable `.ducoserv` update package for robot workstations:

1. Copy the compiled backend shared libraries (`.so` / `.so.*` and symlinks) into `package/PalletStudio/run_lib/`.
2. Copy the compiled `palletstation` executable into `package/PalletStudio/` (ensure `+x` permission is preserved).
3. Copy the compiled frontend `dist/` directory into `package/PalletStudio/DMPallectFileSystem/dist/`.
4. Update the version string in `package/update_package.sh`, `package/PalletStudio/.config/config.json`, and `package/PalletStudio/DMPallectFileSystem/.info`, then run the packaging script from `package/`:

```bash
cd package
./update_package.sh
```

For full assembly steps, optional cobot SDK updates, pre-packaging checklist, and archive verification, see [package/README.md](./package/README.md).

---

## Industrial Safety Notice

**Before connecting to real industrial hardware, perform a thorough risk assessment and verify all independent safety safeguards.** Software defects, communication interruptions, or configuration errors may cause unexpected robot motion, downtime, property damage, or personal injury. Where personnel safety is involved, never rely solely on this software, its HMI, or sample configurations for emergency stop (E-stop) or safety interlocks.

Please read the [Industrial Application Risk Notice and Liability Limitation Statement](./DISCLAIMER.md) before use to understand the warranty scope, liability limitations, and legal exceptions.

## License

Copyright 2026 DUCO Robots CO., LTD.

Except as otherwise noted in specific files or third-party components, PalletStation is licensed under the [Apache License, Version 2.0](./LICENSE) (SPDX identifier: `Apache-2.0`).

Subject to the terms of the license, you may use this project in commercial products, modify the code, integrate it into closed-source software, and sell or distribute it alongside software or hardware equipment. This license does not require you to disclose the source code of your own applications or your modifications.

When redistributing this project or derivative works, you must include a complete copy of [LICENSE](./LICENSE), prominently mark any modified files, retain applicable copyright, patent, trademark, and attribution notices in source distributions, and retain applicable notices from [NOTICE](./NOTICE) in accordance with Section 4(d) of the license.

Third-party open-source components and external proprietary dependencies (such as the robot control SDK) are governed by their respective licenses; see [THIRD_PARTY_NOTICES.md](./THIRD_PARTY_NOTICES.md) for details. This summary is for convenience only; the authoritative terms are in the respective license texts.
