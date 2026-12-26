#include <Zepplin/Window/Window.hpp>
#include <Zepplin/Input/Input.hpp>
#include <SDL3/SDL.h>
#include <stdexcept>
#include <memory>

namespace Zepplin
{
    class Window::Impl
    {
    public:
        bool m_isOpen = true;
        SDL_Window *m_Window = nullptr;
    };
    Window::Window(const char *title, int width, int height) : m_impl(std::make_unique<Impl>())
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
            throw std::runtime_error(SDL_GetError());
        m_impl->m_Window = SDL_CreateWindow(title, width, height, 0);
        if (!m_impl->m_Window)
            throw std::runtime_error(SDL_GetError());
    }
    Window::~Window()
    {
        if (m_impl->m_Window)
            SDL_DestroyWindow(m_impl->m_Window);
        SDL_Quit();
    }
    void Window::pollEvent()
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                m_impl->m_isOpen = false;
            }
            else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat)
                Input::processKeyPressed(keyFromScancode(event.key.scancode));
            else if (event.type == SDL_EVENT_KEY_UP)
                Input::processKeyReleased(keyFromScancode(event.key.scancode));
        }
    }
    bool Window::isOpen() const { return m_impl->m_isOpen && m_impl->m_Window != nullptr; }
    void Window::show() { SDL_ShowWindow(m_impl->m_Window); }

    SDL_Window *Window::getSDLWindow() const noexcept
    {
        return m_impl->m_Window;
    }

}
