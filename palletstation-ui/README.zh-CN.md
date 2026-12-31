# PalletStation UI (`pallet-studio`)

[English](./README.md) | 简体中文

码垛工作站前端人机交互界面（HMI），基于 **Vue 3 + TypeScript + Element Plus + Pinia + Vue I18n + Three.js** 构建，通过 WebSocket 与后端服务 `palletstation` 通信，提供码垛项目配置、3D 垛型预览、示教点设置、运行监控与日志导出等功能。

## 技术栈

- **核心框架**：Vue 3、Vue Router 4、Pinia、TypeScript
- **UI 与可视化**：Element Plus、`@element-plus/icons-vue`、Three.js（3D 垛型渲染）、QRCode
- **国际化与工具**：Vue I18n（多语言支持）、mathjs、Moment.js、Lodash、EventEmitter3、uuid
- **构建与测试**：Vue CLI 4、Sass、ESLint、Mocha / Chai

## 环境要求与项目启动

```bash
# 安装依赖
npm install

# 本地开发（热重载）
npm run serve

# 生产环境构建
npm run build

# 运行单元测试
npm run test:unit

# 代码检查与修复
npm run lint
```

构建配置详见 [vue.config.js](./vue.config.js) 及 [Vue CLI Configuration Reference](https://cli.vuejs.org/config/)。

### 国际化翻译脚本（可选）

`scripts/trans/` 提供了基于 DeepL / OpenAI API 的多语言辅助翻译脚本。使用前请先通过环境变量配置 API 密钥（请勿将真实密钥硬编码提交到仓库）：

```bash
# DeepL 翻译
export DEEPL_API_KEY="your-deepl-api-key"

# OpenAI 兼容接口翻译
export OPENAI_API_KEY="your-openai-api-key"
export OPENAI_BASE_URL="https://api.openai.com/v1" # 可选，自定义兼容代理地址

npm run trans
```

更多说明见 [scripts/trans/README.md](./scripts/trans/README.md)。


## 工业应用安全提示

**连接真实设备前，请先评估风险并验证安全防护措施。** 软件故障、通信中断或参数错误可能导致设备意外动作、停机、财产损失或人员伤害。涉及人员安全时，请勿仅依赖本前端界面、软件按钮或后端程序实现急停和安全联锁。

请在使用前完整阅读 [工业应用风险提示与责任限制声明](../DISCLAIMER.md)，了解软件的担保范围、责任限制及例外。

## 开源许可

Copyright 2026 中科新松有限公司

除另有标注的文件及第三方组件外，本前端项目采用 [Apache License, Version 2.0](../LICENSE)（SPDX 标识符 `Apache-2.0`）。

- 在遵守许可证的前提下，您可以将本项目用于商业项目、修改代码、集成到闭源产品中并随设备销售和分发，无需公开您自身的应用程序或修改后的源码。
- 再分发本项目或其衍生作品时，请随附完整许可证副本（[../LICENSE](../LICENSE)），显著标明已修改文件，并按第 4(d) 条保留 [../NOTICE](../NOTICE) 中适用的署名信息。
- 第三方开源组件遵循各自的许可条款，详见 [../THIRD_PARTY_NOTICES.zh-CN.md](../THIRD_PARTY_NOTICES.zh-CN.md)。
