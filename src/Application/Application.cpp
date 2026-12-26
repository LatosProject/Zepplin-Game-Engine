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
        Input::beginFrame();
        using Clock = std::chrono::steady_clock;
        auto lastTime = Clock::now();
        Window window(title, width, height);
        window.show();
        while (window.isOpen())
        {
            auto currentTime = Clock::now();
            window.pollEvent();
            std::chrono::duration<float> elapsed = currentTime - lastTime;
            float dt = elapsed.count();
            lastTime = currentTime;
            update(dt);
            onUpdate(dt);
            render();
        }
    }
    void Application::update(float dt)
    {
    }
    void Application::onUpdate(float dt)
    {
    }
    void Application::render()
    {
    }
}

