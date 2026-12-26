#pragma once
#include <Zepplin/Core/Export.hpp>
#include <SDL3/SDL.h>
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
        SDL_Window *getSDLWindow() const noexcept;

    private:
        bool m_isOpen = true;
        SDL_Window *m_Window = nullptr;
    };
}
