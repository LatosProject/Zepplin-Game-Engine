#pragma once
#include <Zepplin/Input/Key.hpp>
#include <Zepplin/Core/Export.hpp>

namespace Zepplin
{
    class ZEPPLIN_API Input
    {
    public:
        using Key = Zepplin::Key;
        static bool isKeyDown(Key key);
        static bool isKeyPressed(Key key);
        static bool isKeyReleased(Key key);
        static void processKeyReleased(Key key);
        static void processKeyPressed(Key key);
        static void beginFrame();

    private:
        static bool m_keyStates[static_cast<int>(Key::Count)];
        static bool m_keyPressed[static_cast<int>(Key::Count)];
        static bool m_keyReleased[static_cast<int>(Key::Count)];
    };
}
