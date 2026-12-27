#include <Zepplin/Application/Application.hpp>
#include <Zepplin/Graphics/Renderer.hpp>
#include <SDL3/SDL.h>
#include <filesystem>
#include <stdexcept>
#include <exception>
#include <iostream>
#include <Zepplin/Math/Rect.hpp>
#include <Zepplin/Input/Input.hpp>
#include "WallCollision.hpp"
#include "PlayerAnimation.hpp"
#include <array>
class MyGame : public Zepplin::Application
{

public:
    MyGame() : Application("Zepplin - Shapes and Texture", 1280, 720)
    {
        const char *basePath = SDL_GetBasePath();
        if (!basePath)
            throw std::runtime_error(SDL_GetError());
        const auto textures = std::filesystem::path(basePath) / "assets/textures";
        m_texture.load(textures / "player-walk.png");
        m_wallTexture.load(textures / "tile-grass.png");
    }

protected:
    void onRender(float dt, Zepplin::Graphics::Renderer &renderer) override
    {
        renderer.clear(color);
        for (const auto &wall : walls)
        {
            for (float y = wall.top(); y < wall.bottom(); y += 50.0f)
            {
                for (float x = wall.left(); x < wall.right(); x += 50.0f)
                {
                    renderer.drawTexture(m_wallTexture, {{x, y}, {50, 50}});
                }
            }
            renderer.drawRect(wall, {255, 180, 60, 255});
        }
        renderer.drawTexture(m_texture, animation.source(), rect);
        renderer.drawRect(Demo::playerCollider(rect), {80, 255, 120, 255});
        renderer.drawRect({{0, 0}, {1280, 720}}, {255, 180, 60, 255});
        renderer.present();
    }
    void onUpdate(float dt) override
    {
        using namespace Zepplin;
        const auto previous = rect.position;

        if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::A))
        {
            if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::W))
            {
                std::cout << "Input: A, W" << "\n";
                rect.position.x -= speed * dt;
                rect.position.y -= speed * dt;
            }
            else if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::S))
            {
                std::cout << "Input: A, S" << "\n";
                rect.position.x -= speed * dt;
                rect.position.y += speed * dt;
            }
            else
            {
                std::cout << "Input: A" << "\n";
                rect.position.x -= speed * dt;
            }
        }
        else if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::D))
        {
            if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::S))
            {
                std::cout << "Input: D, S" << "\n";
                rect.position.x += speed * dt;
                rect.position.y += speed * dt;
            }
            else if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::W))
            {
                std::cout << "Input: D, W" << "\n";
                rect.position.x += speed * dt;
                rect.position.y -= speed * dt;
            }
            else
            {
                std::cout << "Input: D" << "\n";
                rect.position.x += speed * dt;
            }
        }
        else if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::W))
        {
            if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::D))
            {
                std::cout << "Input: W, D" << "\n";
                rect.position.x += speed * dt;
                rect.position.y -= speed * dt;
            }
            else
            {
                std::cout << "Input: W" << "\n";
                rect.position.y -= speed * dt;
            }
        }
        else if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::S))
        {
            if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::D))
            {
                std::cout << "Input: S, D" << "\n";
                rect.position.x += speed * dt;
                rect.position.y -= speed * dt;
            }
            else
            {
                std::cout << "Input: S" << "\n";
                rect.position.y += speed * dt;
            }
        }
        auto collider = Demo::playerCollider(rect);
        const Zepplin::Rect previousVisual{previous, rect.size};
        Demo::resolveWalls(collider, Demo::playerCollider(previousVisual).position, walls);
        rect.position = {collider.position.x - 10, collider.position.y - 32};
        animation.update(dt, rect.position != previous);
    }

private:
    Zepplin::Graphics::Texture m_texture;
    Zepplin::Graphics::Texture m_wallTexture;
    Demo::PlayerAnimation animation;
    const std::array<Zepplin::Rect, 3> walls{{
        {{300, 100}, {50, 350}},
        {{550, 250}, {350, 50}},
        {{1000, 400}, {50, 250}},
    }};
    Zepplin::Rect rect{{0, 100}, {50, 50}};
    Zepplin::Color color{0, 0, 0, 0};
    bool left = false;
    bool right = false;
    bool top = false;
    bool bottom = false;
    const float speed = 100;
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
