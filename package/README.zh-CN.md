# 构建 PalletStudio 软件升级包（`.ducoserv`）

[English](./README.md) | 简体中文

本指南说明如何组装 PalletStudio 软件升级包，并生成用于部署到机器人工作站的 `.ducoserv` 归档文件。

`.ducoserv` 文件本质上是 `PalletStudio/` 目录的 gzip 压缩 tar 归档包。它由 `update_package.sh` 脚本打包生成，并在目标工作站上由 `PalletStudio/.script/update.sh` 脚本执行升级应用。

## 前置条件

- 已准备好完整的 `package/` 发布暂存目录，其中包含 `PalletStudio/` 目录和 `update_package.sh` 脚本。
- 编译产物已就绪：包括编译生成的共享库文件（`.so` / 带版本号的 `.so.*` 文件）、`palletstation` 可执行文件，以及前端构建产物 `dist/` 目录。
- （仅当协作机器人 SDK 发生变更时）已准备好更新后的 SDK 库文件与头文件。
- 用于测试的目标工作站上所有码垛作业均已停止。

### 目录结构

以下路径均相对于 `package/` 目录（即包含 `update_package.sh` 的目录）：

```text
package/
├── update_package.sh                       打包脚本
└── PalletStudio/
    ├── palletstation                       主可执行程序
    ├── run_lib/                            编译生成的运行时动态库
    ├── DMPallectFileSystem/
    │   └── dist/                           前端构建产物目录
    ├── 3rdparty/
    │   └── ducocobot/
    │       ├── lib/                        协作机器人 SDK 库文件
    │       └── include/                    协作机器人 SDK 头文件
    ├── .config/
    ├── .script/
    └── update/                             打包前必须为空
```

## 步骤 1：拷贝编译生成的库文件

将构建生成的共享库（`.so` / `.so.*`）文件拷贝至：

```text
PalletStudio/run_lib/
```

将文件放置在该目录下与原有库文件平级的位置，例如：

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

> **注意：** `run_lib/` 中使用带版本号的 `.so.*` 文件配合不带版本号的符号链接（`libxxx.so -> libxxx.so.1.0.0`）。替换库文件时，请确保带版本号的实体文件和对应的符号链接均存在且指向新版本，否则可执行程序在启动时可能无法加载动态库。

## 步骤 2：拷贝 `palletstation` 可执行文件

将编译生成的 `palletstation` 可执行文件拷贝至：

```text
PalletStudio/
```

将其放在 `PalletStudio/` 顶层目录，与 `run_lib/`、`DMPallectFileSystem/`、`.config/`、`.script/` 和 `README.md` 平级——**不要**放进子目录中。

请确保保留其可执行权限：

```bash
chmod +x PalletStudio/palletstation
```

## 步骤 3：拷贝前端 `dist` 目录

将编译生成的前端 `dist` 目录拷贝至：

```text
PalletStudio/DMPallectFileSystem/
```

使其与 `config/`、`globalization/`、`project/`、`logs/`、`.info` 和 `.settings.json` 平级，最终目录结构如下：

```text
PalletStudio/DMPallectFileSystem/dist/
├── index.html
├── favicon.ico
├── css/
├── js/
└── img/
```

用新构建的内容替换原有 `dist/` 目录。该目录必须命名为 `dist`，且根目录下直接包含 `index.html` 与资源文件夹——切勿多嵌套一层 `dist/dist/`。升级脚本会在目标工作站上删除并重建 `DMPallectFileSystem/dist`，因此所有前端文件都必须位于此目录内。

## 步骤 4（条件步骤）：更新协作机器人 SDK

**仅当协作机器人 SDK 文件有更新时才执行本步骤。** 否则请保持 `3rdparty/ducocobot/` 目录不变。

将更新后的 SDK 库文件放入：

```text
PalletStudio/3rdparty/ducocobot/lib/
```

将更新后的 SDK 头文件放入：

```text
PalletStudio/3rdparty/ducocobot/include/
```

例如：

```text
PalletStudio/3rdparty/ducocobot/
├── lib/
│   ├── libDucoCobotAPI.a
│   └── libDucoCobotAPI.so
└── include/
    └── DucoCobot.h
```

请按原文件名覆盖替换对应文件，因为构建与运行环境默认在 `lib/` 下查找库文件、在 `include/` 下查找头文件。

## 步骤 5：生成 `.ducoserv` 升级包

在 `package/` 目录（同时包含 `PalletStudio/` 和 `update_package.sh` 的目录）下打开终端并执行：

```bash
cd /path/to/package
./update_package.sh
```

脚本内容如下：

```bash
tar -czvf PalletStudio-V2.1.6.ducoserv ./PalletStudio
```

该命令会将 `./PalletStudio` 目录压缩打包为当前目录下的 `.ducoserv` 文件，例如：

```text
package/PalletStudio-V2.1.6.ducoserv
```

> **重要提示：** 必须在 `package/` 目录下运行该脚本。如果在其他工作目录下运行，脚本将找不到 `./PalletStudio`，或者生成的归档包内部路径结构不正确。

### 设置发布版本号

打包新版本前，请修改 `update_package.sh` 中的输出包名以匹配发布版本号（例如 `PalletStudio-V2.1.7.ducoserv`），并保持版本号与以下两处配置一致：

- `PalletStudio/.config/config.json` — `version` 字段
- `PalletStudio/DMPallectFileSystem/.info` — `version` 字段值

## 打包前检查清单

- [ ] 所有更新后的 `.so` 文件均已放入 `PalletStudio/run_lib/`，且对应的 `.so` 符号链接解析正确。
- [ ] `PalletStudio/palletstation` 位于顶层目录并具有可执行权限（`.script/update.sh` 仅拷贝文件，不会自动设置 `+x`）。
- [ ] 新的前端构建产物已放入 `PalletStudio/DMPallectFileSystem/dist/`，且根目录直接包含 `index.html`。
- [ ] 若协作机器人 SDK 有变更，更新后的库文件已放入 `3rdparty/ducocobot/lib/`，头文件已放入 `3rdparty/ducocobot/include/`。
- [ ] `PalletStudio/update/` 目录为空（无残留的旧 `.ducoserv` 文件）。
- [ ] `update_package.sh` 中的归档文件名与目标发布版本号一致，并与 `.config/config.json` 及 `DMPallectFileSystem/.info` 中的版本号一致。
- [ ] 分发前已在测试工作站上解压并验证生成的 `.ducoserv` 文件。

## 验证升级包

交付前请检查归档包的内容与目录结构：

```bash
tar -tzf PalletStudio-V2.1.6.ducoserv | head -n 30
```

确认归档内所有条目均以 `PalletStudio/` 开头，且包含 `PalletStudio/palletstation`、`PalletStudio/run_lib/`、`PalletStudio/DMPallectFileSystem/dist/` 和 `PalletStudio/3rdparty/ducocobot/`。

## 安装

若第一次安装，将ducoserv文件放入U盘或者上传到虚拟U盘，进入管理中心 —— 服务管理页面，点击“添加”，选择安装包，安装成功后出现码垛工作站标签页。若更新，可在管理中心 —— 更新中选择安装包进行升级