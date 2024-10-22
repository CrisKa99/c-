#include "ExecutorImpl.hpp"
#include <new>

namespace adas{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept :pose(pose) ,isFast(false){}

    Pose ExecutorImpl::Query(void) const noexcept{
        return pose;
    }
    Executor *Executor::NewExecutor(const Pose &pose) noexcept{
        //std::nothrow 是c++标准库中的一个常量，用于指示在分配内存时不抛出任何异常
        return new(std::nothrow) ExecutorImpl(pose);
    }
    void ExecutorImpl::Execute(const std::string &commands) noexcept{
        //遍历commands里面的每个指令cmd
        for(const auto cmd : commands)
        {
            //如果是M指令
            if (cmd == 'M')
            {
                Move();

            }
            else if (cmd == 'L') {
                if (pose.heading == 'E')           { pose.heading = 'N';}
                else if (pose.heading == 'N')      { pose.heading = 'W';}
                else if (pose.heading == 'W')      { pose.heading = 'S';}
                else if (pose.heading == 'S')      { pose.heading = 'E';}
            }
            else if (cmd == 'R') {
                if (pose.heading == 'E')           { pose.heading = 'S';}
                else if (pose.heading == 'S')      { pose.heading = 'W';}
                else if (pose.heading == 'W')      { pose.heading = 'N';}
                else if (pose.heading == 'N')      { pose.heading = 'E';}
            }
        }
    }
    void ExecutorImpl::Move() noexcept
    {
        if(pose.heading == 'E'){
            ++pose.x;
        }else if(pose.heading == 'W'){
            --pose.x;
        }else if(pose.heading == 'N'){
            ++pose.y;
        }else if(pose.heading == 'S'){
            --pose.y;
        }
    }
    void ExecutorImpl::TurnLeft() noexcept{
        if (pose.heading == 'E'){
            pose.heading = 'N';
        }else if (pose.heading == 'N'){
            pose.heading = 'W';
        }else if (pose.heading == 'W'){ 
            pose.heading = 'S';
        }else if (pose.heading == 'S'){ 
            pose.heading = 'E';
        }
    }
    void ExecutorImpl::TurnRight(void) noexcept{
        if (pose.heading == 'E'){ 
            pose.heading = 'S';
        }else if (pose.heading == 'S'){ 
            pose.heading = 'W';
        }else if (pose.heading == 'W'){ 
            pose.heading = 'N';
        }else if (pose.heading == 'N'){
            pose.heading = 'E';
        }
    }
}

