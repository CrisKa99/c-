#pragma once
#include <functional>
#include <list>
#include <unordered_map>
#include <algorithm>
#include "Command.hpp"

namespace adas
{
    using Cmder = std::function<ActionGroup(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator)>;
    using CmderList = std::list<Cmder>;

    class CmderFactory final
    {
    private:
        /*std::string ParseCommandString(std::string_view commands) const noexcept;
        void ReplaceAll(std::string &inout,std::string_view what, std::string_view with) const noexcept;*/
    
    private:
        const std::unordered_map<std::string, Cmder> cmderMap {
            {"M", MoveCommand()},
            {"L", TurnLeftCommand()},
            {"R", TurnRightCommand()},
            {"F", FastCommand()},
            {"B", ReverseCommand()},
            {"TR",TurnRoundCommand()},
        };
        /*const std::unordered_map<char, Cmder> cmderMap {
            {'M', MoveCommand()},
            {'L', TurnLeftCommand()},
            {'R', TurnRightCommand()},
            {'F', FastCommand()},
            {'B', ReverseCommand()},
            {'TR',TurnRoundCommand()},
        };*/
    public:
        CmderFactory(void) = default;
        ~CmderFactory(void)  = default;

        CmderFactory(const CmderFactory&) = delete;
        CmderFactory& operator=(const CmderFactory&) = delete;

        CmderList GetCmders(const std::string& commands) const noexcept;
    };
    
} // namespace adas
