#pragma once
//#include "Executor.hpp"
#include <memory>
#include "cmder/CmderOrchestrator.hpp"
#include "core/PoseHandler.hpp"

namespace adas{
    class ExecutorImpl final: public Executor
    {
    
    public:
        //构造函数
        explicit ExecutorImpl(const Pose& pose, CmderOrchestrator* orchestrator) noexcept;
        //默认析构函数
        ~ExecutorImpl() noexcept = default;
        //不能拷贝
        ExecutorImpl(const ExecutorImpl &) = delete;
        //不能赋值
    public:
        ExecutorImpl &operator=(const ExecutorImpl &) = delete;
        //查询当前汽车姿态，是父类抽象方法Query的具体实现
        Pose Query(void) const noexcept override;
        void Execute(const std::string &commands) noexcept override;
    private:
        PoseHandler poseHandler;//状态管理类
        std::unique_ptr<CmderOrchestrator> orchestrator;
    };
}