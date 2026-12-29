#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <SDL3/SDL.h>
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
class MyGame : public Zepplin::Application
{

public:
    MyGame() : Application("demo", 1920, 1080)
    {
        mapTexture.load("assets/textures/tiny-dungeon/map.png");
        // 初始化动画
        for (std::size_t direction = 0; direction < walkClips_.size(); ++direction)
        {
            auto &clip = walkClips_[direction];
            clip.texture.load("assets/textures/girl-animation/walk.png");
            for (int frame = 1; frame <= 8; ++frame)
                clip.frames.push_back({{{frame * 64.0f, direction * 64.0f}, {64, 64}}, 0.125f});
        }
        // 初始化播放的动画
        animator_.play(walkClips_[facing_], PlaybackMode::Loop);
        animator_.pause();
        camera.setBoundsEnabled(true);
        camera.setBound({{0.0f, 0.0f},
                         mapTexture.getSize()});

        mapColliders = {
            // ===== 上半部分 =====
            // 左侧地图边缘
            {{0, 0}, {56, 576}},
            // 左上凸出的墙体及其后方区域
            {{136, 0}, {208, 288}},
            // 左上向下延伸的区域
            {{136, 288}, {104, 288}},
            // 上方左侧的大块区域
            {{240, 0}, {376, 448}},
            // 中上方矩形庭院的上墙
            {{616, 0}, {368, 128}},
            // 庭院左墙、右墙、下墙
            {{616, 128}, {24, 200}},
            {{960, 128}, {24, 200}},
            {{616, 328}, {368, 32}},
            // 庭院下方到门墙之间
            {{520, 360}, {320, 152}},
            // 中间向下延伸的大块区域
            {{840, 360}, {240, 280}},
            // 庭院右侧上方区域
            {{984, 0}, {184, 256}},
            // 中部竖墙
            {{1064, 256}, {104, 104}},
            // 中右上方大块区域
            {{1168, 0}, {344, 448}},
            // 中右侧向下延伸的区域
            {{1416, 448}, {112, 192}},
            // 右上房间上方及上墙
            {{1512, 0}, {496, 256}},
            // 右上房间左墙
            {{1512, 256}, {24, 296}},
            // 右上房间右墙及地图右边缘
            {{1992, 256}, {56, 384}},
            // ===== 下半部分左侧 =====
            // 左下区域的上半部分
            {{0, 840}, {208, 160}},
            // 左下区域靠上的凸起
            {{200, 712}, {176, 288}},
            // 左下大块区域
            {{0, 1000}, {312, 280}},
            // 左下区域向右凸出的墙
            {{304, 936}, {72, 152}},
            // ===== 下半部分中间 =====
            // 中下方上沿区域
            {{840, 776}, {496, 104}},
            // 中下方左侧凸出区域
            {{584, 840}, {272, 104}},
            // 中下方左侧墙体
            {{584, 936}, {136, 88}},
            // 中下方较低的墙体
            {{712, 1000}, {232, 88}},
            // 中下方内侧竖墙
            {{936, 872}, {24, 128}},
            // 两个雕像后面的横墙
            {{960, 872}, {376, 88}},
            // ===== 下半部分右侧 =====
            // 右下大块区域的上部
            {{1480, 712}, {568, 168}},
            // 右下大块区域的左部
            {{1480, 880}, {304, 272}},
            // 右下门所在的横墙，暂按关闭处理
            {{1784, 872}, {264, 88}},
        };
    }

private:
    Zepplin::Graphics::Texture mapTexture;
    // 行走动画
    std::array<Zepplin::Animation::AnimationClip, 4> walkClips_;
    Zepplin::Animator animator_;
    std::size_t facing_ = 2; // Rows: up, left, down, right.
    bool moving_ = false;

protected:
    void onRender(float dt, Zepplin::Graphics::Renderer &renderer) override
    {
        renderer.clear(color);
        renderer.beginCamera2D(camera, {getWindowSize()});
        renderer.drawTexture(
            mapTexture,
            {mapPos,
             mapTexture.getSize()});

        // Idle uses column 0; walking queries the engine Animator.
        Zepplin::Rect source{{0, facing_ * 64.0f}, {64, 64}};
        if (moving_)
        {
            if (const auto *frame = animator_.currentFrame())
                source = frame->source;
        }
        renderer.drawTexture(
            walkClips_[facing_].texture, source,
            Player);
        if (showColliders_)
        {
            renderer.drawRect(PlayerBounds, {0, 255, 0, 255});

            for (const auto &collider : mapColliders)
                renderer.drawRect(collider, {255, 80, 80, 255});
        }
        renderer.endCamera2D();

        renderer.present();
    }

