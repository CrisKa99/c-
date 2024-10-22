#include <gtest/gtest.h>
#include <memory>
//#include <tuple>
#include "Executor.hpp"
#include "PoseEq.hpp"

namespace adas{
    //比较两个姿态对象是否相等
    //bool operator==(const Pose &l, const Pose &r)
    //{
    //    return std::tie(l.x, l.y, l.heading) == std::tie(r.x, r.y, r.heading);
    //}
    //测试1
    TEST(ExecutorTest, should_return_init_pose_when_without_command){
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));//给定初始姿态
        const Pose target({0, 0, 'E'});
        //构造Executor对象时的初始姿势是{0, 0, 'E'}，那么executor->Query()返回的Executor对象的姿势必须等于target，否则测试失败
        ASSERT_EQ(target, executor->Query());
    }
    //测试2
    TEST(ExecutorTest, should_return_default_pose_when_without_init_and_command){
        std::unique_ptr<Executor> executor(Executor::NewExecutor());//没有给初始姿态
        const Pose target({0, 0, 'N'});
        ASSERT_EQ(target, executor->Query());
    }
    //测试3
    TEST(ExecutorTest, ExecutorTest_ExecutorTest_ExecutorTest_should_return_x_plus_1_geven_command_is_M_and_facing_is_E){
        //given 给定一个executor
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'E'}));
        //when 调用executor的Execute方法去执行M指令
        executor->Execute("M");
        //then
        const Pose target({1,0,'E'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试4
    TEST(ExecutorTest,should_return_x_minus_1_given_command_is_M_and_facing_is_W)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'W'}));
        executor->Execute("M");
        const Pose target({-1,0,'W'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试5
    TEST(ExecutorTest,should_return_y_plus_1_given_command_is_M_and_facing_is_N)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'N'}));
        executor->Execute("M");
        const Pose target({0,1,'N'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试6
    TEST(ExecutorTest,should_return_y_minus_1_given_command_is_M_and_facing_is_S)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'S'}));
        executor->Execute("M");
        const Pose target({0,-1,'S'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试7
    TEST(ExecutorTest,should_return_facing_N_given_command_is_L_and_facing_is_E)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'E'}));
        executor->Execute("L");
        const Pose target({0,0,'N'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试8
    TEST(ExecutorTest,should_return_facing_W_given_command_is_L_and_facing_is_N)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'N'}));
        executor->Execute("L");
        const Pose target({0,0,'W'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试9
    TEST(ExecutorTest,should_return_facing_S_given_command_is_L_and_facing_is_W)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'W'}));
        executor->Execute("L");
        const Pose target({0,0,'S'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试10
    TEST(ExecutorTest,should_return_facing_E_given_command_is_L_and_facing_is_S)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'S'}));
        executor->Execute("L");
        const Pose target({0,0,'E'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试11
    TEST(ExecutorTest,should_return_facing_S_given_command_is_R_and_facing_is_E)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'E'}));
        executor->Execute("R");
        const Pose target({0,0,'S'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试12
    TEST(ExecutorTest,should_return_facing_W_given_command_is_R_and_facing_is_S)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'S'}));
        executor->Execute("R");
        const Pose target({0,0,'W'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试13
    TEST(ExecutorTest,should_return_facing_N_given_command_is_R_and_facing_is_W)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'W'}));
        executor->Execute("R");
        const Pose target({0,0,'N'});
        ASSERT_EQ(target,executor->Query());
    }
    //测试14
    TEST(ExecutorTest,should_return_facing_E_given_command_is_R_and_facing_is_N)
    {
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0,'N'}));
        executor->Execute("R");
        const Pose target({0,0,'E'});
        ASSERT_EQ(target,executor->Query());
    }
}