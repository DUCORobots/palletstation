# PalletStation 第三方组件声明（Third-Party Notices）

[English](./THIRD_PARTY_NOTICES.md) | 简体中文

本文档汇总了码垛工作站开源项目（包含后端 `palletstation/` 与前端 `palletstation-ui/`）中**随仓库源码直接分发（内嵌）的第三方组件**、**构建/运行时链接的外部开源库**以及**需另行获取的专有依赖组件**。

> [!NOTE]
> 本文档中的第三方组件各自遵循其原始开源许可证或商业许可协议，不受本项目根目录下 `Apache-2.0` 许可证的覆盖或变更。再分发本项目的源码或二进制产物时，请确保同时遵守以下各组件的许可条款。

---

## 一、仓库源码内嵌（Vendored）的第三方开源组件

以下第三方源码文件已直接包含在本仓库源码树中，随源码一并分发：

### 1. Pluma - Plug-in Management Framework

- **上游项目及版本来源**：Pluma C++ Plugin Management Framework（SourceForge / GitHub，基于 1.1 系列）
- **随包文件**：`palletstation/application/pluma/`（`Config.hpp`、`Connector.hpp`、`Dir.cpp`、`Dir.hpp`、`DLibrary.cpp`、`DLibrary.hpp`、`Host.cpp`、`Host.hpp`、`PluginManager.cpp`、`PluginManager.hpp`、`Pluma.hpp`、`Pluma.inl`、`Provider.cpp`、`Provider.hpp`）
- **著作权声明**：`Copyright (C) 2010-2012 Gil Costa (gsaurus@gmail.com)`
- **许可证**：zlib/libpng License（SPDX: `Zlib`，原文见各源文件头部及本文档附录）
- **署名及其他声明**：保留源文件头部原始著作权与许可声明
- **修改情况**：已修改 —— 在 `palletstation/application/pluma/Pluma.hpp` 的 `PLUMA_PROVIDER_HEADER` 宏中新增了虚函数声明 `virtual std::string getSubName()=0;`，并新增了 `CMakeLists.txt` 用于项目集成构建（已按 Zlib 协议第 2 条在 `Pluma.hpp` 头部标明修改说明）
- **对应源码或其他必要材料**：源码已随本仓库一并提供

### 2. uce-dirent.h

- **上游项目及版本来源**：`uce-dirent.h`（原由 Pluma 附带的跨平台 `dirent` 兼容头文件，Revision 1.7）
- **随包文件**：`palletstation/application/pluma/uce-dirent.h`
- **著作权声明**：`Copyright (C) 1998-2002 Toni Ronkko`
- **许可证**：MIT License（SPDX: `MIT`，原文见文件头部及本文档附录）
- **署名及其他声明**：分发时须在副本中保留原始著作权声明与许可声明
- **修改情况**：未修改（保持 Pluma 上游随附版本）
- **对应源码或其他必要材料**：源码已随本仓库一并提供

### 3. fsm (Simple FSM/HFSM class) 1.0.0

