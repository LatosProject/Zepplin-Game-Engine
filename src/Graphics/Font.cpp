#include <Zepplin/Graphics/Font.hpp>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

namespace Zepplin::Graphics
{
    class Font::Impl
    {
    public:
        TTF_Font *font = nullptr;

        Impl()
        {
            if (!TTF_Init())
                throw std::runtime_error(std::string("Failed to initialize SDL_ttf: ") + SDL_GetError());
        }

        ~Impl()
        {
            if (font)
                TTF_CloseFont(font);
            TTF_Quit();
        }
    };

    Font::Font() = default;
    Font::Font(const std::filesystem::path &path, float pointSize)
    {
        load(path, pointSize);
    }
    Font::~Font() = default;
    Font::Font(Font &&) noexcept = default;
    Font &Font::operator=(Font &&) noexcept = default;

    void Font::load(const std::filesystem::path &path, float pointSize)
    {
        if (!std::isfinite(pointSize) || pointSize <= 0)
            throw std::invalid_argument("Font point size must be finite and positive");

        const auto utf8 = path.u8string();
        const std::string filename(utf8.begin(), utf8.end());
        auto next = std::make_unique<Impl>();
        next->font = TTF_OpenFont(filename.c_str(), pointSize);
        if (!next->font)
            throw std::runtime_error("Failed to load font '" + filename + "': " + SDL_GetError());
        m_impl = std::move(next);
    }

    Vec2 Font::measureText(std::string_view text) const
    {
        if (!m_impl)
            throw std::runtime_error("Cannot measure text with an unloaded font");
        if (text.empty())
            return {0, 0};

        int width = 0;
        int height = 0;
        if (!TTF_GetStringSize(m_impl->font, text.data(), text.size(), &width, &height))
            throw std::runtime_error(std::string("Failed to measure text: ") + SDL_GetError());
        return {static_cast<float>(width), static_cast<float>(height)};
    }

    Texture Font::renderText(std::string_view text, Color color) const
    {
        if (!m_impl)
            throw std::runtime_error("Cannot render text with an unloaded font");
        if (text.empty())
            throw std::invalid_argument("Cannot render empty text");

        std::shared_ptr<SDL_Surface> surface(
            TTF_RenderText_Blended(m_impl->font, text.data(), text.size(),
                                   {color.r, color.g, color.b, color.a}),
            SDL_DestroySurface);
        if (!surface)
            throw std::runtime_error(std::string("Failed to render text: ") + SDL_GetError());
        return Texture(std::move(surface));
    }
}
