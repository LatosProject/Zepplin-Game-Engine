#pragma once
#include <memory>
#include <Zepplin/Core/Export.hpp>
#include <Zepplin/Math/Vec2.hpp>
#include <filesystem>

struct SDL_Surface;

namespace Zepplin::Graphics
{
    class ZEPPLIN_API Texture
    {
    public:
        Texture();
        ~Texture();
        // 禁止复制
        Texture(const Texture &) = delete;
        Texture &operator=(const Texture &) = delete;
        // 允许移动
        Texture(Texture &&) noexcept;
        Texture &operator=(Texture &&) noexcept;

        void load(const std::filesystem::path &path);
        int width() const noexcept;
        int height() const noexcept;
        Vec2 getSize() const noexcept;

    private:
        friend class Renderer;
        friend class Font;
        explicit Texture(std::shared_ptr<SDL_Surface> surface);
        std::shared_ptr<SDL_Surface> getSurface() const noexcept;
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };
}
