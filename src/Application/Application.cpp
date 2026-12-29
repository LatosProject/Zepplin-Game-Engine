#include <Zepplin/Application/Application.hpp>
#include <Zepplin/Window/Window.hpp>
#include <Zepplin/Graphics/Renderer.hpp>
#include <Zepplin/Input/Input.hpp>
#include <chrono>
namespace Zepplin
{
    Application::Application(const char *title, int width, int height) : title(title), width(width), height(height) {};
    void Application::run()
    {
        using Clock = std::chrono::steady_clock;
        auto lastTime = Clock::now();
        Window window(title, width, height);
        m_Renderer = std::make_unique<Graphics::Renderer>(window);
        window.show();
        try
        {
            while (window.isOpen())
            {
                Input::beginFrame();
                auto currentTime = Clock::now();
                window.pollEvent();
                if (!window.isOpen())
                    break;
                std::chrono::duration<float> elapsed = currentTime - lastTime;
                float dt = elapsed.count();
                lastTime = currentTime;
                onUpdate(dt);
                onRender(dt, *m_Renderer);
            }
        }
        catch (...)
        {
            // 即使发生异常，也必须先销毁成员渲染器，再销毁局部窗口。
            m_Renderer.reset();
            throw;
        }
        m_Renderer.reset();
    }
    void Application::onUpdate(float dt)
    {
    }
    void Application::onRender(float dt, Graphics::Renderer &renderer)
    {
    }
    int Application::getWindowHeight()
    {
        return height;
    }
    int Application::getWindowWidth()
    {
        return width;
    }
    Vec2 Application::getWindowSize() const
    {
        return {
            width,
            height};
    }
}
