
#pragma once
#include <Zepplin/Window/Window.hpp>
#include <Zepplin/Core/Export.hpp>
namespace Zepplin
{
    class ZEPPLIN_API Application
    {
    public:
        void run();

    private:
        Window m_window;
    };
}