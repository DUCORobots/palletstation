# PalletStation Third-Party Notices

English | [简体中文](./THIRD_PARTY_NOTICES.zh-CN.md)

This document lists the **embedded (vendored) third-party open-source components**, **external build/runtime open-source dependencies**, and **external proprietary dependencies** used by the PalletStation project (including the backend `palletstation/` and the frontend `palletstation-ui/`).

> [!NOTE]
> Each third-party component listed below is governed by its own open-source or commercial license and is not modified or superseded by this repository's root `Apache-2.0` license. When redistributing this project in source or binary form, you must also comply with the license terms of all applicable third-party components.

---

## 1. Embedded (Vendored) Third-Party Open-Source Components

The following third-party source files are included directly in this repository's source tree:

### 1.1 Pluma - Plug-in Management Framework

- **Upstream Project & Version**: Pluma C++ Plugin Management Framework (SourceForge / GitHub, 1.1 series)
- **Bundled Files**: `palletstation/application/pluma/` (`Config.hpp`, `Connector.hpp`, `Dir.cpp`, `Dir.hpp`, `DLibrary.cpp`, `DLibrary.hpp`, `Host.cpp`, `Host.hpp`, `PluginManager.cpp`, `PluginManager.hpp`, `Pluma.hpp`, `Pluma.inl`, `Provider.cpp`, `Provider.hpp`)
- **Copyright Notice**: `Copyright (C) 2010-2012 Gil Costa (gsaurus@gmail.com)`
- **License**: zlib/libpng License (SPDX: `Zlib`; full text in source headers and Appendix A below)
- **Attribution & Notices**: Original copyright and license headers are preserved in all source files
- **Modifications**: Modified — added `virtual std::string getSubName()=0;` to the `PLUMA_PROVIDER_HEADER` macro in `palletstation/application/pluma/Pluma.hpp`, and added `CMakeLists.txt` for build integration (marked in the `Pluma.hpp` header per Zlib License Section 2)
- **Corresponding Source / Materials**: Included directly in this repository

### 1.2 uce-dirent.h

- **Upstream Project & Version**: `uce-dirent.h` (cross-platform `dirent` compatibility header bundled with Pluma, Revision 1.7)
- **Bundled File**: `palletstation/application/pluma/uce-dirent.h`
- **Copyright Notice**: `Copyright (C) 1998-2002 Toni Ronkko`
- **License**: MIT License (SPDX: `MIT`; full text in file header and Appendix B below)
- **Attribution & Notices**: Original copyright and permission notice must be preserved in all copies
- **Modifications**: Unmodified (retained as distributed with Pluma)
- **Corresponding Source / Materials**: Included directly in this repository

### 1.3 fsm (Simple FSM/HFSM class) 1.0.0

