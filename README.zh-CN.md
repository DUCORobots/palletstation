# PalletStation（码垛工作站）

[English](./README.md) | 简体中文

面向协作机器人码垛工作站的前后端一体化软件系统，提供垛型自动规划与 3D 可视化配置、机器人运动控制、示教点管理、升降柱与吸盘/夹爪控制、码垛状态机调度以及 MES 接口对接能力。

## 仓库结构

```text
.
├── palletstation/                # 后端控制与规划服务（Linux C++14 / CMake / WebSocket & HTTP MES）
├── palletstation-ui/             # 前端人机交互界面（Vue 3 / TypeScript / Element Plus / Three.js）
├── package/                      # 升级包发布目录、打包脚本（`update_package.sh`）与打包指南
├── LICENSE                       # Apache License, Version 2.0 完整许可原文
├── NOTICE                        # Apache-2.0 第 4(d) 条署名与内嵌第三方声明
├── DISCLAIMER.md                 # 工业应用风险提示与责任限制声明
├── THIRD_PARTY_NOTICES.md        # 第三方开源组件与外部依赖许可清单（英文）
└── THIRD_PARTY_NOTICES.zh-CN.md  # 第三方开源组件与外部依赖许可清单（简体中文）
```

- **后端说明**：架构、编译依赖、运行方式与 MES API 详见 [palletstation/README.zh-CN.md](./palletstation/README.zh-CN.md)。
- **前端说明**：技术栈、开发环境启动、打包构建与多语言脚本详见 [palletstation-ui/README.zh-CN.md](./palletstation-ui/README.zh-CN.md)。
- **打包说明**：组装并生成面向机器人工作站的 `.ducoserv` 软件升级包详见 [package/README.zh-CN.md](./package/README.zh-CN.md)。

## 快速开始

### 1. 后端编译与运行（Linux x86_64）

后端依赖 CMake 3.10+、C++14 编译器、Boost、WebSocket++、Lua 5.3、Eigen3、zlib、RapidJSON、spdlog、libuuid，以及需另行获取的 **Duco Cobot SDK**（放置于 `palletstation/3rdparty/ducocobot/`）。详细步骤见 [palletstation/README.zh-CN.md](./palletstation/README.zh-CN.md)。

```bash
cd palletstation
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
./build/application/palletstation .
```

### 2. 前端开发与构建

```bash
cd palletstation-ui
npm install
npm run serve   # 本地开发调试
npm run build   # 生产环境构建
```

### 3. 打包与升级包构建（`.ducoserv`）

如需将编译好的前后端产物组装为可部署到机器人工作站的 `.ducoserv` 软件升级包：

1. 将后端编译生成的共享库（`.so` / `.so.*` 及其符号链接）拷贝至 `package/PalletStudio/run_lib/`。
2. 将后端可执行文件 `palletstation` 拷贝至 `package/PalletStudio/` 顶层目录（注意保留 `+x` 执行权限）。
3. 将前端构建产物 `dist/` 目录拷贝至 `package/PalletStudio/DMPallectFileSystem/dist/`。
4. 统一 `package/update_package.sh`、`package/PalletStudio/.config/config.json` 与 `package/PalletStudio/DMPallectFileSystem/.info` 中的版本号，然后在 `package/` 目录下执行打包脚本：

```bash
cd package
./update_package.sh
```

完整的目录结构、协作机器人 SDK 更新步骤、打包前检查清单及归档验证方法详见 [package/README.zh-CN.md](./package/README.zh-CN.md)。

---

## 工业应用安全提示

**连接真实设备前，请先评估风险并验证安全防护措施。** 软件故障、通信中断或参数错误可能导致设备意外动作、停机、财产损失或人员伤害。涉及人员安全时，请勿仅依赖本软件、前端界面或示例代码实现急停和安全联锁。

请在使用前完整阅读 [工业应用风险提示与责任限制声明](./DISCLAIMER.md)，了解软件的担保范围、责任限制及例外。

## 开源许可

Copyright 2026 中科新松有限公司

除另有标注的文件及第三方组件外，PalletStation 采用 [Apache License, Version 2.0](./LICENSE)（SPDX 标识符 `Apache-2.0`）。

在遵守许可证的前提下，您可以将本项目用于商业项目，修改代码，集成到闭源软件中，并随软件或设备一起销售和分发。本许可证不要求您公开自己的应用程序或修改后的源码。

再分发本项目或其衍生作品时，请随附完整许可证副本（[LICENSE](./LICENSE)），并在修改过的文件中显著标明已修改。分发衍生作品源码时，请保留适用的版权、专利、商标及署名声明。请按许可证第 4(d) 条保留 [NOTICE](./NOTICE) 中适用的署名信息。

第三方开源组件及外部专有依赖（例如机器人控制 SDK）遵循各自的许可条款，详见 [THIRD_PARTY_NOTICES.zh-CN.md](./THIRD_PARTY_NOTICES.zh-CN.md)。本说明仅供阅读，具体授权范围和条件以相应许可证原文为准。
