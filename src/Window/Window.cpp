#include <stdexcept>
#include <Zepplin/Window/Window.hpp>
namespace Zepplin
{
    LRESULT CALLBACK WindowProc(
        HWND hwnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam)
    {
        switch (message)
        {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }

        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    Window::Window()
    {
        WNDCLASSEXW wc{};

        wc.cbSize = sizeof(WNDCLASSEXW);
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = L"ZepplinWindow";

        RegisterClassExW(&wc);
        HWND hwnd = CreateWindowExW(
            0,
            L"ZepplinWindow",
            L"Zepplin Engine",
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            1280,
            720,
            nullptr,
            nullptr,
            GetModuleHandleW(nullptr),
            nullptr);
        if (hwnd == nullptr)
        {
            throw std::runtime_error("Failed to Create Window");
        }
        m_handle = hwnd;
    };
    Window::~Window()
    {
        if (m_handle)
        {
            DestroyWindow(m_handle);
        }
    };
    void Window::show() { ShowWindow(m_handle, SW_SHOW); }
}