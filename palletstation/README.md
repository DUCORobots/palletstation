# PalletStation

English | [简体中文](./README.zh-CN.md)

Palletizing control and configuration software for Duco collaborative robot workcells.

PalletStation is a Linux C++14 application built on the Siasun `sapp` plugin/task runtime and the `scommon` utility library. It provides pallet-pattern configuration, automatic stacking layout generation, robot motion control, teach-point management, palletizing state management, and HTTP/WebSocket interfaces for the HMI and MES.

## Features

- **Project management** — Create, delete, rename, import, export, copy, and switch palletizing projects. Every project stores its configuration as human-readable JSON and falls back to the template project when a file is missing or invalid.
- **Pallet and box configuration** — Configure left/right pallet sizes, box dimensions, layer sequences, A/B pattern lists, pallet margins, gaps, layer tolerance, and gripper/sucker settings.
- **Stack layout generation** — Generate and sort A/B layer patterns, split left/right configurations for single- or dual-line workcells, and compute placement poses for approach, place, and lift phases.
- **Palletizing state machine** — Run stacking through a dedicated worker thread and state machine with support for start, pause, stop, resume, fault handling, reset, and recovery. Handles lifting-column control and suction/gripper I/O.
- **Robot integration** — Wraps the Duco Cobot SDK for motion, I/O, load configuration, speed control, teach-pendant mode, safety checks, and reachability detection.
- **Teach points** — Record and move to start point, pick point, pick-wait point, and transition waypoints for the left and right stacks, including enable and lift-linkage flags.
- **Interfaces** —
  - WebSocket task interface used by the PalletStudio HMI.
  - Local HTTP/MES API exposed on port `7410` for status, statistics, project operations, start/stop/enable actions, and stack signals.
- **Persistence** — Atomic JSON file writes and daily logs under the runtime data directory.

## Architecture

```text
application/
├── main.cpp                 Process entry point
├── StartControl.*           Bootstraps sapp, runtime root, plugins, and MES server
├── common/                  Shared settings types
├── pluma/                   Plugin loading support
├── sapp/                    Plugin runtime, task dispatcher, WebSocket/UI push,
│                            file operations, system services, logging
└── pallect_config_plugin/   Domain logic and robot workcell integration
    ├── PallectConfigPlugin.*  Plugin lifecycle, configuration, palletizing control
    ├── PallectConfigTask.*    HMI task handlers (get/set config, start/stop, teach)
    ├── StackingState.*        Palletizing state machine and worker context
    ├── StackGeneration.*      Layer and stack pattern generation
    ├── Algorithm.*            Pattern ordering and geometry utilities
    ├── PosePlanner.*          Placement/approach/lift pose calculations
    ├── RobotManager.*         Duco Cobot SDK wrapper and robot status polling
    ├── Project.*              Project discovery and settings management
    ├── InitConfig.*           Workstation, I/O, and hardware configuration
    ├── ValueType.*            JSON/Lua serialization for configuration types
    ├── WebServerMES.*         HTTP API and WebSocket server (port 7410)
    ├── FileUtil.*             Atomic file writes and safe path operations
    └── common.*               Domain types and enums

deps/s/common/               Siasun common library and bundled third-party headers
3rdparty/ducocobot/          Duco Cobot SDK (headers and libraries)
DMPallectFileSystem/         Default runtime data directory (config and project templates)
```

### Startup flow

1. `main()` creates `sapp::StartControl`, initializes the system, and passes the command-line root directory to the runtime.
2. `StartControl::run()` appends `/DMPallectFileSystem` to the supplied root directory and sets it as the runtime root.
3. The file-operation plugin and `PallectConfigPlugin` are registered with the sapp runtime.
4. `PallectConfigPlugin` loads workstation configuration and the currently selected project, then registers its HMI tasks.
5. `sapp::System::run()` starts the task/event loop.
6. `WebServerMES` starts listening on port `7410`.
7. Palletizing work is executed on demand by `PallectConfigPlugin::runingThread()` using `PalletInsManagement` and its `StackingState` subclasses.

### System states

The main system state machine uses:

| State | Value | Meaning |
| --- | --- | --- |
| `INIT` | 0 | Initializing |
| `REDY` | 1 | Ready / idle |
| `ERROR` | 2 | Fault state |
| `Reset` | 3 | Reset in progress |
| `Runing` | 4 | Running |
| `Pause` | 5 | Paused |

Left and right stacks additionally track their own signal state (`Full`, `Clear`, `Running`, `Ready`).

## Requirements

- Linux x86_64
- Ubuntu 18.04
- CMake 3.10 or newer
- C++14 compiler (for example, GCC or Clang)
- `pthread` and zlib
- Boost.System / Boost.Asio headers (used by the WebSocket layer)
- `websocketpp` headers
- Lua 5.3 development headers and library
- Eigen3
- `spdlog`, `uuid`, and `rapidjson` (provided through `deps/s/common/3rdparty` or the system installation)
- Duco Cobot SDK under `3rdparty/ducocobot/include` and `3rdparty/ducocobot/lib`

On Ubuntu/Debian, a typical package set is:

```bash
sudo apt-get install build-essential cmake pkg-config \
  libboost-system-dev libwebsocketpp-dev liblua5.3-dev \
  zlib1g-dev libeigen3-dev
```

Ensure the Duco Cobot SDK files are present:

