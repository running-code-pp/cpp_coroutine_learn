
/*
 * @Author: LingFengDevelepment
 * @Date: 2025-12-24 16:27:17
 * @LastEditors: LingFengDevelepment
 * @LastEditTime: 2025-12-26 10:22:28
 * @FilePath: \cpp_coroutine_learn\src\chapter01\co_yield_case.cc
 * @Description: co_yeild的使用
 * @Copyright: Copyright (c) 2025 by LingFengDevelepment pp33209966525@gmail.com, All Rights Reserved.
 */

/*

*/
#include <coroutine>
#include <iostream>

struct CORO_RETURN_TYPE
{

    struct promise_type
    {
        CORO_RETURN_TYPE get_return_object()
        {
            return CORO_RETURN_TYPE{std::coroutine_handle<promise_type>::from_promise(*this)};
        }

        // 当外在协程函数内调用co_yield的时候就会触发调用这个函数，返回协程下一步的状态，这里把协程挂起
        std::suspend_always yield_value(int val)
        {
            this->val = val;
            return std::suspend_always{};
        }

        std::suspend_always await_transform(int val)
        {
            this->val = val;
            return std::suspend_always{};
        }
        std::suspend_never initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void unhandled_exception() { std::terminate(); }
        void return_void() {}
        int val;
    };

    CORO_RETURN_TYPE(std::coroutine_handle<promise_type> handle) : handle_(handle) {}
    ~CORO_RETURN_TYPE()
    {
        if (handle_)
        {
            handle_.destroy();
        }
    }

    int get_val() const
    {
        if (handle_)
        {
            return handle_.promise().val;
        }
    }

    void resume()
    {
        if (handle_ && !handle_.done())
        {
            handle_.resume();
        }
    }
    std::coroutine_handle<promise_type> get_coroutine_handle() const
    {
        return handle_;
    }

private:
    std::coroutine_handle<promise_type> handle_;
};

// 第一种实现 使用co_yield
CORO_RETURN_TYPE sorted_seq_generator_yield(int start, int end, unsigned int step)
{
    for (int val = start; val <= end; val += step)
    {
        co_yield val;
    }
    co_return;
}

// 第二种实现 使用co_await
CORO_RETURN_TYPE sorted_seq_generator_await(int start, int end, unsigned int step)
{
    for (int val = start; val <= end; val += step)
    {
        co_await val;
    }
    co_return;
}

int main()
{
    std::cout << "coroutine start" << std::endl;
    auto promise = sorted_seq_generator_await(0, 10, 2);
    /*
    while (!promise.get_coroutine_handle().done())
    {
        // 协程被co_yield挂起了，现在恢复协程的执行，以让他迭代下去
        promise.resume();
        std::cout << promise.get_val() << std::endl;
    }
    // 如果这么写那么运行之后会中断，因为最后一次resume的时候协程已经结束了，但是还是调用了get_val()
    */

    // while (!promise.get_coroutine_handle().done())
    // {

    //     std::cout << promise.get_val() << std::endl;
    //     promise.resume();
    // }

    while (!promise.get_coroutine_handle().done())
    {
        std::cout << promise.get_val() << std::endl;
        promise.resume();
    }
    promise.resume();
    std::cout << "coroutine end" << std::endl;
    return 0;
}

/*
运行输出:

coroutine start
0
2
4
6
8
10
coroutine end
*/