    void onUpdate(float dt) override
    {
        using namespace Zepplin;
        const auto previousPosition = Player.position;
        // 游戏开场放大动画
        if (camera.getZoom() < 1.5f)
        {
            camera.setZoom(
                std::min(camera.getZoom() + 0.2f * dt, 1.5f));
        }
        playerSpeed = 150;
        float dx = 0.0f;
        float dy = 0.0f;
        if (Input::isKeyDown(Input::Key::LeftShift))
            playerSpeed = 250;
        // DEBUG
        if (Input::isKeyPressed(Input::Key::F1))
            showColliders_ = !showColliders_;
        // 控制角色移动
        if (Input::isKeyDown(Input::Key::A))
            dx -= playerSpeed * dt;

        if (Input::isKeyDown(Input::Key::D))
            dx += playerSpeed * dt;

        if (Input::isKeyDown(Input::Key::W))
            dy -= playerSpeed * dt;

        if (Input::isKeyDown(Input::Key::S))
            dy += playerSpeed * dt;

        if (camera.getZoom() >= 1.5f)
        {
            // 先定义 hitsWall
            auto hitsWall = [&](const Zepplin::Rect &candidate) -> bool
            {
                for (const auto &collider : mapColliders)
                {
                    if (Zepplin::Collision::intersects(candidate, collider))
                        return true;
                }

                return false;
            };

            // 再使用 hitsWall

            PlayerBounds.position.y = Player.position.y + 32;
            PlayerBounds.position.x += dx;

            if (!hitsWall(PlayerBounds))
            {
                Player.position.x = PlayerBounds.position.x;
            }
            else
            {
                PlayerBounds.position.x -= dx;
            }

            PlayerBounds.position.y += dy;

            if (!hitsWall(PlayerBounds))
            {
                Player.position.y = PlayerBounds.position.y - 32;
            }
            else
            {
                PlayerBounds.position.y -= dy;
            }
        }

        // 限制角色移动返回，应为地图尺寸内
        const bool moved = Player.position != previousPosition;
        std::size_t nextFacing = facing_;
        // 更新角色的朝向
        if (dy < 0)
            nextFacing = 0;
        else if (dy > 0)
            nextFacing = 2;
        else if (dx < 0)
            nextFacing = 1;
        else if (dx > 0)
            nextFacing = 3;
        if (nextFacing != facing_)
        {
            facing_ = nextFacing;
            animator_.play(walkClips_[facing_], PlaybackMode::Loop);
        }
        if (moved)
        {
            if (!moving_)
                animator_.resume();
            animator_.setSpeed(playerSpeed > 150 ? 1.65f : 1.0f);
            animator_.update(dt);
        }
        else
            animator_.pause();
        moving_ = moved;

        Player.position.x = std::clamp(Player.position.x, 0.0f, 2048.0f - 64);
        Player.position.y = std::clamp(Player.position.y, 0.0f, 1280.0f - 64);
        // 将摄像机限制在角色材质居中
        camera.setPosition(Player.center());

        camera.applyBounds(getWindowSize());
    }

private:
    bool isIntersects = false;
    std::vector<Zepplin::Rect> mapColliders;
    Zepplin::Rect Player{
        {992.0f, 656.0f},
        {64.0f, 64.0f}};
    Zepplin::Rect PlayerBounds{
        {992.0f, 656.0f},
        {64.0f, 32.0f}};
    Zepplin::Vec2 mapPos = {0, 0};
    Zepplin::Vec2 cameraPos{992, 608};
    Zepplin::Camera2D camera{cameraPos, 1.0f};
    Zepplin::Color color{0, 0, 0, 0};
    bool left = false;
    bool right = false;
    bool top = false;
    bool bottom = false;
    float playerSpeed = 150;
    bool showColliders_ = false;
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
