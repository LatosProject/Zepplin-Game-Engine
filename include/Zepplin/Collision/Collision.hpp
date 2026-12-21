#pragma once
#include <Zepplin/Math/Rect.hpp>
#include <Zepplin/Math/Circle.hpp>
#include <Zepplin/Core/Export.hpp>
namespace Zepplin::Collision
{
    ZEPPLIN_API bool intersects(const Circle &circle, const Rect &rect);
    ZEPPLIN_API bool intersects(const Rect &a, const Rect &b);
    ZEPPLIN_API bool contains(const Rect &a, const Rect &b);
    ZEPPLIN_API bool intersects(const Circle &a, const Circle &b);
    ZEPPLIN_API bool contains(const Circle &circle, const Vec2 &point);
    ZEPPLIN_API bool contains(const Circle &a, const Circle &b);
}