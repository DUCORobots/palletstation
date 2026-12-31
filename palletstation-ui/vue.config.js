const webpack = require('webpack');
const path = require('path');
const packageInfo = require('./package.json')
const version = packageInfo.version

function resolve(dir) {
    return path.join(__dirname, dir);
}

const header = `Copyright 2023 DUCO. Version ${version}`;
module.exports = {
    productionSourceMap: false,
    css: {
        loaderOptions: {
            // 没有分号会报错
            sass: {
                // data: '@import "@/assets/css/vars.scss";' //旧版sass-loader写法(8.0以下)
                prependData: `@import "@/scss/var.scss";` //新版scss-loader(8.0及以上)
            }
        }
    },
    configureWebpack: {
        plugins: [
          new webpack.BannerPlugin(header)
        ],
      },
    chainWebpack:(config) => {
        config.plugin('html')
        .tap(options => {
            options[0].title = '码垛工作站'
            options[0].meta={author: 'DUCO', version: version}
            return options
        })

        config.module.rule('img').exclude.add(resolve('src/assets/icons')).end();
        const svgRule = config.module.rule('svg');
        svgRule.uses.clear();
        svgRule
            .test(/\.svg$/)
            .include.add(resolve('src/assets/icons'))
            .end()
            .use('svg-sprite-loader')
            .loader('svg-sprite-loader')
            .options({
                symbolId: 'icon-[name]',
            })
            .end();
    }
}
