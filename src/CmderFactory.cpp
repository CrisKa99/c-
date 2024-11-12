#include "CmderFactory.hpp"
namespace adas
{
    //using CmderList = std::list<Cmder>;
    CmderList CmderFactory::GetCmders(const std::string& commands) const noexcept{
        CmderList cmders;
        for(char command : commands){
            auto it = cmderMap.find(command);
            if(it != cmderMap.end()){
                cmders.push_back(it->second);
            }
        }
        return cmders;
    }
    
} // namespace adas
