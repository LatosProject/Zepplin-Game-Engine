#include <Zepplin/Collision/Collision.hpp>
namespace Zepplin::Collision
{
    /* 是否重叠 */
    ZEPPLIN_API bool intersects(const Rect &a, const Rect &b)
    {
        return a.right() > b.left() &&
               a.left() < b.right() &&
               a.bottom() > b.top() &&
               a.top() < b.bottom();
    }
    /* 是否包含 */
    ZEPPLIN_API bool contains(const Rect &a, const Rect &b)
    {
        return a.left() <= b.left() &&
               a.right() >= b.right() &&
               a.top() <= b.top() &&
               a.bottom() >= b.bottom();
    }
}