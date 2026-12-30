#include <Zepplin/Math/Rect.hpp>
#include <Zepplin/Math/Vec2.hpp>
#include <Zepplin/Animation/Animator.hpp>
#include <Zepplin/Graphics/Renderer.hpp>
#include <array>
#include <Zepplin/Input/Input.hpp>
#include <Zepplin/Graphics/Texture.hpp>
#include <Zepplin/Input/Input.hpp>
#include <Zepplin/Collision/Collision.hpp>
class Player
{
public:
    Player(Zepplin::Vec2 spawnPosition) : position_(spawnPosition)
    {
        // 初始化动画
        for (std::size_t direction = 0; direction < walkClips_.size(); ++direction)
        {
            auto &clip = walkClips_[direction];
            clip.texture.load("assets/textures/girl-animation/walk.png");
            for (int frame = 1; frame <= 8; ++frame)
                clip.frames.push_back({{{frame * 64.0f, direction * 64.0f}, {64, 64}}, 0.125f});
        }
        animator_.play(walkClips_[static_cast<std::size_t>(facing_)], PlaybackMode::Loop);
        animator_.pause();
    }
    Zepplin::Vec2 getPosition() const
    {
        return position_;
    };
    void setPosition(Zepplin::Vec2 pos)
    {
        position_ = pos;
    };
    Zepplin::Rect getBounds() const
    {
        return localBounds_;
    };
    float getSpeed() const
    {
        return running_ ? runSpeed_ : walkSpeed_;
    };
    Zepplin::Vec2 getSize() const
    {
        return size_;
    };

    void render(Zepplin::Graphics::Renderer &renderer)
    {
        Zepplin::Rect source{{0, static_cast<float>(facing_) * 64.0f}, {64, 64}};
        // 只有行走时取当前帧，否则默认 index = 0
        if (moving_)
        {
            if (const auto *frame = animator_.currentFrame())
                source = frame->source;
        }
        renderer.drawTexture(
            walkClips_[static_cast<float>(facing_)].texture, source,
            {position_, size_});
    }
    void update(float dt, const std::vector<Zepplin::Rect> &walls)
    {
        const auto previousPosition = position_;
        if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::LeftShift))
        {
            running_ = true;
        }
        else
        {
            running_ = false;
        }
        float dx = 0.0f;
        float dy = 0.0f;

        // 控制角色移动
        if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::A))
            dx -= getSpeed() * dt;

        if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::D))
            dx += getSpeed() * dt;

        if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::W))
            dy -= getSpeed() * dt;

        if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::S))
            dy += getSpeed() * dt;

        auto hitsWall = [&](const Zepplin::Rect &candidate) -> bool
        {
            for (const auto &collider : walls)
            {
                if (Zepplin::Collision::intersects(candidate, collider))
                    return true;
            }

            return false;
        };
        // 碰撞箱检测是否撞墙，为真则回退
        localBounds_.position.y = position_.y + 32;
        localBounds_.position.x += dx;
        if (!hitsWall(localBounds_))
        {
            position_.x = localBounds_.position.x;
        }
        else
        {
            localBounds_.position.x -= dx;
        }
        localBounds_.position.y += dy;
        if (!hitsWall(localBounds_))
        {
            position_.y = localBounds_.position.y - 32;
        }
        else
        {
            localBounds_.position.y -= dy;
        }

        // 是否移动
        const bool moved = position_ != previousPosition;
        Facing nextFacing = facing_;
        if (dy < 0)
            nextFacing = Facing::Up;
        else if (dy > 0)
            nextFacing = Facing::Down;
        else if (dx < 0)
            nextFacing = Facing::Left;
        else if (dx > 0)
            nextFacing = Facing::Right;
        // 更新角色的朝向

        if (nextFacing != facing_)
        {
            facing_ = nextFacing;
            animator_.play(walkClips_[static_cast<std::size_t>(facing_)], PlaybackMode::Loop);
        }
        // 播放移动动画
        if (moved)
        {
            if (!moving_)
                animator_.resume();
            animator_.setSpeed(getSpeed() > 150 ? 1.65f : 1.0f);
            animator_.update(dt);
        }
        else
            animator_.pause();
        moving_ = moved; // 保存状态，供下一帧判断
        position_.x = std::clamp(position_.x, 0.0f, 2048.0f - 64);
        position_.y = std::clamp(position_.y, 0.0f, 1280.0f - 64);
    }
    void render(Zepplin::Graphics::Renderer &renderer) const {}

private:
    enum class Facing
    {
        Up,
        Left,
        Down,
        Right
    };
    Zepplin::Vec2 position_;
    Zepplin::Vec2 size_{64.0f, 64.0f};
    Zepplin::Rect localBounds_{
        position_,
        {64.0f, 32.0f}};
    Facing facing_ = Facing::Down;
    float walkSpeed_ = 150.0f;
    float runSpeed_ = 200.0f;
    std::array<Zepplin::Animation::AnimationClip, 4> walkClips_;
    Zepplin::Animator animator_;
    bool moving_ = false;
    bool running_ = false;
};