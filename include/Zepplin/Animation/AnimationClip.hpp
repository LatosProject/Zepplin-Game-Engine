#pragma once
#include "Zepplin/Math/Rect.hpp"
#include "Zepplin/Graphics/Texture.hpp"
namespace Zepplin
{
    class Animation
    {
    public:
        struct AnimationFrame
        {
            Rect source;
            float duration;
        };
        struct AnimationClip
        {
            Graphics::Texture texture;
            std::vector<AnimationFrame> frames;
        };

    private:
    };
}
