#pragma once
#include <Zepplin/Core/Export.hpp>
#include <memory>

struct SDL_Window;

namespace Zepplin::Graphics
{
    class Renderer;
}
namespace Zepplin
{
    class ZEPPLIN_API Window
    {
    public:
        Window(const char *title, int width, int height);
        ~Window();
        void show();
        void pollEvent();
        bool isOpen() const;

    private:
        friend class Graphics::Renderer;
        SDL_Window *getSDLWindow() const noexcept;
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };
}
