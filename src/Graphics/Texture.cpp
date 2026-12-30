#include <Zepplin/Graphics/Texture.hpp>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <stdexcept>
#include <string>
#include <utility>

namespace Zepplin::Graphics
{
    class Texture::Impl
    {
    public:
        std::shared_ptr<SDL_Surface> surface;
    };

    Texture::Texture() = default;
    Texture::~Texture() = default;
    Texture::Texture(Texture &&) noexcept = default;
    Texture &Texture::operator=(Texture &&) noexcept = default;

    Texture::Texture(std::shared_ptr<SDL_Surface> surface)
        : m_impl(std::make_unique<Impl>())
    {
        m_impl->surface = std::move(surface);
    }

    std::shared_ptr<SDL_Surface> Texture::getSurface() const noexcept
    {
        return m_impl ? m_impl->surface : nullptr;
    }

    int Texture::width() const noexcept
    {
        return m_impl ? m_impl->surface->w : 0;
    }

    int Texture::height() const noexcept
    {
        return m_impl ? m_impl->surface->h : 0;
    }

    Vec2 Texture::getSize() const noexcept
    {
        return {static_cast<float>(width()), static_cast<float>(height())};
    }

    void Texture::load(const std::filesystem::path &path)
    {
        const auto utf8 = path.u8string();
        const std::string filename(utf8.begin(), utf8.end());

        auto next = std::make_unique<Impl>();
        next->surface = std::shared_ptr<SDL_Surface>(
            IMG_Load(filename.c_str()), SDL_DestroySurface);

        if (!next->surface)
        {
            throw std::runtime_error(
                "Failed to load image '" + filename +
                "': " + SDL_GetError());
        }

        // 加载成功后才替换旧图像，加载失败时保留旧图像。
        m_impl = std::move(next);
    }
}
