#pragma once
#include <memory>
#include <span>
#include <Zepplin/Core/Export.hpp>
#include <Zepplin/Math/Color.hpp>
#include <Zepplin/Math/Rect.hpp>
#include <Zepplin/Math/Circle.hpp>
#include <Zepplin/Math/Vec2.hpp>
#include <Zepplin/Graphics/Texture.hpp>
#include <Zepplin/Camera2D/Camera2D.hpp>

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
        // 按顺序连接顶点；多边形轮廓会自动闭合。
        void drawPolyline(std::span<const Vec2> points, Color color);
        void drawPolygon(std::span<const Vec2> points, Color color);
        // 必须传入凸多边形，顶点按顺时针或逆时针排列。
        void fillConvexPolygon(std::span<const Vec2> points, Color color);
        void drawTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c, Color color);
        void fillTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c, Color color);
        void fillTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c,
                          Color colorA, Color colorB, Color colorC);
        void drawRect(const Rect &rect, Color color);
        void fillRect(const Rect &rect, Color color);
        void drawCircle(const Circle &circle, Color color);
        void fillCircle(const Circle &circle, Color color);
        // 半径分别为宽度和高度的一半，而不是完整的宽高。
        void drawEllipse(const Vec2 &center, const Vec2 &radii, Color color);
        void fillEllipse(const Vec2 &center, const Vec2 &radii, Color color);

        // 将整张图像绘制到显式指定的目标矩形中。
        void drawTexture(const Texture &texture, const Rect &destination);
        // 源矩形和目标矩形均以像素为单位。
        // 源矩形无效或超出图像边界时，不执行绘制。
        void drawTexture(const Texture &texture, const Rect &source, const Rect &destination);
        void beginCamera2D(Zepplin::Camera2D &camera, Vec2 viewportSize);
        void endCamera2D();

    private:
        friend class Texture;

        class Impl;
        std::unique_ptr<Impl> m_impl;
    };
}
