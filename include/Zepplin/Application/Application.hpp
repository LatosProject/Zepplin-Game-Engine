
#pragma once
#include <Zepplin/Core/Export.hpp>
#include <Zepplin/Graphics/Renderer.hpp>
namespace Zepplin
{
    class ZEPPLIN_API Application
    {
    public:
        Application(const char *title, int width, int height);
        virtual ~Application() = default;
        void run();
        int getWindowWidth();
        int getWindowHeight();
        Vec2 getWindowSize() const;

    private:
        void update(float dt);
        void render();
        const char *title;
        int width;
        int height;
        std::unique_ptr<Graphics::Renderer> m_Renderer;

    protected:
        virtual void onUpdate(float dt);
        virtual void onRender(float dt, Graphics::Renderer &renderer);

    protected:
        Graphics::Renderer &getRenderer(Graphics::Renderer &renderer)
        {
            return *m_Renderer;
        }
    };

}