# PalletStation（后端控制服务）

[English](./README.md) | 简体中文

面向多可（Duco）协作机器人工作站的码垛控制与配置后端软件。

PalletStation 是一个基于 Linux C++14 开发的应用程序，构建在 `sapp` 插件/任务运行时框架和 `scommon` 通用工具库之上，提供垛型配置、自动垛型布局生成、机器人运动控制、示教点管理、码垛状态机调度，以及面向 HMI（前端）和 MES 的 HTTP/WebSocket 接口。

## 核心功能

- **项目管理** — 支持码垛项目的创建、删除、重命名、导入、导出、复制与切换。每个项目以人类可读的 JSON 格式保存配置，当文件缺失或无效时自动回退至模板项目。
- **托盘与纸箱配置** — 配置左右托盘尺寸、纸箱尺寸、层序、A/B 层垛型列表、托盘边距、箱间间隙、层高容差及夹爪/吸盘参数。
- **垛型布局生成** — 自动生成与排序 A/B 层垛型，支持单/双产线工作站的左右配置拆分，并计算接近点、放置点与抬升点位姿。
- **码垛状态机** — 通过独立工作线程和状态机执行码垛流程，支持启动、暂停、停止、继续、故障处理、复位与异常恢复，同时处理升降柱控制及吸盘/夹爪 I/O。
- **机器人集成** — 封装 Duco Cobot SDK，实现运动控制、I/O 读写、负载配置、速度调节、示教器模式切换、安全状态检查与可达性检测。
- **示教点管理** — 记录并移动至起始点、抓取点、抓取等待点以及左右垛的过渡路径点，支持启用标志与升降柱联动标志。
- **通信接口** —
  - 供 PalletStation UI（HMI）调用的 WebSocket 任务接口。
  - 监听在 `7410` 端口的本地 HTTP/MES API，提供状态查询、统计数据、项目操作、启停/使能控制与码垛信号接口。
- **数据持久化** — 在运行时数据目录下采用原子 JSON 文件写入和按日轮转日志。

## 架构目录

```text
application/
├── main.cpp                 进程入口
├── StartControl.*           引导 sapp 运行时、数据根目录、插件与 MES 服务
├── common/                  共享配置类型
├── pluma/                   插件动态加载支持（基于 Pluma）
├── sapp/                    插件运行时、任务调度器、WebSocket/UI 推送、
│                            文件操作插件、系统服务与日志
└── pallect_config_plugin/   码垛领域逻辑与机器人工作站集成
    ├── PallectConfigPlugin.*  插件生命周期、配置管理与码垛控制
    ├── PallectConfigTask.*    HMI 任务处理器（获取/设置配置、启停、示教）
    ├── StackingState.*        码垛状态机与工作线程上下文
    ├── StackGeneration.*      单层与整垛垛型生成
    ├── Algorithm.*            垛型排序与几何计算工具
    ├── PosePlanner.*          放置/接近/抬升位姿规划
    ├── RobotManager.*         Duco Cobot SDK 封装与机器人状态轮询
    ├── Project.*              项目发现与配置管理
    ├── InitConfig.*           工作站、I/O 与硬件初始化配置
    ├── ValueType.*            配置类型的 JSON/Lua 序列化
    ├── WebServerMES.*         HTTP API 与 WebSocket 服务（端口 7410）
    ├── FileUtil.*             原子文件写入与安全路径操作
    └── common.*               领域基础类型与枚举

deps/s/common/               scommon 通用库与第三方查找模块
3rdparty/ducocobot/          Duco Cobot SDK（头文件与库文件，需另行放置）
DMPallectFileSystem/         默认运行时数据目录（配置与项目模板）
```

### 启动流程

1. `main()` 创建 `sapp::StartControl`，初始化系统并将命令行传入的根目录路径传递给运行时。
2. `StartControl::run()` 在传入的根目录后拼接 `/DMPallectFileSystem` 作为运行时数据根目录。
3. 向 sapp 运行时注册文件操作插件和 `PallectConfigPlugin`。
4. `PallectConfigPlugin` 加载工作站配置与当前选中的项目，并注册全部 HMI 任务。
5. `sapp::System::run()` 启动任务与事件循环。
6. `WebServerMES` 在 `7410` 端口开始监听。
7. 码垛作业由 `PallectConfigPlugin::runingThread()` 通过 `PalletInsManagement` 及其 `StackingState` 子类按需执行。

### 系统状态

主系统状态机定义如下：

| 状态 | 数值 | 含义 |
| --- | --- | --- |
| `INIT` | 0 | 初始化中 |
| `REDY` | 1 | 就绪 / 空闲 |
| `ERROR` | 2 | 故障状态 |
| `Reset` | 3 | 复位中 |
| `Runing` | 4 | 运行中 |
| `Pause` | 5 | 暂停 |

左右垛位还各自独立维护信号状态（`Full`、`Clear`、`Running`、`Ready`）。

## 环境要求

- Linux x86_64
- Ubuntu 18.04系统
- CMake 3.10 及以上
- C++14 编译器（例如 GCC 或 Clang）
- `pthread` 与 `zlib`
- Boost.System / Boost.Asio 头文件（用于 WebSocket 通信层）
- `websocketpp` 头文件
- Lua 5.3 开发头文件及库
- Eigen3
- `spdlog`、`libuuid` 与 `rapidjson`（通过 `deps/s/common/3rdparty` 或系统安装提供）
- Duco Cobot SDK，放置于 `3rdparty/ducocobot/include` 和 `3rdparty/ducocobot/lib`

