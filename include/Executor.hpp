#pragma once
#include <string>
namespace adas{
    /* 汽车姿态 */
    struct Pose 
    {
        int x;
        int y;
        char heading; //N,S,E,W分别代表四个方向
    };
    //车辆枚举类型
    enum class ExecutorType{
        NORMAL,
        SPORTS_CAR,
        BUS,
    };
    
    class Executor
    {
    public:
        static Executor *NewExecutor(const Pose &pose = {0, 0, 'N'},
            const ExecutorType executorType = ExecutorType::NORMAL) noexcept;
        
        //默认构造函数
        Executor(void) = default;
        //默认虚析构函数
        virtual ~Executor(void) = default;
        //不允许拷贝
        Executor(const Executor &) = delete;
        //不允许赋值
        Executor &operator=(const Executor &) = delete;

        //查询当前汽车姿态
        virtual Pose Query(void) const noexcept = 0;
        //纯虚函数，执行一个用字符串表示的指令序列
        virtual void Execute(const std::string &commands) noexcept = 0;
    };
}