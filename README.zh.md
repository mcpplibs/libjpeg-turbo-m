# libjpeg-turbo

> libjpeg-turbo 的 TurboJPEG API（JPEG 压缩、解压与无损变换）的 C++23 模块封装。

[English](README.md) · **简体中文** · [Upstream](https://github.com/libjpeg-turbo/libjpeg-turbo) · [Releases](https://github.com/mcpplibs/libjpeg-turbo-m/releases) · [mcpp](https://github.com/mcpp-community/mcpp) · [Index](https://github.com/mcpplibs/mcpp-index)

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)
[![mcpp-community](https://img.shields.io/badge/mcpp--community-mwrap-blue)](https://github.com/mcpp-community)
[![CI](https://github.com/mcpplibs/libjpeg-turbo-m/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/mcpplibs/libjpeg-turbo-m/actions/workflows/ci.yml)

上游的 C API 保持原样：`<turbojpeg.h>` 里的每个枚举、枚举值、结构和函数都是上游的全局实体。
库逐字节取自 3.2.1 发布包，按上游 TurboJPEG 静态库的源文件清单构建，有三处选择：只用 C 代码、
不带 SIMD 扩展；zlib 和 libspng 用索引里的包（`compat.zlib`、`compat.libspng`）而不是树内副本，
所以同时用到它们的程序各只链接一份；关闭浮点收缩。默认路径全程整数运算，所以同一个文件在各平台解出相同的像素，同一幅
图在各平台压出相同的字节。

## Modules

- `import mcpplibs.mwrap.libjpeg_turbo;`：TurboJPEG 3 API（`tj3Init`、`tj3Set`／`tj3Get`、`tj3DecompressHeader`、`tj3Decompress8/12/16`、`tj3Compress8/12/16`、YUV 系列、`tj3Transform`、`tj3LoadImage8/12/16`、`tj3SaveImage8/12/16`），以及上游仍然声明的 2.x 函数：7 个枚举、68 个枚举值、4 个类型、80 个函数

> More Modules API -> [上游 README](upstream/libjpeg-turbo/README.md) 与 [turbojpeg.h](upstream/libjpeg-turbo/src/turbojpeg.h) 的注释

## 快速开始

```sh
mcpp new picture --template mcpplibs.mwrap.libjpeg_turbo@3.2.1.2
cd picture
mcpp run
```

默认模板在内存里压缩一幅小图，读回它的尺寸与采样方式，再解码成 RGB；`mcpp run -- <file.jpg>`
读取你自己的 JPEG。

```toml
[dependencies]
mcpplibs.mwrap.libjpeg_turbo = "3.2.1.2"
```

```cpp
import std;
import mcpplibs.mwrap.libjpeg_turbo;

namespace jpeg = mcpplibs::mwrap::libjpeg_turbo;

std::vector<unsigned char> rgb_of(std::span<const unsigned char> file, int& width, int& height) {
    std::vector<unsigned char> pixels;
    tjhandle decoder = jpeg::tj3Init(TJINIT_DECOMPRESS);
    if (tj3DecompressHeader(decoder, file.data(), file.size()) == 0) {
        width = tj3Get(decoder, TJPARAM_JPEGWIDTH);
        height = tj3Get(decoder, TJPARAM_JPEGHEIGHT);
        pixels.resize(static_cast<std::size_t>(width) * height * jpeg::tjPixelSize[TJPF_RGB]);
        if (tj3Decompress8(decoder, file.data(), file.size(), pixels.data(), 0, TJPF_RGB) != 0) pixels.clear();
    }
    tj3Destroy(decoder);
    return pixels;
}
```

## 宏与常量

模块不能导出宏，也不能导出头文件里用 `static` 定义的常量。它们各自以原名适配在
`mcpplibs::mwrap::libjpeg_turbo` 里，取头文件给的值（共 55 个，由 `tools/surface.py` 从头文件生成）：

- 常量宏写成 `inline constexpr int`（`TJ_NUMPF`、`TJ_NUMSAMP`、`TJXOPT_*`、`TURBOJPEG_VERSION_NUMBER`、2.x 的 `TJFLAG_*`）；
- 表与值（`tjPixelSize`、`tjRedOffset`、`tjGreenOffset`、`tjBlueOffset`、`tjAlphaOffset`、`tjMCUWidth`、`tjMCUHeight`、`TJUNSCALED`、`TJUNCROPPED`）；
- 带参数的宏写成函数：`tj3Init(initType)`、`TJSCALED(dimension, scalingFactor)`、`TJPAD(width)`。

## 封装范围

- 已封装：`<turbojpeg.h>` 的全部名字（导出 159 个，适配 55 个）。
- libjpeg API（`<jpeglib.h>`、`jpeg_*`）已构建并链接（TurboJPEG 建立在它之上），头文件也在包含路径上，但没有作为模块导出：它的用法依赖宏和 `setjmp`。
- 同一个翻译单元里再包含 `<turbojpeg.h>`，看到的是同一批实体（`tests/header_mix_test.cpp`）。
- 不包含：SIMD 扩展（x86 汇编需要 NASM；默认路径下 C 代码给出相同的像素，只是更慢）、命令行程序（`cjpeg`、`djpeg`、`jpegtran`、`tjbench`）、Java 绑定、上游的测试套件。
- `port/include` 放的是上游构建时配置出来的头文件（`jconfig.h`、`jconfigint.h`、`jversion.h`），按 Linux、macOS、Windows 上的 GCC 与 Clang 写出。

## 验证

- `mcpp test`：上游的 `testorig.jpg` 解码结果的 MD5 与上游回归测试的期望值一致（`MD5_PPM_EXAMPLE_DECOMPRESS`，`dea1d7bbc37e39adf628342c86096641`）；压缩一幅图，固定它的字节和解码后的像素；缩放解码到另一种像素格式；不解码旋转四分之一圈再转回，像素完全相同；不是 JPEG 的数据被拒绝；适配的常量与头文件逐项相等。
- `python3 tools/check_exports.py`：模块与 `tools/surface.py` 从头文件推导的结果完全一致，头文件声明或定义的名字没有遗漏。
- `python3 tools/test_template.py`：从已安装的副本 `mcpp new`，严格构建并运行生成的工程。
- CI：Linux（GCC 16、LLVM 23）、macOS 与 Windows（LLVM 23）。

## License

封装部分为 Apache-2.0（mcpp-community）。libjpeg-turbo 采用 IJG 许可证与修改版（三条款）BSD 许可证
（部分代码为 zlib 许可证）；本软件部分基于 Independent JPEG Group 的工作。libspng 为 BSD 2-Clause。
它们的 README 与许可证文件保存在 `upstream/libjpeg-turbo/`，并随程序的许可证一起部署。来源记录：
`upstream/documents.json`。
