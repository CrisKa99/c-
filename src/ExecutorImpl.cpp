#include "ExecutorImpl.hpp"
//#include "Command.hpp"
#include "..\src\cmder\CmderFactory.hpp"
#include "..\src\core\Singleton.hpp"
#include <algorithm>
//#include <new>
//#include <memory>
//#include <unordered_map>

namespace adas{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept :poseHandler(pose){}

    Pose ExecutorImpl::Query(void) const noexcept{
        return poseHandler.Query();
    }
    Executor *Executor::NewExecutor(const Pose &pose,const ExecutorType executorType) noexcept{
        //std::nothrow 是c++标准库中的一个常量，用于指示在分配内存时不抛出任何异常
        return new(std::nothrow) ExecutorImpl(pose);
    }
    void ExecutorImpl::Execute(const std::string& commands) noexcept
    {
        /*const std::unordered_map<char, std::function<void(PoseHandler & poseHandler)>> cmderMap {
            {'M', MoveCommand()},
            {'L', TurnLeftCommand()},
            {'R', TurnRightCommand()},
            {'F', FastCommand()},
            {'B', ReverseCommand()},
        };
        for (const auto cmd : commands) {
            const auto it = cmderMap.find(cmd);
            if (it != cmderMap.end()) {
                it->second(poseHandler);
            }
        }*/
       const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands);
       std::for_each(
        cmders.begin(),
        cmders.end(),
        [this](const Cmder &cmder) noexcept{
            cmder(poseHandler).DoOperate(poseHandler);
        }
       );
    }
}

