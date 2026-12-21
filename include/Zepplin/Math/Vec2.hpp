#pragma once
#include <iostream>
namespace Zepplin
{
    class Vec2
    {
    public:
        float x;
        float y;

        Vec2(float x, float y) : x(x), y(y) {}
        Vec2 operator*(const Vec2 &other) const
        {
            return {x * other.x, y * other.y};
        };
        Vec2 operator*(float scalar) const
        {
            return {x * scalar, y * scalar};
        };
        Vec2 operator+(const Vec2 &other) const
        {
            return {
                x + other.x,
                y + other.y};
        }
        Vec2 &operator+=(const Vec2 &other)
        {
            x += other.x;
            y += other.y;
            return *this;
        }
        Vec2 &operator-=(const Vec2 &other)
        {
            x -= other.x;
            y -= other.y;
            return *this;
        }
        Vec2 &operator*=(const Vec2 &other)
        {
            x *= other.x;
            y *= other.y;
            return *this;
        }
        bool operator==(const Vec2 &other) const
        {
            return x == other.x && y == other.y;
        }
        bool operator!=(const Vec2 &other) const
        {
            return x != other.x || y != other.y;
        }
        void print() const { std::cout << "(" << x << ", " << y << ")\n"; };
    };
}