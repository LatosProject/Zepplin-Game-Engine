#pragma once
#include <memory>
#include <span>
#include <Zepplin/Core/Export.hpp>
#include <Zepplin/Math/Color.hpp>
#include <Zepplin/Math/Rect.hpp>
#include <Zepplin/Math/Circle.hpp>
#include <Zepplin/Math/Vec2.hpp>
#include <Zepplin/Graphics/Texture.hpp>

namespace Zepplin
{
    class Window;
}

namespace Zepplin::Graphics
{
    class ZEPPLIN_API Renderer
    {
    public:
        explicit Renderer(Window &window);
        ~Renderer();
        // 禁止复制
        Renderer(const Renderer &) = delete;
        Renderer &operator=(const Renderer &) = delete;
        // 允许移动
        Renderer(Renderer &&) noexcept;
        Renderer &operator=(Renderer &&) noexcept = delete;

        void clear(Color color);
        void present();

        void drawPoint(const Vec2 &position, Color color);
        void drawPoints(std::span<const Vec2> positions, Color color);
        void drawLine(const Vec2 &from, const Vec2 &to, Color color);
        // Vertices are connected in order; polygon outlines close automatically.
        void drawPolyline(std::span<const Vec2> points, Color color);
        void drawPolygon(std::span<const Vec2> points, Color color);
        // Requires a convex polygon, ordered clockwise or counterclockwise.
        void fillConvexPolygon(std::span<const Vec2> points, Color color);
        void drawTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c, Color color);
        void fillTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c, Color color);
        void fillTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c,
                          Color colorA, Color colorB, Color colorC);
        void drawRect(const Rect &rect, Color color);
        void fillRect(const Rect &rect, Color color);
        void drawCircle(const Circle &circle, Color color);
        void fillCircle(const Circle &circle, Color color);
        // Radii are half-width / half-height, not full dimensions.
        void drawEllipse(const Vec2 &center, const Vec2 &radii, Color color);
        void fillEllipse(const Vec2 &center, const Vec2 &radii, Color color);

        // Draw the whole image into an explicitly specified destination rectangle.
        void drawTexture(const Texture &texture, const Rect &destination);

    private:
        friend class Texture;

        class Impl;
        std::unique_ptr<Impl> m_impl;
    };
}
