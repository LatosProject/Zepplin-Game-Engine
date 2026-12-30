#pragma once
#include <filesystem>
#include <memory>
#include <string_view>
#include <Zepplin/Core/Export.hpp>
#include <Zepplin/Graphics/Texture.hpp>
#include <Zepplin/Math/Color.hpp>
#include <Zepplin/Math/Vec2.hpp>

namespace Zepplin::Graphics
{
    // 在创建字体的线程上加载、测量、渲染和销毁。自动管理 SDL_ttf 生命周期。
    class ZEPPLIN_API Font
    {
    public:
        Font();
        Font(const std::filesystem::path &path, float pointSize);
        ~Font();
        Font(const Font &) = delete;
        Font &operator=(const Font &) = delete;
        Font(Font &&) noexcept;
        Font &operator=(Font &&) noexcept;

        // 字号必须为有限正数；加载失败时保留原字体。
        void load(const std::filesystem::path &path, float pointSize);

        // 单行 UTF-8 文本；空文本的尺寸为 {0, 0}。
        Vec2 measureText(std::string_view text) const;

        // 生成独立于字体生命周期的纹理，复用 Renderer::drawTexture 绘制。
        // 空文本抛出 invalid_argument；内容变化时重新生成，不要每帧调用。
        Texture renderText(std::string_view text,
                           Color color = {255, 255, 255, 255}) const;

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };
}
