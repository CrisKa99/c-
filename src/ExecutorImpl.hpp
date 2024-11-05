#pragma once
#include "Executor.hpp"
#include <string>

namespace adas{
    class ExecutorImpl final: public Executor
    {
    
    public:
        //构造函数
        explicit ExecutorImpl(const Pose& pose) noexcept;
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
        void Move(void) noexcept;
        void TurnLeft(void) noexcept;
        void TurnRight(void) noexcept;
        void Fast(void) noexcept; 
        bool IsFast(void) const noexcept;
    private:
        Pose pose;//当前姿势 
        bool fast{false};
        bool isFast;
        class  ICommand
        {
        public:
            virtual ~ICommand() = default;
            virtual void DoOperate(ExecutorImpl& executor) const noexcept = 0;
        };
        class MoveCommand final : public ICommand
        {
        public:
            void DoOperate(ExecutorImpl& executor) const noexcept override
            {
                if (executor.IsFast()) {
                    executor.Move();
                }
                executor.Move();
            }
        };
        class TurnLeftCommand final : public ICommand
        {
        public:
            void DoOperate(ExecutorImpl& executor) const noexcept override
            {
                if (executor.IsFast()) {
                    executor.Move();
                }
                executor.TurnLeft();
            }
        };
        class TurnRightCommand final : public ICommand
        {
        public:
            void DoOperate(ExecutorImpl& executor) const noexcept override
            {
                if (executor.IsFast()) {
                    executor.Move();
                }
                executor.TurnRight();
            }
        };
        class FastCommand final : public ICommand
        {
            public:
            void DoOperate(ExecutorImpl& executor) const noexcept override
            {
                executor.Fast();
            }
        };
        
    };
}