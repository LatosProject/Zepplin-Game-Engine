#include <Zepplin/Camera2D/Camera2D.hpp>
#include <algorithm>
#include <iostream>
namespace Zepplin
{
    Camera2D::Camera2D(Vec2 position, float zoom)
        : position(position), zoom(1.0f), boundsEnabled(false), bounds({0, 0}, {0, 0})
    {
        setZoom(zoom);
    }

    Vec2 Camera2D::worldToScreen(Vec2 world, Vec2 viewportSize) const
    {
        Vec2 screenPos{0, 0};
        screenPos.x = (world.x - position.x) * zoom + viewportSize.x / 2.0f;
        screenPos.y = (world.y - position.y) * zoom + viewportSize.y / 2.0f;
        return screenPos;
    }

    Vec2 Camera2D::screenToWorld(Vec2 screen, Vec2 viewportSize) const
    {
        Vec2 worldPos{0, 0};
        worldPos.x = (screen.x - viewportSize.x / 2.0f) / zoom + position.x;
        worldPos.y = (screen.y - viewportSize.y / 2.0f) / zoom + position.y;
        return worldPos;
    }

    void Camera2D::setZoom(float zoom)
    {
        Camera2D::zoom = zoom;
    }
    float Camera2D::getZoom() const
    {
        return zoom;
    }
    void Camera2D::setBoundsEnabled(bool enabled)
    {
        boundsEnabled = enabled;
    }
    bool Camera2D::getBoundsEnabled() const
    {
        return boundsEnabled;
    }
    void Camera2D::setBound(Rect bounds)
    {
        Camera2D::bounds = bounds;
    }
    float Camera2D::getX() const
    {
        return position.x;
    }

    float Camera2D::getY() const
    {
        return position.y;
    }

    void Camera2D::applyBounds(Vec2 viewportSize)
    {
        if (!boundsEnabled)
            return;

        // 前提：zoom > 0；视口尺寸为正；地图尺寸非负。
        // 所有输入都应为有限数值。
        float halfWidth = viewportSize.x / (2.0f * zoom);
        float halfHeight = viewportSize.y / (2.0f * zoom);

        float left = bounds.position.x;
        float top = bounds.position.y;

        if (halfWidth >= bounds.size.x / 2.0f)
            position.x = left + bounds.size.x / 2.0f;
        else
            position.x = std::clamp(
                position.x,
                left + halfWidth,
                left + bounds.size.x - halfWidth);

        if (halfHeight >= bounds.size.y / 2.0f)
            position.y = top + bounds.size.y / 2.0f;
        else
            position.y = std::clamp(
                position.y,
                top + halfHeight,
                top + bounds.size.y - halfHeight);
    }
    void Camera2D::setPosition(Vec2 position)
    {
        Camera2D::position = position;
    }
}