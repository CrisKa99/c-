#pragma once
#include "Executor.hpp"
#include "Direction.hpp "
namespace adas{
    class PoseHandler final
    {
    private:
        Point point;
        const Direction* facing;
        bool fast{false};//是否处于快速状态
        bool reverse{false};//是否处于倒车状态
    public:
        PoseHandler(const Pose& pose) noexcept;
        PoseHandler(const PoseHandler&) = delete;
        PoseHandler& operator=(const PoseHandler&) = delete;

        //void Move(void) noexcept;
        //将原Move函数具体为Forward向前移动函数，添加Backward向后移动函数

        void Forward(void) noexcept;
        void Backward(void) noexcept;

        void TurnLeft(void) noexcept;
        void TurnRight(void) noexcept;

        void Fast(void) noexcept; 
        void Reverse(void) noexcept;

        bool IsFast(void) const noexcept;
        bool IsReverse(void) const noexcept;
        
        Pose Query(void) const noexcept;

    };
    
}