```text
3rdparty/ducocobot/include/DucoCobot.h
3rdparty/ducocobot/lib/libDucoCobotAPI.a
3rdparty/ducocobot/lib/libDucoCobotAPI.so
```

## Build

From the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
```

The main executable is produced at:

```text
build/application/palletstation
```

Optional build flags:

- `-DCMAKE_BUILD_TYPE=Debug` — enables debug logging/macros and debug libraries where applicable.
- `-DBUILD_LOG_DEBUG=ON` — enables additional debug logging in the application layer.

## Run

The first command-line argument is the parent directory that contains `DMPallectFileSystem`. The program appends `/DMPallectFileSystem` internally.

```bash
./build/application/palletstation /path/to/workspace
```

For example, when running from the repository root:

```bash
./build/application/palletstation .
```

The resulting runtime data directory is:

```text
<workspace>/DMPallectFileSystem/
├── config/
│   ├── station.config         Station project selection and language
│   ├── station/               Station definitions
│   ├── initConfig/            Default initialization configurations
│   ├── gripper/               Gripper definitions
│   ├── liftingColumn/         Lifting-column definitions
│   ├── robot/                 Robot kinematics and motion parameters
│   └── safetySensor/          Safety sensor definitions
├── project/
│   ├── systemSetting.json     Current/project metadata
│   ├── template/              Default project template used for fallback
│   └── <project>/             Project-specific JSON files
└── logs/
    └── user_YYYY-MM-DD        Daily runtime/user logs
```

Each project directory contains files such as:

```text
station.json
systemInfo.json
palletTypeInfo.json
rightPalletTypeInfo.json
leftWayPoint.json
rightWayPoint.json
leftPickWaitPoint.json
rightPickWaitPoint.json
projectSetting.json
```

Invalid or missing project files are loaded from `project/template` when available. Writes are performed atomically through `FileUtil::writeFileAtomic()`.

## Interfaces

### HMI task interface

The PalletStudio HMI communicates with the backend through sapp tasks. Each task accepts a `PropertyMap` and returns a `PropertyMap`. Registered tasks cover areas such as:

- Configuration: `GetPallectConfig`, `SetPallectConfig`, `GetConfig`, `SetConfig`, `GetBoxConfig`, `GetPalletSize`, `SetStationConfig`, `GetStationConfig`
- Projects: `GetProjectList`, `AddProject`, `DeleteProject`, `RenameProject`, `SwitchProject`, `ExportProject`, `ImportProject`, `CopyProject`
- Teach points and waypoints: `GetWayPoint`, `SetWayPoint`, `SaveCurrentOverPoint`, `MoveToOverPoint`, `GetPickWaitPoints`, `SaveCurrentWaitPick`, `SetPickHeight`
- Palletizing control: `StartPallectSystem`, `StopPallect`, `PausePallect`, `ContinuePallect`, `FinishReset`, `ResetStation`, `ManualClearPallect`, `ResetPallectCount`
- Maintenance and diagnostics: `ViewErrorInfos`, `ReachabilityDetect`, `ReachabilityViewData`, `GetLogSize`, `ExportLogs`, `ResetPassword`, `Shutdown`

### MES HTTP API

`WebServerMES` listens on TCP port `7410` and provides HTTP endpoints including:

```text
GET  /api/status/system
GET  /api/status/pallet
GET  /api/status/sensor
GET  /api/statistics
GET  /api/project/list
POST /api/project/info
POST /api/project/switch
POST /api/action/pallet/start
POST /api/action/pallet/stop
POST /api/action/enable
POST /api/signal/stack
```

Responses are JSON objects containing `success`, `message`, `code`, and `data` fields.

## Development notes

- The project targets **C++14** and is built with `-fPIC`.
- Keep task names, `PropertyMap` keys, and JSON field names backward-compatible with the HMI and existing project files; they form the persisted/API contract.
- Use `FileUtil` helpers for file writes and removals instead of shelling out to system commands.
- Robot motion and palletizing loops run on worker threads; GUI/task callbacks should remain responsive and avoid blocking waits.
- Runtime logs are written per day under `DMPallectFileSystem/logs/`. `StartControl` periodically invokes log cleanup; retain logs needed for diagnosing field issues before relying on automatic rotation.
- JSON/Lua serialization is handled by `ValueType` parsers and must be kept in sync when adding fields to configuration structs.

## Industrial Safety Notice

**Before connecting to real industrial hardware, perform a risk assessment and verify all independent safety safeguards.** Software defects, communication interruptions, or configuration errors may cause unexpected robot motion, downtime, property damage, or personal injury. Never rely solely on this software or sample configurations for emergency stop (E-stop) or safety interlocks.

Please read the [Industrial Application Risk Notice and Liability Limitation Statement](../DISCLAIMER.md) before use.

## License

Copyright 2026 DUCO Robots CO., LTD.

Unless otherwise noted in specific files or third-party components, PalletStation is licensed under the [Apache License, Version 2.0](../LICENSE) (SPDX: `Apache-2.0`).

- Redistribution of this software or derivative works must include a copy of the [LICENSE](../LICENSE), preserve applicable copyright/attribution notices, prominently mark modified files, and retain applicable notices from [NOTICE](../NOTICE) per Section 4(d) of the license.
- Embedded and linked third-party open-source libraries are subject to their respective licenses; see [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md) for the complete inventory.
