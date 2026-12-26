#include <Zepplin/Window/Window.hpp>
#include <Zepplin/Graphics/Renderer.hpp>
#include <iostream>

namespace Zepplin::Graphics
{
    class Renderer::Impl
    {
    public:
        SDL_Window *m_Window = nullptr;
    };

    Renderer::Renderer(Window &window) : m_impl(std::make_unique<Impl>())
    {
        m_impl->m_Window = window.getSDLWindow();
    }
    Renderer::~Renderer() = default;
    Renderer::Renderer(Renderer &&) noexcept = default;

}