#pragma once
#include <memory>
#include <Zepplin/Core/Export.hpp>
#include <Zepplin/Math/Color.hpp>
#include <Zepplin/Math/Rect.hpp>
#include <Zepplin/Math/Circle.hpp>
#include <Zepplin/Math/Vec2.hpp>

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
        void drawLine(const Vec2 &from, const Vec2 &to, Color color);
        void drawRect(const Rect &rect, Color color);
        void fillRect(const Rect &rect, Color color);
        void drawCircle(const Circle &circle, Color color);
        void fillCircle(const Circle &circle, Color color);

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };
}
