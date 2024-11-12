#pragma once
#include <functional>
#include <list>
#include <unordered_map>
#include "Command.hpp"

namespace adas
{
    class CmderFactory final
    {
    private:
        const std::unordered_map<char, std::function<void(PoseHandler& poseHandler)>> cmderMap {
            {'M', MoveCommand()},
            {'L', TurnLeftCommand()},
            {'R', TurnRightCommand()},
            {'F', FastCommand()},
            {'B', ReverseCommand()},
        };
    public:
        CmderFactory(void) = default;
        ~CmderFactory(void) = default;

        CmderFactory(const CmderFactory&) = delete;
        CmderFactory& operator=(const CmderFactory&) = delete;
    };
    
} // namespace adas
