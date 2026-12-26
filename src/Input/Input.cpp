#include <Zepplin/Input/Input.hpp>

namespace Zepplin
{
    namespace
    {
        constexpr int keyIndex(Key key)
        {
            return static_cast<int>(key);
        }
    }

    bool Input::m_keyStates[static_cast<int>(Key::Count)] = {};
    bool Input::m_keyPressed[static_cast<int>(Key::Count)] = {};
    bool Input::m_keyReleased[static_cast<int>(Key::Count)] = {};

    bool Input::isKeyDown(Key key)
    {
        return key != Key::Unknown && key != Key::Count && m_keyStates[keyIndex(key)];
    }

    bool Input::isKeyPressed(Key key)
    {
        return key != Key::Unknown && key != Key::Count && m_keyPressed[keyIndex(key)];
    }

    bool Input::isKeyReleased(Key key)
    {
        return key != Key::Unknown && key != Key::Count && m_keyReleased[keyIndex(key)];
    }

    void Input::processKeyReleased(Key key)
    {
        if (key == Key::Unknown || key == Key::Count)
            return;
        const int i = keyIndex(key);
        m_keyReleased[i] = true;
        m_keyPressed[i] = false;
        m_keyStates[i] = false;
    }

    void Input::processKeyPressed(Key key)
    {
        if (key == Key::Unknown || key == Key::Count)
            return;
        const int i = keyIndex(key);
        m_keyReleased[i] = false;
        m_keyPressed[i] = true;
        m_keyStates[i] = true;
    }

    void Input::beginFrame()
    {
        for (int i = 0; i < static_cast<int>(Key::Count); ++i)
        {
            m_keyPressed[i] = false;
            m_keyReleased[i] = false;
        }
    }
}
