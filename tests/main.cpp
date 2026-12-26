#include <Zepplin/Application/Application.hpp>
#include <Zepplin/Graphics/Renderer.hpp>
#include <array>
#include <cmath>
#include <exception>
#include <iostream>

class MyGame : public Zepplin::Application
{

public:
    MyGame() : Application("Zepplin - Shapes", 1280, 720) {}

protected:
    void onRender(float dt, Zepplin::Graphics::Renderer &renderer) override
    {
        using namespace Zepplin;
        renderer.clear({25, 28, 36, 255});

        renderer.fillTriangle({200, 60}, {60, 290}, {340, 290},
                              {255, 0, 0, 255}, {0, 255, 0, 255}, {0, 0, 255, 255});
        renderer.drawTriangle({200, 60}, {60, 290}, {340, 290}, {255, 255, 255, 255});
        renderer.fillTriangle({380, 80}, {360, 180}, {470, 180}, {255, 170, 60, 255});
        renderer.drawRect({{520, 70}, {180, 100}}, {80, 255, 130, 255});
        renderer.fillRect({{740, 70}, {180, 100}}, {70, 160, 255, 255});
        renderer.fillRect({{830, 110}, {180, 100}}, {255, 100, 80, 128});

        renderer.drawCircle({{570, 290}, 65}, {255, 220, 80, 255});
        renderer.fillCircle({{760, 290}, 65}, {180, 100, 255, 255});
        renderer.drawEllipse({1030, 280}, {100, 50}, {80, 220, 255, 255});
        renderer.fillEllipse({1030, 420}, {100, 50}, {255, 130, 180, 255});

        const std::array<Vec2, 5> polygon = {{{130, 400}, {220, 370}, {290, 440}, {250, 530}, {140, 520}}};
        renderer.fillConvexPolygon(polygon, {70, 190, 150, 255});
        renderer.drawPolygon(polygon, {255, 255, 255, 255});
        const std::array<Vec2, 4> line = {{{360, 480}, {420, 400}, {480, 490}, {540, 430}}};
        renderer.drawPolyline(line, {255, 180, 80, 255});
        renderer.drawPoints(line, {255, 255, 255, 255});
        renderer.drawLine({60, 580}, {1200, 580}, {140, 150, 170, 255});
        renderer.drawPoint({80, 600}, {255, 255, 255, 255});

        m_time += dt;
        renderer.fillCircle({{640 + 250 * std::sin(m_time), 640}, 20}, {255, 220, 100, 255});
        renderer.present();
    }

private:
    float m_time = 0;
};

int main()
{
    try
    {
        MyGame game;
        game.run();
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
