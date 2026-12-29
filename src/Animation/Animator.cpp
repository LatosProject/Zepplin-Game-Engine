#include "Zepplin/Animation/AnimationClip.hpp"
#include "Zepplin/Animation/Animator.hpp"
namespace Zepplin
{
    void Animator::play(const Animation::AnimationClip &clip,
                        PlaybackMode mode)
    {
        frameIndex_ = 0;
        playing_ = true;
        elapsed_ = 0.0f;
        finished_ = false;
        clip_ = &clip;
        mode_ = mode;
    }

    void Animator::update(float dt)
    {

        if (!playing_ || !clip_ || clip_->frames.empty())
        {
            return;
        }
        elapsed_ += dt * speed_;
        // 当前帧播放完毕
        while (elapsed_ >= clip_->frames[frameIndex_].duration)
        {

            // 如果当前播放超出了当前帧时长，则减去当前帧时长
            elapsed_ -= clip_->frames[frameIndex_].duration;

            // 还有下一帧，就切换下一帧
            if (frameIndex_ + 1 < clip_->frames.size())
            {
                ++frameIndex_;
            }
            // 如果超出了动画帧总数，如果是循环模式，则回到开头
            else if (mode_ == PlaybackMode::Loop)
            {
                frameIndex_ = 0;
            }
            // 如果没有下一帧，结束
            else
            {
                elapsed_ = 0;
                finished_ = true;
                playing_ = false;
                break;
            }
        }
    }

    void Animator::pause()
    {
        playing_ = false;
    }
    void Animator::resume()
    {
        // 没播放完就恢复
        if (clip_ && !clip_->frames.empty() && !finished_)
        {
            playing_ = true;
        }
    }

    void Animator::stop()
    {
        playing_ = false;
        elapsed_ = 0.0f;
        frameIndex_ = 0;
        finished_ = true;
    }

    void Animator::setSpeed(float speed)
    {
        speed_ = speed;
    }

    const Animation::AnimationFrame *Animator::currentFrame() const
    {
        if (!clip_ || frameIndex_ >= clip_->frames.size())
        {
            return nullptr;
        }
        return &clip_->frames[frameIndex_];
    }
    bool Animator::isFinished() const
    {
        return finished_;
    }
}
