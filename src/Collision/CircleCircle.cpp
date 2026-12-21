
#include <Zepplin/Collision/Collision.hpp>
namespace Zepplin::Collision
{
    ZEPPLIN_API bool intersects(const Circle &a, const Circle &b)
    {
        float dx = a.position.x - b.position.x;
        float dy = a.position.y - b.position.y;
        float distanceSquared = dx * dx + dy * dy;
        float radiusSum = a.radius + b.radius;
        return distanceSquared <= radiusSum * radiusSum;
    }
    ZEPPLIN_API bool contains(const Circle &circle, const Vec2 &point)
    {
        float dx = point.x - circle.position.x;
        float dy = point.y - circle.position.y;

        float distanceSquared = dx * dx + dy * dy;
        return distanceSquared <= circle.radius * circle.radius;
    }
    ZEPPLIN_API bool contains(const Circle &a, const Circle &b)
    {
        float dx = a.position.x - b.position.x;
        float dy = a.position.y - b.position.y;

        float distanceSquared = dx * dx + dy * dy;
        float radiusDiff = a.radius - b.radius;
        return distanceSquared <= radiusDiff * radiusDiff && radiusDiff >= 0;
    };
}