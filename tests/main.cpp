#include <Zepplin/Application/Application.hpp>
#include <Zepplin/Input/Input.hpp>
#include <Zepplin/Input/Key.hpp>
#include <iostream>
class MyGame : public Zepplin::Application
{
public:
    MyGame()
        : Application("My Game", 1280, 720)
    {
    }

protected:
    void onUpdate(float dt) override
    {
        if (Zepplin::Input::isKeyDown(Zepplin::Input::Key::W))
        {
            std::cout << "KeyDown" << '\n';
        }
    }
};

int main()
{
    MyGame game;
    game.run();

    return 0;
}