在 Ubuntu/Debian 系统上，典型的系统依赖安装命令为：

```bash
sudo apt-get install build-essential cmake pkg-config \
  libboost-system-dev libwebsocketpp-dev liblua5.3-dev \
  zlib1g-dev libeigen3-dev
```

确保已自行获取并放置 Duco Cobot SDK 文件：

```text
3rdparty/ducocobot/include/DucoCobot.h
3rdparty/ducocobot/lib/libDucoCobotAPI.a
3rdparty/ducocobot/lib/libDucoCobotAPI.so
```

## 编译构建

在 `palletstation/` 目录下执行：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
```

编译生成的主可执行文件路径为：

```text
build/application/palletstation
```

可选构建参数：

- `-DCMAKE_BUILD_TYPE=Debug` — 启用调试宏与调试日志。
- `-DBUILD_LOG_DEBUG=ON` — 在应用层启用额外的调试日志输出。

## 运行方式

第一个命令行参数为包含 `DMPallectFileSystem` 的父目录路径，程序内部会自动拼接 `/DMPallectFileSystem`：

```bash
./build/application/palletstation /path/to/workspace
```

例如在 `palletstation/` 目录下直接运行：

```bash
./build/application/palletstation .
```

运行时数据目录结构如下：

```text
<workspace>/DMPallectFileSystem/
├── config/
│   ├── station.config         当前项目选择与语言设置
│   ├── station/               工作站定义
│   ├── initConfig/            默认初始化配置
│   ├── gripper/               夹爪定义
│   ├── liftingColumn/         升降柱定义
│   ├── robot/                 机器人运动学与运动参数
│   └── safetySensor/          安全传感器定义
├── project/
│   ├── systemSetting.json     当前/全局项目元数据
│   ├── template/              默认项目模板（缺失或异常时回退使用）
│   └── <project>/             具体项目 JSON 配置文件
└── logs/
    └── user_YYYY-MM-DD        按日轮转的用户/运行日志
```

每个项目目录包含以下典型文件：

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

当项目文件缺失或损坏时会自动从 `project/template` 回退加载；所有写入通过 `FileUtil::writeFileAtomic()` 以原子方式执行。

## 接口说明

### HMI 任务接口

前端 HMI 通过 sapp 任务与后端通信，每个任务接收并返回 `PropertyMap`。已注册任务涵盖以下类别：

- **配置管理**：`GetPallectConfig`、`SetPallectConfig`、`GetConfig`、`SetConfig`、`GetBoxConfig`、`GetPalletSize`、`SetStationConfig`、`GetStationConfig`
- **项目管理**：`GetProjectList`、`AddProject`、`DeleteProject`、`RenameProject`、`SwitchProject`、`ExportProject`、`ImportProject`、`CopyProject`
- **示教点与路径点**：`GetWayPoint`、`SetWayPoint`、`SaveCurrentOverPoint`、`MoveToOverPoint`、`GetPickWaitPoints`、`SaveCurrentWaitPick`、`SetPickHeight`
- **码垛控制**：`StartPallectSystem`、`StopPallect`、`PausePallect`、`ContinuePallect`、`FinishReset`、`ResetStation`、`ManualClearPallect`、`ResetPallectCount`
- **维护与诊断**：`ViewErrorInfos`、`ReachabilityDetect`、`ReachabilityViewData`、`GetLogSize`、`ExportLogs`、`ResetPassword`、`Shutdown`

### MES HTTP API

`WebServerMES` 监听 TCP 端口 `7410`，提供以下 HTTP 接口：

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

响应均为包含 `success`、`message`、`code` 和 `data` 字段的 JSON 对象。

## 开发注意事项

- 本项目目标标准为 **C++14**，默认开启 `-fPIC`。
- 请保持任务名、`PropertyMap` 键名与 JSON 字段名的向后兼容性，它们构成了前后端及持久化数据的接口契约。
- 文件写入与删除请使用 `FileUtil` 工具函数，避免通过 shell 命令执行文件操作。
- 机器人运动与码垛循环运行在工作线程中，GUI/任务回调应保持快速响应，避免长时间阻塞。
- 运行日志按日保存在 `DMPallectFileSystem/logs/`，`StartControl` 会定期触发日志清理；现场排查问题前请及时备份关键日志。
- JSON/Lua 序列化由 `ValueType` 负责，新增配置结构体字段时需同步更新解析器。

## 工业应用安全提示

**连接真实设备前，请先评估风险并验证独立安全防护措施。** 软件故障、通信中断或参数错误可能导致机器人意外动作、停机、财产损失或人员伤害。涉及人员安全时，请勿仅依赖本软件或默认配置实现急停和安全联锁。

请在使用前完整阅读 [工业应用风险提示与责任限制声明](../DISCLAIMER.md)。

## 开源许可

Copyright 2026 中科新松有限公司

除另有标注的文件及第三方组件外，PalletStation 采用 [Apache License, Version 2.0](../LICENSE)（SPDX 标识符 `Apache-2.0`）。

- 再分发本软件或其衍生作品时，须随附 [LICENSE](../LICENSE) 全文副本，保留适用的版权与署名声明，在修改过的文件中显著标明已修改，并按第 4(d) 条保留 [NOTICE](../NOTICE) 中适用的署名信息。
- 内嵌与外部链接的第三方开源库遵循各自的许可条款，完整清单见 [THIRD_PARTY_NOTICES.zh-CN.md](../THIRD_PARTY_NOTICES.zh-CN.md)。
