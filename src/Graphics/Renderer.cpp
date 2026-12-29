#include <Zepplin/Graphics/Renderer.hpp>
#include <Zepplin/Window/Window.hpp>
#include <SDL3/SDL.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <map>
#include <numbers>
#include <stdexcept>
#include <vector>

namespace Zepplin::Graphics
{
    namespace
    {
        void check(bool success)
        {
            if (!success)
                throw std::runtime_error(SDL_GetError());
        }

        bool finite(const Vec2 &point)
        {
            return std::isfinite(point.x) && std::isfinite(point.y);
        }

        SDL_FColor tint(Color color)
        {
            return {color.r / 255.0f, color.g / 255.0f,
                    color.b / 255.0f, color.a / 255.0f};
        }

        void setColor(SDL_Renderer *renderer, Color color)
        {
            check(SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a));
        }

        // 显式转换：Vec2 与 SDL_FPoint 的内存布局不一定相同。
        std::vector<SDL_FPoint> convert(std::span<const Vec2> points,
                                       const Camera2D *camera, Vec2 viewportSize)
        {
            if (points.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - 1))
                throw std::length_error("Too many vertices");
            std::vector<SDL_FPoint> result;
            result.reserve(points.size() + 1);
            for (const auto &point : points)
            {
                if (!finite(point))
                    return {};
                const auto screenPoint = camera ? camera->worldToScreen(point, viewportSize) : point;
                result.push_back({screenPoint.x, screenPoint.y});
            }
            return result;
        }

        std::vector<Vec2> ellipsePoints(const Vec2 &center, const Vec2 &radii)
        {
            if (!finite(center) || !finite(radii) || radii.x < 0 || radii.y < 0)
                return {};
            const double count = std::ceil(std::numbers::pi * std::max(radii.x, radii.y));
            const int segments = static_cast<int>(std::clamp(count, 32.0, 4096.0));
            std::vector<Vec2> points;
            points.reserve(segments);
            for (int i = 0; i < segments; ++i)
            {
                const double angle = 2.0 * std::numbers::pi * i / segments;
                points.emplace_back(
                    static_cast<float>(center.x + radii.x * std::cos(angle)),
                    static_cast<float>(center.y + radii.y * std::sin(angle)));
            }
            return points;
        }
    }

    class Renderer::Impl
    {
    public:
        using SurfaceKey = std::weak_ptr<SDL_Surface>;
        using NativeTexture = std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)>;
        const Camera2D *camera = nullptr;
        Vec2 viewportSize{0.0f, 0.0f};
        SDL_Renderer *m_Renderer = nullptr;
        std::map<SurfaceKey, NativeTexture, std::owner_less<SurfaceKey>> textures;

        Vec2 toScreen(const Vec2 &position) const
        {
            return camera ? camera->worldToScreen(position, viewportSize) : position;
        }

        Rect toScreen(const Rect &rect) const
        {
            if (!camera)
                return rect;
            return {toScreen(rect.position), rect.size * camera->getZoom()};
        }

        SDL_Texture *getTexture(const std::shared_ptr<SDL_Surface> &surface)
        {
            // 图像重新加载或销毁后，清理其不再使用的 GPU 资源缓存。
            std::erase_if(textures, [](const auto &entry)
                          { return entry.first.expired(); });

            const SurfaceKey key = surface;
            const auto found = textures.find(key);
            if (found != textures.end())
                return found->second.get();

            NativeTexture texture(
                SDL_CreateTextureFromSurface(m_Renderer, surface.get()),
                SDL_DestroyTexture);
            check(texture != nullptr);
            check(SDL_SetTextureBlendMode(texture.get(), SDL_BLENDMODE_BLEND));
            // 像素风使用最近邻缩放，保留清晰的像素边缘。
            check(SDL_SetTextureScaleMode(texture.get(), SDL_SCALEMODE_NEAREST));

            check(SDL_SetTextureBlendMode(texture.get(), SDL_BLENDMODE_BLEND));
            return textures.emplace(key, std::move(texture)).first->second.get();
        }

        ~Impl()
        {
            // SDL_DestroyRenderer 也会销毁关联纹理，因此先释放我们管理的纹理。
            textures.clear();
            if (m_Renderer)
                SDL_DestroyRenderer(m_Renderer);
        }
    };

    Renderer::Renderer(Window &window) : m_impl(std::make_unique<Impl>())
    {
        m_impl->m_Renderer = SDL_CreateRenderer(window.getSDLWindow(), nullptr);
        check(m_impl->m_Renderer != nullptr);
        // 为基本图元和无纹理几何图形统一启用透明度混合。
        check(SDL_SetRenderDrawBlendMode(m_impl->m_Renderer, SDL_BLENDMODE_BLEND));
    }

    Renderer::~Renderer() = default;
    Renderer::Renderer(Renderer &&) noexcept = default;

    void Renderer::clear(Color color)
    {
        setColor(m_impl->m_Renderer, color);
        check(SDL_RenderClear(m_impl->m_Renderer));
    }

    void Renderer::present()
    {
        check(SDL_RenderPresent(m_impl->m_Renderer));
    }

    void Renderer::drawPoint(const Vec2 &position, Color color)
    {
        if (!finite(position))
            return;
        setColor(m_impl->m_Renderer, color);
        const auto screenPosition = m_impl->toScreen(position);
        check(SDL_RenderPoint(m_impl->m_Renderer, screenPosition.x, screenPosition.y));
    }

    void Renderer::drawPoints(std::span<const Vec2> positions, Color color)
    {
        const auto points = convert(positions, m_impl->camera, m_impl->viewportSize);
        if (points.empty())
            return;
        setColor(m_impl->m_Renderer, color);
        check(SDL_RenderPoints(m_impl->m_Renderer, points.data(), static_cast<int>(points.size())));
    }

    void Renderer::drawLine(const Vec2 &from, const Vec2 &to, Color color)
    {
        if (!finite(from) || !finite(to))
            return;
        setColor(m_impl->m_Renderer, color);
        const auto screenFrom = m_impl->toScreen(from);
        const auto screenTo = m_impl->toScreen(to);
        check(SDL_RenderLine(m_impl->m_Renderer, screenFrom.x, screenFrom.y, screenTo.x, screenTo.y));
    }

    void Renderer::drawPolyline(std::span<const Vec2> positions, Color color)
    {
        if (positions.size() < 2)
            return;
        const auto points = convert(positions, m_impl->camera, m_impl->viewportSize);
        if (points.empty())
            return;
        setColor(m_impl->m_Renderer, color);
        check(SDL_RenderLines(m_impl->m_Renderer, points.data(), static_cast<int>(points.size())));
    }

    void Renderer::drawPolygon(std::span<const Vec2> positions, Color color)
    {
        if (positions.size() < 3)
            return;
        auto points = convert(positions, m_impl->camera, m_impl->viewportSize);
        if (points.empty())
            return;
        // 顶点列表既可以不闭合，也可以在末尾重复首个顶点。
        if (points.back().x != points.front().x || points.back().y != points.front().y)
            points.push_back(points.front());
        setColor(m_impl->m_Renderer, color);
        check(SDL_RenderLines(m_impl->m_Renderer, points.data(), static_cast<int>(points.size())));
    }

    void Renderer::fillConvexPolygon(std::span<const Vec2> points, Color color)
    {
        if (points.size() > 1 && points.front() == points.back())
            points = points.first(points.size() - 1);
        if (points.size() < 3)
            return;
        if (points.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 3))
            throw std::length_error("Too many polygon vertices");
        std::vector<SDL_Vertex> vertices;
        std::vector<int> indices;
        vertices.reserve(points.size());
        indices.reserve((points.size() - 2) * 3);
        for (const auto &point : points)
        {
            if (!finite(point))
                return;
            const auto screenPoint = m_impl->toScreen(point);
            vertices.push_back({{screenPoint.x, screenPoint.y}, tint(color), {0, 0}});
        }
        for (int i = 1; i < static_cast<int>(points.size()) - 1; ++i)
        {
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back(i + 1);
        }
        check(SDL_RenderGeometry(m_impl->m_Renderer, nullptr,
                                 vertices.data(), static_cast<int>(vertices.size()),
                                 indices.data(), static_cast<int>(indices.size())));
    }

    void Renderer::drawTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c, Color color)
    {
        const std::array<Vec2, 3> points = {a, b, c};
        drawPolygon(points, color);
    }

    void Renderer::fillTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c, Color color)
    {
        fillTriangle(a, b, c, color, color, color);
    }

    void Renderer::fillTriangle(const Vec2 &a, const Vec2 &b, const Vec2 &c,
                                Color colorA, Color colorB, Color colorC)
    {
        if (!finite(a) || !finite(b) || !finite(c))
            return;
        const auto screenA = m_impl->toScreen(a);
        const auto screenB = m_impl->toScreen(b);
        const auto screenC = m_impl->toScreen(c);
        const SDL_Vertex vertices[] = {
            {{screenA.x, screenA.y}, tint(colorA), {0, 0}},
            {{screenB.x, screenB.y}, tint(colorB), {0, 0}},
            {{screenC.x, screenC.y}, tint(colorC), {0, 0}}};
        check(SDL_RenderGeometry(m_impl->m_Renderer, nullptr, vertices, 3, nullptr, 0));
    }

    void Renderer::drawRect(const Rect &rect, Color color)
    {
        if (!finite(rect.position) || !finite(rect.size) || rect.size.x < 0 || rect.size.y < 0)
            return;
        setColor(m_impl->m_Renderer, color);
        const auto screenRect = m_impl->toScreen(rect);
        const SDL_FRect destination = {screenRect.position.x, screenRect.position.y,
                                       screenRect.size.x, screenRect.size.y};
        check(SDL_RenderRect(m_impl->m_Renderer, &destination));
    }

    void Renderer::fillRect(const Rect &rect, Color color)
    {
        if (!finite(rect.position) || !finite(rect.size) || rect.size.x <= 0 || rect.size.y <= 0)
            return;
        setColor(m_impl->m_Renderer, color);
        const auto screenRect = m_impl->toScreen(rect);
        const SDL_FRect destination = {screenRect.position.x, screenRect.position.y,
                                       screenRect.size.x, screenRect.size.y};
        check(SDL_RenderFillRect(m_impl->m_Renderer, &destination));
    }

    void Renderer::drawCircle(const Circle &circle, Color color)
    {
        drawEllipse(circle.position, {circle.radius, circle.radius}, color);
    }

    void Renderer::fillCircle(const Circle &circle, Color color)
    {
        fillEllipse(circle.position, {circle.radius, circle.radius}, color);
    }

    void Renderer::drawEllipse(const Vec2 &center, const Vec2 &radii, Color color)
    {
        if (!finite(center) || !finite(radii) || radii.x < 0 || radii.y < 0)
            return;
        if (radii.x == 0 && radii.y == 0)
            return drawPoint(center, color);
        if (radii.x == 0 || radii.y == 0)
            return drawLine({center.x - radii.x, center.y - radii.y},
                            {center.x + radii.x, center.y + radii.y}, color);
        drawPolygon(ellipsePoints(center, radii), color);
    }

    void Renderer::fillEllipse(const Vec2 &center, const Vec2 &radii, Color color)
    {
        if (!finite(center) || !finite(radii) || radii.x < 0 || radii.y < 0)
            return;
        if (radii.x == 0 || radii.y == 0)
            return drawEllipse(center, radii, color);
        fillConvexPolygon(ellipsePoints(center, radii), color);
    }

    void Renderer::drawTexture(const Texture &texture, const Rect &destination)
    {
        drawTexture(texture, {{0, 0}, {static_cast<float>(texture.width()), static_cast<float>(texture.height())}}, destination);
    }

    void Renderer::drawTexture(const Texture &texture, const Rect &source, const Rect &destination)
    {
        if (!m_impl)
            throw std::runtime_error("Cannot draw with a moved-from renderer");

        const auto surface = texture.getSurface();
        if (!surface)
            throw std::runtime_error("Cannot draw an unloaded texture");

        if (!finite(destination.position) || !finite(destination.size) ||
            destination.size.x <= 0 || destination.size.y <= 0)
            return;

        if (!finite(source.position) || !finite(source.size) ||
            source.position.x < 0 || source.position.y < 0 ||
            source.size.x <= 0 || source.size.y <= 0 ||
            source.size.x > surface->w || source.size.y > surface->h ||
            source.position.x > surface->w - source.size.x ||
            source.position.y > surface->h - source.size.y)
            return;

        const auto screenDestination = m_impl->toScreen(destination);
        const SDL_FRect crop = {source.position.x, source.position.y,
                                source.size.x, source.size.y};
        const SDL_FRect rect = {screenDestination.position.x, screenDestination.position.y,
                                screenDestination.size.x, screenDestination.size.y};

        check(SDL_RenderTexture(m_impl->m_Renderer,
                                m_impl->getTexture(surface), &crop, &rect));
    }
    void Renderer::beginCamera2D(Zepplin::Camera2D &camera, Vec2 viewportSize)
    {
        m_impl->camera = &camera;
        m_impl->viewportSize = viewportSize;
    }
    void Renderer::endCamera2D()
    {
        m_impl->camera = nullptr;
    }
}
