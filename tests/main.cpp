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
#include <Zepplin/Camera2D/Camera2D.hpp>
#include <vector>
class MyGame : public Zepplin::Application
{

public:
    MyGame(bool smoke = false) : Application("Girl animation - WASD move, Shift run", 1920, 1080), smoke_(smoke)
    {
        mapTexture.load("assets/textures/tiny-dungeon/map.png");
        for (std::size_t direction = 0; direction < walkClips_.size(); ++direction)
        {
            auto& clip = walkClips_[direction];
            clip.texture.load("assets/textures/girl-animation/walk.png");
            for (int frame = 1; frame <= 8; ++frame)
                clip.frames.push_back({{{frame * 64.0f, direction * 64.0f}, {64, 64}}, 0.125f});
        }
        animator_.play(walkClips_[facing_], PlaybackMode::Loop);
        animator_.pause();
        if (smoke_) checkAnimation();
        camera.setBoundsEnabled(true);
        camera.setBound({{0.0f, 0.0f},
                         {mapTexture.width(),
                          mapTexture.height()}});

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
    std::array<Zepplin::Animation::AnimationClip, 4> walkClips_;
    Zepplin::Animator animator_;
    std::size_t facing_ = 2; // Rows: up, left, down, right.
    bool moving_ = false;
    bool smoke_ = false;
    unsigned smokeFrame_ = 0;
    unsigned drawCount_ = 0;

    void checkAnimation()
    {
        auto& clip = walkClips_[facing_];
        auto expect = [&](std::size_t frame) {
            if (animator_.currentFrame() != &clip.frames[frame])
                throw std::runtime_error("Animation frame assertion failed");
        };
        animator_.play(clip, PlaybackMode::Loop); expect(0);
        animator_.update(0.0625f); expect(0);
        animator_.update(0.0625f); expect(1);
        animator_.pause(); animator_.update(1.0f); expect(1);
        animator_.resume(); animator_.update(0.125f); expect(2);
        animator_.update(0.75f); expect(0);
        animator_.play(clip, PlaybackMode::Once); animator_.update(1.0f); expect(7);
        if (!animator_.isFinished()) throw std::runtime_error("Once did not finish");
        animator_.stop(); expect(0);
        animator_.update(1.0f); expect(0);
        animator_.play(clip, PlaybackMode::Loop);
        animator_.setSpeed(2.0f); animator_.update(0.0625f); expect(1);
        animator_.setSpeed(1.0f);
        animator_.play(clip, PlaybackMode::Loop); animator_.pause();
        std::cout << "PASS: timing, pause/resume, loop, once, stop, speed.\n";
    }

protected:
    void onRender(float dt, Zepplin::Graphics::Renderer &renderer) override
    {
        renderer.clear(color);
        // 将游戏玩家在 map 里的位置转换为在屏幕上的位置
        auto playerScreenPos = camera.worldToScreen(PlayerBounds.position, {static_cast<float>(getWindowWidth()),
                                                                            static_cast<float>(getWindowHeight())});

        renderer.drawTexture(
            mapTexture,
            {mapScreenPos,
             {mapTexture.width() * camera.getZoom(),
              mapTexture.height() *
                  camera.getZoom()}});

        // Idle uses column 0; walking queries the engine Animator.
        Zepplin::Rect source{{0, facing_ * 64.0f}, {64, 64}};
        if (moving_)
        {
            if (const auto* frame = animator_.currentFrame()) source = frame->source;
        }
        renderer.drawTexture(
            walkClips_[facing_].texture, source,
            {playerScreenPos, {64 * camera.getZoom(), 64 * camera.getZoom()}});
        ++drawCount_;
        renderer.present();
    }
    void onUpdate(float dt) override
    {
        using namespace Zepplin;
        if (smoke_) dt = 1.0f / 60.0f;
        const auto previousPosition = PlayerBounds.position;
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
        // 控制角色移动
        if (Input::isKeyDown(Input::Key::A))
            dx -= playerSpeed * dt;

        if (Input::isKeyDown(Input::Key::D))
            dx += playerSpeed * dt;

        if (Input::isKeyDown(Input::Key::W))
            dy -= playerSpeed * dt;

        if (Input::isKeyDown(Input::Key::S))
            dy += playerSpeed * dt;

        if (smoke_)
        {
            camera.setZoom(1.5f);
            // Deterministic square followed by idle, through the same movement code.
            const unsigned phase = smokeFrame_ / 16;
            dx = (phase == 1 ? -1.0f : phase == 3 ? 1.0f : 0.0f) * playerSpeed * dt;
            dy = (phase == 0 ? -1.0f : phase == 2 ? 1.0f : 0.0f) * playerSpeed * dt;
            if (++smokeFrame_ == 80)
            {
                if (!drawCount_) throw std::runtime_error("No animation rendered");
                std::cout << "PASS: movement/idle rendering (" << drawCount_ << " draws).\n";
                SDL_Event event{};
                event.type = SDL_EVENT_QUIT;
                if (!SDL_PushEvent(&event)) throw std::runtime_error(SDL_GetError());
            }
        }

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
            auto nextBounds = PlayerBounds;
            nextBounds.position.x += dx;

            if (!hitsWall(nextBounds))
                PlayerBounds.position.x = nextBounds.position.x;

            nextBounds = PlayerBounds;
            nextBounds.position.y += dy;

            if (!hitsWall(nextBounds))
                PlayerBounds.position.y = nextBounds.position.y;
        }

        // 限制角色移动返回，应为地图尺寸内
        const bool moved = PlayerBounds.position != previousPosition;
        std::size_t nextFacing = facing_;
        if (dy < 0) nextFacing = 0;
        else if (dy > 0) nextFacing = 2;
        else if (dx < 0) nextFacing = 1;
        else if (dx > 0) nextFacing = 3;
        if (nextFacing != facing_)
        {
            facing_ = nextFacing;
            animator_.play(walkClips_[facing_], PlaybackMode::Loop);
        }
        if (moved)
        {
            if (!moving_) animator_.resume();
            animator_.setSpeed(playerSpeed > 150 ? 1.65f : 1.0f);
            animator_.update(dt);
        }
        else animator_.pause();
        moving_ = moved;

        PlayerBounds.position.x = std::clamp(PlayerBounds.position.x, 0.0f, 2048.0f - 64);
        PlayerBounds.position.y = std::clamp(PlayerBounds.position.y, 0.0f, 1280.0f - 64);
        // 将摄像机限制在角色材质居中
        camera.setPosition(PlayerBounds.center());

        camera.applyBounds({getWindowWidth(), getWindowHeight()});
        // 将摄像机在 map 里的位置转换为在屏幕上的位置
        mapScreenPos = camera.worldToScreen(mapPos, {getWindowWidth(), getWindowHeight()});
    }

private:
    bool isIntersects = false;
    std::vector<Zepplin::Rect> mapColliders;
    Zepplin::Vec2 mapScreenPos = {0, 0};
    Zepplin::Rect PlayerBounds{
        {992.0f, 656.0f},
        {64.0f, 64.0f}};
    Zepplin::Vec2 mapPos = {0, 0};
    Zepplin::Vec2 cameraPos{992, 608};
    Zepplin::Camera2D camera{cameraPos, 1.0f};
    Zepplin::Color color{0, 0, 0, 0};
    bool left = false;
    bool right = false;
    bool top = false;
    bool bottom = false;
    float playerSpeed = 150;
};

int main(int argc, char* argv[])
{
    try
    {
        bool smoke = false;
        for (int i = 1; i < argc; ++i)
        {
            if (std::string(argv[i]) == "--smoke-test") smoke = true;
            else throw std::runtime_error("Unknown argument: " + std::string(argv[i]));
        }
        if (const char* base = SDL_GetBasePath())
        {
            const auto directory = std::filesystem::path(base);
            if (std::filesystem::exists(directory / "assets/textures/girl-animation/walk.png"))
                std::filesystem::current_path(directory);
        }
        if (!std::filesystem::exists("assets/textures/girl-animation/walk.png"))
            std::filesystem::current_path(std::filesystem::path(__FILE__).parent_path().parent_path());
        MyGame game(smoke);
        game.run();
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