- **上游项目及版本来源**：[r-lyeh/fsm](https://github.com/r-lyeh/fsm)（`FSM_VERSION "1.0.0"`）
- **随包文件**：`palletstation/application/pallect_config_plugin/fsm.hpp`
- **著作权声明**：`Copyright (C) 2011-2015 r-lyeh`
- **许可证**：zlib/libpng License（SPDX: `Zlib`，原文见本文档附录）
- **署名及其他声明**：保留文件头部原始署名与许可标注
- **修改情况**：未作功能性修改（如需修改，请按 Zlib 协议第 2 条显著标明）
- **对应源码或其他必要材料**：源码已随本仓库一并提供

---

## 二、后端（`palletstation`）外部开源依赖库

以下开源库未直接内嵌源码在本仓库中，需由开发者或打包者在 Linux 构建/运行环境中通过系统包管理器或外部目录自行安装和链接：

| 组件名称 | 用途 / 引用位置 | 许可证（SPDX） | 上游项目 | 备注与合规提示 |
| --- | --- | --- | --- | --- |
| **Eigen3** | 矩阵与三维位姿/几何变换计算（`Algorithm.*`、`System.cpp`、`scommon/Math/*`） | **MPL-2.0** | https://eigen.tuxfamily.org/ | **弱传染性（文件级）**：仅按原样引入系统头文件与 Apache-2.0 兼容；本项目仅包含纯 MPL-2.0 的 `Eigen/Dense` 与 `Eigen/Geometry` 头文件，并在 CMake 中强制启用了 `EIGEN_MPL2_ONLY` 以排除 LGPL-only 模块。若修改了 Eigen 自身源文件须以 MPL-2.0 公开修改 |
| **Boost** (`Boost.System` / `Boost.Asio` / `Boost.Variant` / `Boost.MPL`) | WebSocket 异步网络通信、变体类型与元编程（`sapp/websocket`、`sapp/task`、`sapp/system`） | **BSL-1.0** | https://www.boost.org/ | 宽松协议；二进制分发无需附带许可证文本，源码再分发须保留声明 |
| **WebSocket++** | HMI WebSocket 服务与 MES HTTP/WebSocket 服务（`sapp/websocket/WebServer.*`、`WebServerMES.*`、`UIPush.h`） | **BSD-3-Clause** | https://github.com/zaphoyd/websocketpp | 须保留版权与 BSD-3-Clause 声明；上游附带少量 MIT/BSD/Public Domain 工具代码 |
| **Lua 5.3** | 配置脚本与数据类型解析（`sapp/system/ValueType.cpp`、`pallect_config_plugin/ValueType.cpp`） | **MIT** | https://www.lua.org/ | 宽松协议，须保留版权与 MIT 许可声明 |
| **RapidJSON** | JSON 配置与通信报文序列化/反序列化（`sapp/*`、`pallect_config_plugin/*`、`scommon/*`） | **MIT** | https://rapidjson.org/ | 宽松协议，须保留版权与 MIT 许可声明（`FindSRapidjson.cmake` 路径需按环境配置） |
| **spdlog**（含内嵌 `fmt`） | 异步/按日轮转日志系统（`sapp/log`、`scommon/Core/Log.*`） | **MIT** | https://github.com/gabime/spdlog | 宽松协议，须保留版权与 MIT 许可声明 |
| **libuuid** (`util-linux`) | UUID 生成（`sapp/template_trans`、`scommon/Core/UUID.*`） | **BSD-3-Clause** | https://github.com/util-linux/util-linux | `libuuid` 子模块采用 BSD-3-Clause（注意勿与 `util-linux` 中其他 GPL 组件混淆） |
| **zlib** | WebSocket `permessage_deflate` 压缩扩展（`sapp/CMakeLists.txt` 链接 `-lz`） | **Zlib** | https://zlib.net/ | 宽松协议，与 Apache-2.0 兼容 |
| **GoogleTest**（可选测试依赖） | `scommon` 单元测试（`deps/s/common/cmake/SGtestProcess.cmake`，仅在 `BUILD_COMMON_TEST=ON` 时使用） | **BSD-3-Clause** | https://github.com/google/googletest | 仅测试构建时拉取，不进入发布运行产物 |
| **OpenCV**（可选调试依赖，默认关闭） | 码垛算法调试可视化（`OPENCV_USED` 默认为 `0`，CMake 中已注释） | **Apache-2.0**（≥4.5） / **BSD-3-Clause**（<4.5） | https://opencv.org/ | 默认构建不启用、不链接；若开发者自行开启请遵守对应版本协议 |

---

## 三、前端（`palletstation-ui`）开源依赖库

前端项目基于 Vue 3 + TypeScript + Webpack（Vue CLI）构建，以下列出 `palletstation-ui/package.json` 中的直接开源依赖（运行时依赖、开发/构建工具及辅助脚本依赖）：

### 3.1 运行时直接依赖（`dependencies`）

| 包名 | 声明版本（锁文件版本） | 许可证（SPDX） | 上游项目 |
| --- | --- | --- | --- |
| `vue` | `^3.2.23` (`3.3.4`) | **MIT** | https://github.com/vuejs/core |
| `vue-router` | `^4.0.0-0` (`4.2.4`) | **MIT** | https://github.com/vuejs/router |
| `pinia` | `^2.1.4` (`2.1.4`) | **MIT** | https://github.com/vuejs/pinia |
| `vue-i18n` | `^9.2.2` (`9.2.2`) | **MIT** | https://github.com/intlify/vue-i18n |
| `element-plus` | `^2.3.8` (`2.3.8`) | **MIT** | https://github.com/element-plus/element-plus |
| `@element-plus/icons-vue` | `^2.1.0` (`2.1.0`) | **MIT** | https://github.com/element-plus/element-plus-icons |
| `@popperjs/core` | `^2.5.3` (`2.11.8`) | **MIT** | https://github.com/popperjs/popper-core |
| `three` | `^0.154.0` (`0.154.0`) | **MIT** | https://github.com/mrdoob/three.js |
| `mathjs` | `^11.8.2` (`11.8.2`) | **Apache-2.0** | https://github.com/josdejong/mathjs |
| `moment` | `^2.29.4` (`2.29.4`) | **MIT** | https://github.com/moment/moment |
| `qrcode` | `^1.5.4` (`1.5.4`) | **MIT** | https://github.com/soldair/node-qrcode |
| `uuid` | `^9.0.0` (`9.0.0`) | **MIT** | https://github.com/uuidjs/uuid |
| `core-js` | `^3.6.5` (`3.31.1`) | **MIT** | https://github.com/zloirock/core-js |
| `eventemitter3` | `^5.0.1` (`5.0.1`) | **MIT** | https://github.com/primus/eventemitter3 |
| `lodash` | `^4.17.21` (`4.17.21`) | **MIT** | https://github.com/lodash/lodash |

### 3.2 翻译辅助脚本依赖（仅用于 `scripts/trans/` 本地工具）

| 包名 | 声明版本 | 许可证（SPDX） | 上游项目 |
| --- | --- | --- | --- |
| `axios` | `^1.7.9` | **MIT** | https://github.com/axios/axios |
| `csv-parse` | `^5.3.6` | **MIT** | https://github.com/adaltas/node-csv |
| `openai` | `^4.59.0` | **Apache-2.0** | https://github.com/openai/openai-node |

### 3.3 开发与构建依赖（`devDependencies`）

主要构建、类型检查、样式编译、代码检查及测试工具包括：`@vue/cli-service`、`@vue/cli-plugin-*`、`@vue/compiler-sfc`、`@vue/eslint-config-typescript`、`@vue/test-utils`、`vue-loader-v16`、`vue-cli-plugin-element-plus`、`@typescript-eslint/*`、`eslint`、`eslint-plugin-vue`、`sass`、`sass-loader`、`svg-sprite-loader`、`chai`、`@types/*`（以上主要采用 **MIT** 许可）以及 `typescript`（**Apache-2.0** 许可）。


## 四、附录：仓库内嵌第三方组件许可证原文

### A. Pluma — zlib/libpng License

```text
Pluma - Plug-in Management Framework
Copyright (C) 2010-2012 Gil Costa (gsaurus@gmail.com)

This software is provided 'as-is', without any express or implied warranty.
In no event will the authors be held liable for any damages arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it freely,
subject to the following restrictions:

1. The origin of this software must not be misrepresented;
   you must not claim that you wrote the original software.
   If you use this software in a product, an acknowledgment
   in the product documentation would be appreciated but is not required.

2. Altered source versions must be plainly marked as such,
   and must not be misrepresented as being the original software.

3. This notice may not be removed or altered from any source distribution.
```

### B. uce-dirent.h — MIT License

```text
Copyright (C) 1998-2002  Toni Ronkko

Permission is hereby granted, free of charge, to any person obtaining
a copy of this software and associated documentation files (the
``Software''), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to
the following conditions:

The above copyright notice and this permission notice shall be included
in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED ``AS IS'', WITHOUT WARRANTY OF ANY KIND, EXPRESS
OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL TONI RONKKO BE LIABLE FOR ANY CLAIM, DAMAGES OR
OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
OTHER DEALINGS IN THE SOFTWARE.
```

### C. fsm (r-lyeh/fsm) — zlib/libpng License

```text
Simple FSM/HFSM class
Copyright (C) 2011-2015 r-lyeh

This software is provided 'as-is', without any express or implied warranty.
In no event will the authors be held liable for any damages arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it freely,
subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not
   be misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
```
