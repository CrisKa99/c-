#include "CmderFactory.hpp"
namespace adas
{
    //using CmderList = std::list<Cmder>;
    /*CmderList CmderFactory::GetCmders(const std::string& commands) const noexcept{
        CmderList cmders;
        for(const auto cmd : ParseCommandString(commands)){
            auto it = cmderMap.find(cmd);
            if(it != cmderMap.end()){
                cmders.push_back(it->second);
            }
        }
        return cmders;
    }*/
    /*CmderList CmderFactory::GetCmders(const std::string& commands) const noexcept{
        CmderList cmders;
        for(const auto command : commands){
            switch (command)
            {
            case 'M':
                cmders.push_back(MoveCommand());
                break;
            case 'L':
                cmders.push_back(TurnLeftCommand());
                break;
            case 'R':
                cmders.push_back(TurnRightCommand());
                break;
            case 'F':
                cmders.push_back(FastCommand());
                break;
            case 'B':
                cmders.push_back(ReverseCommand());
                break;
            case 'T':
                cmders.push_back(ReverseCommand());
                break;
            default:
                break;
            }
        }
        return cmders;
    }*/
   CmderList CmderFactory::GetCmders(const std::string& commands) const noexcept
    {
        CmderList cmders;
        std::string currentCmd;
        for (size_t i = 0; i < commands.length(); ++i)
        {
            currentCmd += commands[i];
            if (cmderMap.find(currentCmd) != cmderMap.end())
            {
                cmders.push_back(cmderMap.at(currentCmd));
                currentCmd.clear(); // 清空currentCmd以便查找下一个指令
            }
            else if (i < commands.length() - 1 && isalpha(commands[i]) && isalpha(commands[i + 1]))
            {
                // 如果当前字符和下一个字符都是字母，继续构建currentCmd
                continue;
            }
            else
            {
                // 如果currentCmd不在映射表中，且不是两个字母的组合，清空currentCmd
                currentCmd.clear();
            }
        }
        return cmders;
    }

    /*std::string CmderFactory::ParseCommandString(std::string_view commands) const noexcept{
        std::string result(commands);
        ReplaceAll(result, "TR", "Z");
        return result;
    }
    void CmderFactory::ReplaceAll(std::string &inout, std::string_view what, std::string_view with) const noexcept{
        for(
            std::string::size_type pos{};
            inout.npos != (pos = inout.find(what.data(), pos, what.length()));
            pos += with.length()
        ){
            inout.replace(pos, what.length(), with.data(),with.length());
        }
    }*/
} // namespace adas
