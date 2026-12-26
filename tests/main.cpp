#include <Zepplin/Application/Application.hpp>
#include <Zepplin/Graphics/Renderer.hpp>
#include <SDL3/SDL.h>
#include <array>
#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <Zepplin/Math/Rect.hpp>
#include <windows.h>
class MyGame : public Zepplin::Application
{

public:
    MyGame() : Application("Zepplin - Shapes and Texture", 1280, 720)
    {
        m_texture.load("./assets/textures/tile-gem.png");
    }

protected:
    void onRender(float dt, Zepplin::Graphics::Renderer &renderer) override
    {
        renderer.clear(color);
        renderer.drawTexture(m_texture, rect);
        renderer.present();
    }
    void onUpdate(float dt) override
    {
        using namespace Zepplin;
        if (left)
        {
            rect.position.x -= speed * dt;
        }
        else if (right)
        {
            rect.position.x += speed * dt;
        }
        if (rect.position.x >= 1180)
        {
            right = false;
            left = true;
        }
        else if (rect.position.x <= 0)
        {
            right = true;
            left = false;
        }
    }

private:
    Zepplin::Graphics::Texture m_texture;
    Zepplin::Rect rect{{0, 100}, {100, 100}};
    Zepplin::Color color{0, 0, 0, 0};
    bool left = false;
    bool right = true;
    const float speed = 600;
};

int main()
{
    try
    {
        MyGame game;
        game.run();
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
