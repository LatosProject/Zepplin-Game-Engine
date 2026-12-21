
#include <Zepplin/Graphics/Renderer.hpp>
#include <iostream>
namespace Zepplin::Graphics
{
    class Renderer::Impl
    {
    public:
        int width = 1280;
        int height = 720;

        void render()
        {
            std::cout << "width = " << width << ", height = " << height << '\n';
        };
    };

    Renderer::Renderer() : m_impl(std::make_unique<Impl>()) {}
    Renderer::~Renderer() = default;
    // 允许移动
    Renderer::Renderer(Renderer &&) noexcept = default;

    void Renderer::render()
    {
        if (!m_impl)
        {
            return;
        }
        m_impl->render();
    }
}