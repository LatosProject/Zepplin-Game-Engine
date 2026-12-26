#include <Zepplin/Input/Key.hpp>

namespace Zepplin
{
    Key keyFromScancode(SDL_Scancode scancode)
    {
        switch (scancode)
        {
#define ZEPPLIN_KEY(name) case SDL_SCANCODE_##name: return Key::name
            ZEPPLIN_KEY(A); ZEPPLIN_KEY(B); ZEPPLIN_KEY(C); ZEPPLIN_KEY(D);
            ZEPPLIN_KEY(E); ZEPPLIN_KEY(F); ZEPPLIN_KEY(G); ZEPPLIN_KEY(H);
            ZEPPLIN_KEY(I); ZEPPLIN_KEY(J); ZEPPLIN_KEY(K); ZEPPLIN_KEY(L);
            ZEPPLIN_KEY(M); ZEPPLIN_KEY(N); ZEPPLIN_KEY(O); ZEPPLIN_KEY(P);
            ZEPPLIN_KEY(Q); ZEPPLIN_KEY(R); ZEPPLIN_KEY(S); ZEPPLIN_KEY(T);
            ZEPPLIN_KEY(U); ZEPPLIN_KEY(V); ZEPPLIN_KEY(W); ZEPPLIN_KEY(X);
            ZEPPLIN_KEY(Y); ZEPPLIN_KEY(Z);
#undef ZEPPLIN_KEY
            case SDL_SCANCODE_0: return Key::Num0; case SDL_SCANCODE_1: return Key::Num1;
            case SDL_SCANCODE_2: return Key::Num2; case SDL_SCANCODE_3: return Key::Num3;
            case SDL_SCANCODE_4: return Key::Num4; case SDL_SCANCODE_5: return Key::Num5;
            case SDL_SCANCODE_6: return Key::Num6; case SDL_SCANCODE_7: return Key::Num7;
            case SDL_SCANCODE_8: return Key::Num8; case SDL_SCANCODE_9: return Key::Num9;
            case SDL_SCANCODE_F1: return Key::F1; case SDL_SCANCODE_F2: return Key::F2;
            case SDL_SCANCODE_F3: return Key::F3; case SDL_SCANCODE_F4: return Key::F4;
            case SDL_SCANCODE_F5: return Key::F5; case SDL_SCANCODE_F6: return Key::F6;
            case SDL_SCANCODE_F7: return Key::F7; case SDL_SCANCODE_F8: return Key::F8;
            case SDL_SCANCODE_F9: return Key::F9; case SDL_SCANCODE_F10: return Key::F10;
            case SDL_SCANCODE_F11: return Key::F11; case SDL_SCANCODE_F12: return Key::F12;
            case SDL_SCANCODE_SPACE: return Key::Space; case SDL_SCANCODE_RETURN: return Key::Enter;
            case SDL_SCANCODE_ESCAPE: return Key::Escape; case SDL_SCANCODE_TAB: return Key::Tab;
            case SDL_SCANCODE_BACKSPACE: return Key::Backspace;
            case SDL_SCANCODE_LSHIFT: return Key::LeftShift; case SDL_SCANCODE_RSHIFT: return Key::RightShift;
            case SDL_SCANCODE_LCTRL: return Key::LeftControl; case SDL_SCANCODE_RCTRL: return Key::RightControl;
            case SDL_SCANCODE_LALT: return Key::LeftAlt; case SDL_SCANCODE_RALT: return Key::RightAlt;
            case SDL_SCANCODE_UP: return Key::Up; case SDL_SCANCODE_DOWN: return Key::Down;
            case SDL_SCANCODE_LEFT: return Key::Left; case SDL_SCANCODE_RIGHT: return Key::Right;
            default: return Key::Unknown;
        }
    }
}
