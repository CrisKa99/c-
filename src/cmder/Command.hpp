
#include "..\src\ExecutorImpl.hpp"
#include "..\core\PoseHandler.hpp"
#include <functional>
//#include "ActionGroup.hpp"
#include "CmderOrchestrator.hpp"

namespace adas {
    
    class MoveCommand final
    {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            /*ActionGroup actionGroup;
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
        }*/
            return orchestrator.Move(poseHandler);
        }
    };
    class TurnLeftCommand final
    {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            return orchestrator.TurnLeft(poseHandler);
        }
    };
    class TurnRightCommand final
    {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            return orchestrator.TurnRight(poseHandler);
        }
    };
    class FastCommand final
    {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            ActionGroup actionGroup;
            const auto action = ActionType::BE_FAST_ACTION;
            actionGroup.PushAction(action);
            return actionGroup;
        }
    };
    class ReverseCommand final{
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            ActionGroup actionGroup;
            const auto action = ActionType::BE_REVERSE_ACTION;
            actionGroup.PushAction(action);
            return actionGroup;
        }
    };
    class TurnRoundCommand final
    {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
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