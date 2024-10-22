#include "ExecutorImpl.hpp"
#include <new>
#include <memory>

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
                //智能指针指向MoveCommand实例，不用担心delete了
 std::unique_ptr<MoveCommand> cmder = std::make_unique<MoveCommand>();
 //*this就是ExecutorImpl实例对象，作为实参传递给DoOperate方法
 cmder->DoOperate(*this); //执行MoveCommand的DoOperate，即Move

            }
            else if (cmd == 'L') {
                std::unique_ptr<TurnLeftCommand> cmder 
 = std::make_unique<TurnLeftCommand>();
 cmder->DoOperate(*this);

            }
            else if (cmd == 'R') {
                std::unique_ptr<TurnRightCommand> cmder 
 = std::make_unique<TurnRightCommand>();
 cmder->DoOperate(*this);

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

