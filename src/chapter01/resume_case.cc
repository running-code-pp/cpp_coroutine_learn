/*
 * @Author: LingFengDevelepment
 * @Date: 2025-12-24 15:31:13
 * @LastEditors: LingFengDevelepment
 * @LastEditTime: 2025-12-24 16:13:36
 * @FilePath: \cpp_coroutine_learn\src\chapter01\resume_case.cc
 * @Description: 恢复一个挂起的协程
 * @Copyright: Copyright (c) 2025 by LingFengDevelepment pp33209966525@gmail.com, All Rights Reserved.
 */

#include <coroutine>
#include <iostream>

struct CORO_RETURN_TYPE
{
    struct promise_type
    {

        // std::suspend_never 表示不要挂起，std::suspend_always 表示挂起
        CORO_RETURN_TYPE get_return_object()
        {
            std::cout << "get_return_object" << std::endl;
            return CORO_RETURN_TYPE{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        // 决定协程开始的时候的行为(执行协程的第一行代码之前的行为，决定是否挂起)
        std::suspend_never initial_suspend()
        {
            std::cout << "initial_suspend" << std::endl;
            return {};
        }
        // 决定协程结束的时候的行为(执行协程的最后一行代码之后，决定是否挂起)
        std::suspend_never final_suspend() noexcept
        {
            std::cout << "final_suspend" << std::endl;
            return {};
        }
        // 异常处理
        void unhandled_exception() { std::cout << "unhandled_exception" << std::endl; }

        void return_void() { std::cout << "return_void" << std::endl; }
    };
    // 恢复协程
    void resume()
    {
        if (coroutine_handle_ && !coroutine_handle_.done())
        {
            std::cout << "resume" << std::endl;
            coroutine_handle_.resume();
        }
    }

public:
    CORO_RETURN_TYPE(std::coroutine_handle<promise_type> handle)
        : coroutine_handle_(handle)
    {
    }

private:
    // 一个指针，表示协程的句柄
    std::coroutine_handle<promise_type> coroutine_handle_;
};

CORO_RETURN_TYPE foo()
{
    std::cout << "start coroutine foo" << std::endl;
    // 挂起协程
    co_await std::suspend_always{};
    std::cout << "end coroutine foo" << std::endl;
}

int main()
{
    std::cout << "before call foo()" << std::endl;
    auto ret = foo();
    std::cout << " after call foo()" << std::endl;
    ret.resume();
    return 0;
}

/*
运行输出:
before call foo()
get_return_object
initial_suspend
start coroutine foo
after call foo()
resume
end coroutine foo
return_void // 执行完之后在final_suspend调用之前会执行如果没有显式调用co_return或者co_return;（ps:co_return后面没有跟值)就会调用 promise的return_void
final_suspend
*/