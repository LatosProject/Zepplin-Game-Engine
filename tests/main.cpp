#include <algorithm>
#include <array>
#include <vector>
#include <Zepplin/Animation/Animator.hpp>
#include <Zepplin/Application/Application.hpp>
#include <Zepplin/Graphics/Renderer.hpp>
#include <Zepplin/Graphics/Texture.hpp>
#include <Zepplin/Collision/Collision.hpp>
#include <filesystem>
#include <stdexcept>
#include <exception>
#include <iostream>
#include <Zepplin/Math/Rect.hpp>
#include <Zepplin/Input/Input.hpp>
#include "./Player.cpp"
class MyGame : public Zepplin::Application
{

public:
    MyGame() : Application("demo", 1920, 1080)
    {
        mapTexture.load("assets/textures/tiny-dungeon/map.png");
        camera.setBoundsEnabled(true);
        camera.setBound({{0.0f, 0.0f},
                         mapTexture.getSize()});
    }

private:
    Zepplin::Graphics::Texture mapTexture;

protected:
    void onRender(float dt, Zepplin::Graphics::Renderer &renderer) override
    {
        renderer.clear(color);
        renderer.beginCamera2D(camera, {getWindowSize()});
        renderer.drawTexture(
            mapTexture,
            {mapPos,
             mapTexture.getSize()});
        player.render(renderer);
        if (showColliders_)
        {
            renderer.drawRect(player.getBounds(), {0, 255, 0, 255});
            for (const auto &collider : walls)
                renderer.drawRect(collider, {255, 80, 80, 255});
        }
        renderer.endCamera2D();
        renderer.present();
    }

    void onUpdate(float dt) override
    {
        using namespace Zepplin;
        // 游戏开场放大动画
        if (camera.getZoom() < 1.5f)
        {
            camera.setZoom(
                std::min(camera.getZoom() + 0.2f * dt, 1.5f));
        }

        // DEBUG
        if (Input::isKeyPressed(Input::Key::F1))
            showColliders_ = !showColliders_;

        if (camera.getZoom() >= 1.5f)
        {
            player.update(dt, walls);
        }

        // 将摄像机限制在角色材质居中
        const Zepplin::Rect playerRect{
            player.getPosition(),
            player.getSize()};
        camera.setPosition(playerRect.center());
        camera.applyBounds(getWindowSize());
    }

private:
    Zepplin::Vec2 mapPos = {0, 0};
    Zepplin::Vec2 cameraPos{992, 608};
    Zepplin::Camera2D camera{cameraPos, 1.0f};
    Zepplin::Color color{0, 0, 0, 0};
    bool showColliders_ = false;
    Player player{{992.0f, 656.0f}};
    const std::vector<Zepplin::Rect> walls = {
        {{0, 0}, {56, 576}},
        {{136, 0}, {208, 288}},
        {{136, 288}, {104, 288}},
        {{240, 0}, {376, 448}},
        {{616, 0}, {368, 128}},
        {{616, 128}, {24, 200}},
        {{960, 128}, {24, 200}},
        {{616, 328}, {368, 32}},
        {{520, 360}, {320, 152}},
        {{840, 360}, {240, 280}},
        {{984, 0}, {184, 256}},
        {{1064, 256}, {104, 104}},
        {{1168, 0}, {344, 448}},
        {{1416, 448}, {112, 192}},
        {{1512, 0}, {496, 256}},
        {{1512, 256}, {24, 296}},
        {{1992, 256}, {56, 384}},
        {{0, 840}, {208, 160}},
        {{200, 712}, {176, 288}},
        {{0, 1000}, {312, 280}},
        {{304, 936}, {72, 152}},
        {{840, 776}, {496, 104}},
        {{584, 840}, {272, 104}},
        {{584, 936}, {136, 88}},
        {{712, 1000}, {232, 88}},
        {{936, 872}, {24, 128}},
        {{960, 872}, {376, 88}},
        {{1480, 712}, {568, 168}},
        {{1480, 880}, {304, 272}},
        {{1784, 872}, {264, 88}},
    };
};

int main(int argc, char *argv[])
{
    try
    {
        MyGame game{};
        game.run();
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
