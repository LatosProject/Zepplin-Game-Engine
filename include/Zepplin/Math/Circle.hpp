#pragma once
#include <Zepplin/Math/Vec2.hpp>
namespace Zepplin
{
    class Circle
    {
    public:
        Vec2 position;
        float radius;

        Circle(const Vec2 &position, float radius) : position(position), radius(radius) {};
    };
}