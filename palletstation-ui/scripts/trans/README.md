# README

## 版本 

node版本最好大于16

- 注：如项目所需node版本为12，可先npm i安装完依赖后，再切换node版本到16进行翻译或csv文件生成；

## 项目配置

package.json:

```javaScript
    "type": "module",
    "scripts": {
        "trans": "node scripts/trans/index.js",
        "lang/csv": "node scripts/trans/generate-csv.js",
        "lang/import": "node scripts/trans/import-csv.js"
    },
    "dependencies": {
        "openai": "^4.59.0",
        "axios": "^1.7.9",
        "csv-parse": "^5.3.6"
    }
```



## 文件目录

```
scripts/trans/
├── config.js                  # 配置文件：源语言、目标语言、路径等
├── index.js                   # 主入口：语言合并 + 翻译逻辑
├── generate-csv.js            # 生成语言文件对照表 CSV
├── import-csv.js              # 导入 CSV 文件
├── translators/
│   ├── deepl.js               # DeepL 翻译插件
│   └── openai.js              # OpenAI 翻译插件
├── utils/
│   ├── file.js                # 加载/保存语言文件的方法（支持 ESM 格式）
│   ├── flat.js                # 对象扁平化 & 还原方法
│   └── sleep.js               # 通用 sleep 工具函数
```

## 翻译

1. 找到目录下的config文件，配置源语言和目标语言；
2. 当前终端下运行 `npm run trans`;
3. 生成文件覆盖原src/lang下面的文件;

## 生成csv文件

1. 可以配置生成的语言类型，确保你需要的语言包含在`SOURCE_LANG`,`TARGET_LANGS`,`OTHER_LANG`中;
2. 当前终端下运行 `npm run lang/csv`;
3. 生成文件保存地址为 src/lang.scv;

## 导入csv文件

1. 将校对后的lang.csv文件拷贝到src下;
2. 可配置config文件;
3. 当前终端下运行 `npm run lang/import`;

## 注意事项

1. 翻译繁体中文 -> 源语言为简体中文;
2. 翻译其余语言 -> 源语言为英文;
3. 建议先校对好中英文的文件，如果行数不一致，可先更改源语言和目标语言分别为zh和en，运行`npm run trans`来统一;
4. 当前`LANG_MAP`中挪威语的对应简写为`nb`, 若项目中维护的语言文件为`no`，可先复制一份`no.js`保存为`nb.js`,翻译结束后手动处理一下，将`nb.js`中的内容复制到`no.js`;
5. 当前翻译脚本不支持越南语;
6. 目前只支持js文件，翻译ts文件的时候先把文件后缀名改成js;