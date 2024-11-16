
#include "..\src\ExecutorImpl.hpp"
#include "..\core\PoseHandler.hpp"
#include <functional>
#include "ActionGroup.hpp"
namespace adas {
    
    class MoveCommand final
    {
    public:
        /*void operator()(PoseHandler& poseHandler) const noexcept
        {
            if (poseHandler.IsFast()) {
                if (poseHandler.IsReverse()){
                    poseHandler.Backward();
                }else{
                    poseHandler.Forward();
                }
            }
            if (poseHandler.IsReverse()){
                poseHandler.Backward();
            }else{
                poseHandler.Forward();
            }
        }*/
        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;
            //倒车状态 不是倒车状态
            const auto action = poseHandler.IsReverse()?
                ActionType::BACKWARD_1_STEP_ACTION:
                ActionType::FORWARD_1_STEP_ACTION;
            //如果加速额外执行一次action
            //所以要额外将action加到actiongroup
            if(poseHandler.IsFast()){
                actionGroup.PushAction(action);
            }
            //无论是否加速，这一个action是必须要加入到actionGroup中去执行
            actionGroup.PushAction(action);
            return actionGroup;
        }
    };
    class TurnLeftCommand final
    {
    public:
        /*void operator()(PoseHandler& poseHandler) const noexcept
        {
            if (poseHandler.IsFast()) {
                if (poseHandler.IsReverse()){
                    poseHandler.Backward();
                }else{
                    poseHandler.Forward();
                }
            }
            if (poseHandler.IsReverse()){
                poseHandler.TurnRight();
            }else{
                poseHandler.TurnLeft();
            }
        }*/
        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;
            //倒车状态 不是倒车状态
            const auto action = poseHandler.IsReverse()?
                ActionType::BACKWARD_1_STEP_ACTION:
                ActionType::FORWARD_1_STEP_ACTION;
            const auto action2 = poseHandler.IsReverse()?
                ActionType::TURNRIGHT_ACTION:
                ActionType::TURNLEFT_ACTION;
            //如果加速额外执行一次action
            //所以要额外将action加到actiongroup
            if(poseHandler.IsFast()){
                actionGroup.PushAction(action);
            }
            //无论是否加速，这一个action是必须要加入到actionGroup中去执行
            actionGroup.PushAction(action2);
            return actionGroup;
        }
    };
    class TurnRightCommand final
    {
    public:
        /*void operator()(PoseHandler& poseHandler) const noexcept
        {
           if (poseHandler.IsFast()) {
                if (poseHandler.IsReverse()){
                    poseHandler.Backward();
                }else{
                    poseHandler.Forward();
                }
            }
            if (poseHandler.IsReverse()){
                poseHandler.TurnLeft();

            }else{
                poseHandler.TurnRight();
            }
        }*/
       ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;
            //倒车状态 不是倒车状态
            const auto action = poseHandler.IsReverse()?
                ActionType::BACKWARD_1_STEP_ACTION:
                ActionType::FORWARD_1_STEP_ACTION;
            const auto action2 = poseHandler.IsReverse()?
                ActionType::TURNLEFT_ACTION:
                ActionType::TURNRIGHT_ACTION;
            //如果加速额外执行一次action
            //所以要额外将action加到actiongroup
            if(poseHandler.IsFast()){
                actionGroup.PushAction(action);
            }
            //无论是否加速，这一个action是必须要加入到actionGroup中去执行
            actionGroup.PushAction(action2);
            return actionGroup;
        }
    };
    class FastCommand final
    {
    public:
        /*void operator()(PoseHandler& poseHandler) const noexcept
        {
            poseHandler.Fast();
        }*/
        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;
            const auto action = ActionType::BE_FAST_ACTION;
            actionGroup.PushAction(action);
            return actionGroup;
        }
    };
    class ReverseCommand final{
    public:
        /*void operator()(PoseHandler& poseHandler) const noexcept
        {
            poseHandler.Reverse();
        }*/
        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;
            const auto action = ActionType::BE_REVERSE_ACTION;
            actionGroup.PushAction(action);
            return actionGroup;
        }
    };
    class TurnRoundCommand final
    {
    public:
        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            //如果是倒车状态
            if(poseHandler.IsReverse()){
                return ActionGroup();//倒车状态下什么都不做
            }
            else{
                if(poseHandler.IsFast()){
                    return ActionGroup({
                        ActionType::FORWARD_1_STEP_ACTION,
                        ActionType::TURNLEFT_ACTION,
                        ActionType::FORWARD_1_STEP_ACTION,
                        ActionType::TURNLEFT_ACTION,
                    });
                }
                else{
                    return ActionGroup({
                        
                        ActionType::TURNLEFT_ACTION,
                        ActionType::FORWARD_1_STEP_ACTION,
                        ActionType::TURNLEFT_ACTION,
                    });
                }
            }
        }
    };
    
}