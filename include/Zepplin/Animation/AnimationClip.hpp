#pragma once
#include <Zepplin/Math/Rect.hpp>
#include <Zepplin/Core/Export.hpp>
#include "Zepplin/Graphics/Texture.hpp"
namespace Zepplin
{
    class ZEPPLIN_API Animation
    {
    public:
        struct AnimationFrame
        {
            Rect source;
            float duration;
        };
        struct AnimationClip
        {
            // TO-DO 考虑共享贴图
            Graphics::Texture texture;
            std::vector<AnimationFrame> frames;
        };

    private:
    };
}
