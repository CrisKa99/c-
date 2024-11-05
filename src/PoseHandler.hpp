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
    public:
        PoseHandler(const Pose& pose) noexcept;
        PoseHandler(const PoseHandler&) = delete;
        PoseHandler& operator=(const PoseHandler&) = delete;

        void Move(void) noexcept;
        void TurnLeft(void) noexcept;
        void TurnRight(void) noexcept;
        void Fast(void) noexcept; 
        bool IsFast(void) const noexcept;
        Pose Query(void) const noexcept;

    };
    
}