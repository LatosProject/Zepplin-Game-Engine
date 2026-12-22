#include <Zepplin/Application/Application.hpp>
#include <Zepplin/Window/Window.hpp>
namespace Zepplin
{
    void Application::run()
    {
        m_window.show();
        MSG msg{};

        while (GetMessage(&msg, nullptr, 0, 0) > 0)
        {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
}