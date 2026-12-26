
#pragma once
#include <Zepplin/Core/Export.hpp>
namespace Zepplin
{
    class ZEPPLIN_API Application
    {
    public:
        Application(const char *title, int width, int height);
        virtual ~Application() = default;
        void run();

    private:
        void update(float dt);
        void render();
        const char *title;
        int width;
        int height;

    protected:
        virtual void onUpdate(float dt);
    };

}