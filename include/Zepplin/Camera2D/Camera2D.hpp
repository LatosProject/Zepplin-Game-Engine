#pragma once
#include <Zepplin/Core/Export.hpp>
#include <Zepplin/Math/Vec2.hpp>
#include <Zepplin/Math/Rect.hpp>
namespace Zepplin
{
    class ZEPPLIN_API Camera2D
    {
    public:
        Camera2D(Vec2 position, float zoom);
        float getX() const;
        float getY() const;
        void setZoom(float zoom);
        float getZoom() const;
        void setBound(Rect bounds);
        Vec2 worldToScreen(Vec2 world, Vec2 viewportSize) const;
        Vec2 screenToWorld(Vec2 screen, Vec2 viewportSize) const;
        bool getBoundsEnabled() const;
        void setBoundsEnabled(bool enabled);
        // 约束摄像机坐标
        void applyBounds(Vec2 viewportSize);
        void setPosition(Vec2 position);

    private:
        Vec2 position;
        float zoom;
        bool boundsEnabled;
        Rect bounds;
    };

}