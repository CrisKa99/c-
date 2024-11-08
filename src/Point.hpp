#pragma once
namespace adas{
    class Point final 
    {
    private:
        int x;
        int y;
    public:
        Point(const int x, const int y) noexcept;
        Point(const Point &rhs) noexcept;         //拷贝构造
        Point &operator=(const Point &) noexcept; //拷贝
        Point &operator+=(const Point &) noexcept; //移动
        Point &operator-=(const Point &) noexcept; //移动
    public:
        int GetX(void) const noexcept;
        int GetY(void) const noexcept;
    };
    
    
}