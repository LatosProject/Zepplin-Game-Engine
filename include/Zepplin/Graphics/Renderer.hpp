#pragma once
#include <memory>
#include <Zepplin/Core/Export.hpp>
namespace Zepplin::Graphics
{
    class ZEPPLIN_API Renderer
    {
    public:
        Renderer();
        ~Renderer();
        // 禁止复制
        Renderer(const Renderer &);
        Renderer &operator=(const Renderer &) = delete;
        // 允许移动
        Renderer(Renderer &&) noexcept;
        Renderer &operator=(Renderer &&) noexcept = delete;

        void render();

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };
}