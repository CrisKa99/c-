#include "ActionGroup.hpp"
#include "CmderFactory.hpp"
#include <vector>
#include <algorithm>

namespace adas
{
    
    class ForwardAction final{
    public:
        void operator()(PoseHandler& poseHandler) const noexcept{
            poseHandler.Forward();
        }
    };
    class BackwardAction final{
    public:
        void operator()(PoseHandler& poseHandler) const noexcept{
            poseHandler.Backward();
        }    
    };
    class TurnLeftAction final{
    public:
        void operator()(PoseHandler& poseHandler) const noexcept{
            poseHandler.TurnLeft();
        }    
    };
    class ReverseTurnLeftAction final{
    public:
        void operator()(PoseHandler& poseHandler) const noexcept{
            poseHandler.TurnRight();
        }    
    };
    class TurnRightAction final{
    public:
        void operator()(PoseHandler& poseHandler) const noexcept{
            poseHandler.TurnRight();
        }    
    };
    class ReverseTurnRightAction final{
    public:
        void operator()(PoseHandler& poseHandler) const noexcept{
            poseHandler.TurnLeft();
        }    
    };
    class BeReverseAction final{
    public:
        void operator()(PoseHandler& poseHandler) const noexcept
        {
            poseHandler.Reverse();
        }
    };
    class BeFastAction final{
    public:
        void operator()(PoseHandler& poseHandler) const noexcept
        {
            poseHandler.Fast();
        }
    };
    ActionGroup::ActionGroup(const std::list<ActionType>& actions) noexcept : actions(actions){}
    void ActionGroup::PushAction(const ActionType ActionType) noexcept{
        actions.push_back(ActionType);
    }
    void ActionGroup::DoOperate(PoseHandler& poseHandler) const noexcept{
        static std::vector<std::function<void(PoseHandler & poseHandler)>> actionVec = {
            ForwardAction(),
            BackwardAction(),
            TurnLeftAction(),
            ReverseTurnLeftAction(),
            TurnRightAction(),
            ReverseTurnRightAction(),
            BeReverseAction(),
            BeFastAction(),
        };
        std::for_each(actions.begin(),actions.end(),[&poseHandler](const ActionType actionType) mutable noexcept{
            actionVec[static_cast<uint16_t>(actionType)](poseHandler);
        });
    }
    ActionGroup& ActionGroup::operator+=(const ActionGroup& rhs) noexcept {
        // 使用insert方法将rhs中的所有动作添加到当前对象的actions列表中
        this->actions.insert(this->actions.end(), rhs.actions.begin(), rhs.actions.end());
        return *this; // 返回当前对象的引用
    }
} // namespace adas
