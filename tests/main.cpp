#include <Zepplin/Graphics/Renderer.hpp>

#include <utility>

int main()
{
    Zepplin::Graphics::Renderer a;

    a.render();

    auto b = std::move(a);

    b.render();
    a.render();
}