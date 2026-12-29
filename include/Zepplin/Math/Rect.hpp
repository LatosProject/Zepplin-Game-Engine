#pragma once
#include <Zepplin/Math/Vec2.hpp>
namespace Zepplin
{
    class Rect
    {
    public:
        Vec2 position;
        Vec2 size;

        Rect(const Vec2 &position, const Vec2 &size) : position(position), size(size) {};
        float left() const
        {
            return position.x;
        }
        float right() const
        {
            return position.x + size.x;
        }
        float bottom() const
        {
            return position.y + size.y;
        }
        float top() const
        {
            return position.y;
        }
        Vec2 center() const
        {
            return {
                position.x + size.x / 2.0f,
                position.y + size.y / 2.0f};
        }
    };
}