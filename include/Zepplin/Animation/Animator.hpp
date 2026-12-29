#pragma once
#include "Zepplin/Math/Rect.hpp"
#include <Zepplin/Core/Export.hpp>
#include "Zepplin/Graphics/Texture.hpp"
#include "Zepplin/Animation/AnimationClip.hpp"
enum class PlaybackMode
{
    Once,
    Loop
};
namespace Zepplin
{
    class ZEPPLIN_API Animator
    {
    public:
        void play(const Animation::AnimationClip &clip,
                  PlaybackMode mode = PlaybackMode::Loop);

        void update(float dt);

        void pause();
        void resume();
        void stop();

        void setSpeed(float speed);

        const Animation::AnimationFrame *currentFrame() const;
        bool isFinished() const;

    private:
        const Animation::AnimationClip *clip_ = nullptr;

        std::size_t frameIndex_ = 0;
        float elapsed_ = 0.0f;
        float speed_ = 1.0f;

        PlaybackMode mode_ = PlaybackMode::Loop;
        bool playing_ = false;
        bool finished_ = false;
    };
}
