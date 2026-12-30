# 字体渲染

构建时 CMake 会获取 SDL3_ttf 和 FreeType，第一次配置需要网络。
需要 CMake 3.21 或更新版本。
不需要手动调用 `TTF_Init()` / `TTF_Quit()`。

将自己有权使用的字体文件放入 `assets/fonts/`，例如
`assets/fonts/NotoSansSC-Regular.ttf`（此仓库未附带字体）。
显示中文需要字体包含对应字形，文本编码为 UTF-8。

```cpp
#include <Zepplin/Graphics/Font.hpp>
#include <Zepplin/Graphics/Renderer.hpp>

Zepplin::Graphics::Font font("assets/fonts/NotoSansSC-Regular.ttf", 28.0f);
auto label = font.renderText("你好，Mini2D！", {255, 255, 255, 255});

// 每帧只绘制，无需重新生成文字。
renderer.drawTexture(label, {{50, 50}, label.getSize()});

// 分数变化时替换纹理。
label = font.renderText("分数：100");

// 无需创建纹理即可测量文本尺寸。
auto size = font.measureText("分数：100");
```

- `Font` 和 `Texture` 不可复制，可移动；默认构造的 `Font` 通过 `load(path, size)` 加载。
- 字体加载失败抛出 `std::runtime_error`，已有字体保持不变。
- 字号必须是有限正数，否则抛出 `std::invalid_argument`。
- `measureText("")` 返回 `{0, 0}`；`renderText("")` 抛出
  `std::invalid_argument`。不显示文字时直接跳过绘制。
- 当前接口渲染单行文本，不自动换行，也不处理换行符。
- 当前构建关闭了 HarfBuzz 和 SVG 彩色字形支持，适合普通中英文；
  阿拉伯文等复杂文字塑形和彩色 SVG emoji 不在此封装的支持范围内。
- 纹理独立拥有像素数据，字体销毁或重新加载后仍可绘制。
- `Renderer` 负责 GPU 缓存；只在文字内容、颜色或字体变化时重新生成纹理。
- 字体操作和销毁应在创建字体的线程执行。
- `beginCamera2D()` 内绘制的文字会随相机移动和缩放；
  固定 UI 文字应在 `endCamera2D()` 后绘制。

底层单行渲染使用 [SDL3_ttf 的 TTF_RenderText_Blended](https://wiki.libsdl.org/SDL3_ttf/TTF_RenderText_Blended)。

运行测试：

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

测试会查找系统字体，不修改或复制系统字体。找不到时测试标为跳过；
可在配置时传入 `-DZEPPLIN_TEST_FONT="字体文件的绝对路径"`。