- **Upstream Project & Version**: [r-lyeh/fsm](https://github.com/r-lyeh/fsm) (`FSM_VERSION "1.0.0"`)
- **Bundled File**: `palletstation/application/pallect_config_plugin/fsm.hpp`
- **Copyright Notice**: `Copyright (C) 2011-2015 r-lyeh`
- **License**: zlib/libpng License (SPDX: `Zlib`; full text in Appendix C below)
- **Attribution & Notices**: Original authorship and license comment preserved in file header
- **Modifications**: Unmodified (if modified in the future, mark clearly per Zlib License Section 2)
- **Corresponding Source / Materials**: Included directly in this repository

---

## 2. Backend (`palletstation`) External Open-Source Dependencies

The following open-source libraries are not vendored in this repository and must be installed/linked separately in the Linux build and runtime environment:

| Component | Purpose / Location | License (SPDX) | Upstream Project | Compliance Notes |
| --- | --- | --- | --- | --- |
| **Eigen3** | Matrix and 3D pose/geometry calculations (`Algorithm.*`, `System.cpp`, `scommon/Math/*`) | **MPL-2.0** | https://eigen.tuxfamily.org/ | **File-level weak copyleft**: Compatible with Apache-2.0 when using unmodified system headers. Only MPL-2.0 dense/geometry headers (`Eigen/Dense`, `Eigen/Geometry`) are included and `EIGEN_MPL2_ONLY` is enforced in CMake to exclude LGPL-only modules. Any modifications to Eigen's own MPL-2.0 files must be disclosed under MPL-2.0. |
| **Boost** (`Boost.System`, `Boost.Asio`, `Boost.Variant`, `Boost.MPL`) | Async WebSocket I/O, variant types, metaprogramming (`sapp/websocket`, `sapp/task`, `sapp/system`) | **BSL-1.0** | https://www.boost.org/ | Permissive; binary distributions do not require reproducing the license text, while source distributions must retain notices. |
| **WebSocket++** | HMI WebSocket server and MES HTTP/WebSocket server (`sapp/websocket/WebServer.*`, `WebServerMES.*`, `UIPush.h`) | **BSD-3-Clause** | https://github.com/zaphoyd/websocketpp | Preserve copyright and BSD-3-Clause notice (upstream also bundles small MIT/BSD/Public Domain helpers). |
| **Lua 5.3** | Configuration scripting and value parsing (`sapp/system/ValueType.cpp`, `pallect_config_plugin/ValueType.cpp`) | **MIT** | https://www.lua.org/ | Permissive; retain copyright and MIT license notice. |
| **RapidJSON** | JSON serialization/deserialization (`sapp/*`, `pallect_config_plugin/*`, `scommon/*`) | **MIT** | https://rapidjson.org/ | Permissive; retain copyright and MIT license notice (configure `FindSRapidjson.cmake` path per environment). |
| **spdlog** (with bundled `fmt`) | Async and daily-rotating logging (`sapp/log`, `scommon/Core/Log.*`) | **MIT** | https://github.com/gabime/spdlog | Permissive; retain copyright and MIT license notice. |
| **libuuid** (`util-linux`) | UUID generation (`sapp/template_trans`, `scommon/Core/UUID.*`) | **BSD-3-Clause** | https://github.com/util-linux/util-linux | The `libuuid` sub-library is BSD-3-Clause (distinct from other GPL components in `util-linux`). |
| **zlib** | WebSocket `permessage_deflate` compression (`sapp/CMakeLists.txt` links `-lz`) | **Zlib** | https://zlib.net/ | Permissive; compatible with Apache-2.0. |
| **GoogleTest** (optional test dependency) | `scommon` unit tests (`deps/s/common/cmake/SGtestProcess.cmake`, used only when `BUILD_COMMON_TEST=ON`) | **BSD-3-Clause** | https://github.com/google/googletest | Test-only dependency; not shipped in runtime binaries. |
| **OpenCV** (optional debug dependency, disabled by default) | Palletizing algorithm visual debugging (`OPENCV_USED` defaults to `0`, commented out in CMake) | **Apache-2.0** (≥4.5) / **BSD-3-Clause** (<4.5) | https://opencv.org/ | Disabled and unlinked by default; comply with the corresponding version's license if enabled. |

---

## 3. Frontend (`palletstation-ui`) Open-Source Dependencies

The frontend is built with Vue 3, TypeScript, and Webpack (Vue CLI). Direct dependencies declared in `palletstation-ui/package.json` are listed below:

### 3.1 Direct Runtime Dependencies (`dependencies`)

| Package | Declared Version (Lockfile) | License (SPDX) | Upstream Project |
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

### 3.2 Translation Helper Script Dependencies (`scripts/trans/` local tooling only)

| Package | Declared Version | License (SPDX) | Upstream Project |
| --- | --- | --- | --- |
| `axios` | `^1.7.9` | **MIT** | https://github.com/axios/axios |
| `csv-parse` | `^5.3.6` | **MIT** | https://github.com/adaltas/node-csv |
| `openai` | `^4.59.0` | **Apache-2.0** | https://github.com/openai/openai-node |

### 3.3 Development & Build Dependencies (`devDependencies`)

Primary build, type-checking, linting, styling, and test tools include `@vue/cli-service`, `@vue/cli-plugin-*`, `@vue/compiler-sfc`, `@vue/eslint-config-typescript`, `@vue/test-utils`, `vue-loader-v16`, `vue-cli-plugin-element-plus`, `@typescript-eslint/*`, `eslint`, `eslint-plugin-vue`, `sass`, `sass-loader`, `svg-sprite-loader`, `chai`, `@types/*` (predominantly **MIT**), and `typescript` (**Apache-2.0**).

---

## 4. Appendix: Full License Texts for Embedded Third-Party Components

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
