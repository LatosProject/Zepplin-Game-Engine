#pragma once
#include <Windows.h>
#include <Zepplin/Core/Export.hpp>
namespace Zepplin
{
    class ZEPPLIN_API Window
    {
    public:
        Window();
        ~Window();
        void show();

    private:
        HWND m_handle = nullptr;
    };
}