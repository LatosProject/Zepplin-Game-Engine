#include <Zepplin/Collision/Collision.hpp>
#include <algorithm>
namespace Zepplin::Collision
{
    /* 是否重叠 */
    ZEPPLIN_API bool intersects(const Circle &circle, const Rect &rect)
    {
        float closestX = std::clamp(circle.position.x, rect.left(), rect.right());
        float closestY = std::clamp(circle.position.y, rect.top(), rect.bottom());
        float dx = closestX - circle.position.x;
        float dy = closestY - circle.position.y;
        float distanceSquared = dx * dx + dy * dy;
        return distanceSquared <= circle.radius * circle.radius;
    }
}