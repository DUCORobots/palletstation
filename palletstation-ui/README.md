# PalletStation UI (`pallet-studio`)

English | [简体中文](./README.zh-CN.md)

Frontend Human-Machine Interface (HMI) for the PalletStation collaborative robot palletizing workstation. Built with **Vue 3 + TypeScript + Element Plus + Pinia + Vue I18n + Three.js**, it communicates with the `palletstation` C++ backend over WebSocket to provide project configuration, 3D pallet-pattern visualization, teach-point management, live operation monitoring, and log export.

## Tech Stack

- **Core**: Vue 3, Vue Router 4, Pinia, TypeScript
- **UI & Visualization**: Element Plus, `@element-plus/icons-vue`, Three.js (3D stack preview), QRCode
- **i18n & Utilities**: Vue I18n, mathjs, Moment.js, Lodash, EventEmitter3, uuid
- **Build & Testing**: Vue CLI 4, Sass, ESLint, Mocha / Chai

## Project Setup & Commands

```bash
# Install dependencies
npm install

# Compile and hot-reload for local development
npm run serve

# Compile and minify for production
npm run build

# Run unit tests
npm run test:unit

# Lint and fix files
npm run lint
```

See [vue.config.js](./vue.config.js) and the [Vue CLI Configuration Reference](https://cli.vuejs.org/config/) for build customization.

### i18n Translation Scripts (Optional)

`scripts/trans/` provides local helper scripts for translating locale files via DeepL or OpenAI-compatible APIs. Configure API keys via environment variables before running (never hardcode keys in source files):

```bash
# DeepL translator
export DEEPL_API_KEY="your-deepl-api-key"

# OpenAI-compatible translator
export OPENAI_API_KEY="your-openai-api-key"
export OPENAI_BASE_URL="https://api.openai.com/v1" # optional custom endpoint

npm run trans
```

See [scripts/trans/README.md](./scripts/trans/README.md) for details.

## Industrial Safety Notice

**Before connecting to real industrial hardware, perform a risk assessment and verify all independent safety safeguards.** Software defects, communication interruptions, or configuration errors may cause unexpected robot motion, downtime, property damage, or personal injury. Where personnel safety is involved, never rely solely on this HMI, on-screen buttons, or backend software for emergency stop (E-stop) or safety interlocks.

Please read the [Industrial Application Risk Notice and Liability Limitation Statement](../DISCLAIMER.md) before use.

## License

Copyright 2026 DUCO Robots CO., LTD.

Except as otherwise noted in specific files or third-party components, this frontend is licensed under the [Apache License, Version 2.0](../LICENSE) (SPDX: `Apache-2.0`).

- Subject to the license terms, you may use this project commercially, modify the source code, integrate it into closed-source products, and distribute it with equipment without disclosing your own application or modified source code.
- Redistribution of this project or derivative works must include a complete copy of [../LICENSE](../LICENSE), prominently mark modified files, and retain applicable notices from [../NOTICE](../NOTICE) per Section 4(d).
- Third-party open-source packages remain subject to their respective licenses; see [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md).
