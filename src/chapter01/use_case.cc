/*
 * @Author: LingFengDevelepment
 * @Date: 2025-12-24 16:27:17
 * @LastEditors: LingFengDevelepment
 * @LastEditTime: 2025-12-25 15:50:50
 * @FilePath: \cpp_coroutine_learn\src\chapter01\use_case.cc
 * @Description: 了解协程的限制和展示协程在各种上下文中使用的场景
 * @Copyright: Copyright (c) 2025 by LingFengDevelepment pp33209966525@gmail.com, All Rights Reserved.
 */

/*
lazily coroutine: 启动的时候立马挂起
egerly coroutine: 启动的时候不挂起
*/

/*
1、协程函数的参数不能为c风格的变参列表 ...,但是可以为auto ... args
2、所有的参数都必须满足 可复制或可移动
3、不能被constexpr 或者 consteval修饰 因为协程依赖动态内存分配 所以不可能在编译器完成
// TODO:静态函数/lambda表达式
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

// 带变参的协程: 编译报错-> C3777: “foo”: 协同例程无法采用变量参数列表
/*
CORO_RETURN_TYPE foo(...)
{
    co_await std::suspend_never{};
}
*/

// 这样可以通过编译
CORO_RETURN_TYPE foo(auto... args)
{
    co_await std::suspend_never{};
}

// 编译报错-> error C7662: "foo1": 协同程序不能是 constexpr 或 consteval
/*
constexpr CORO_RETURN_TYPE foo1()
{
    co_await std::suspend_never{};
}
*/

// 编译报错-> error C7662: "foo1": 协同程序不能是 constexpr 或 consteval

/*
consteval CORO_RETURN_TYPE foo2()
{
    co_await std::suspend_never{};
}
*/

// 没问题 协程可以和普通函数一样声明为虚函数和被重写
struct Base
{
    virtual CORO_RETURN_TYPE virtual_coro() const = 0;
};

struct Derived : Base
{
    virtual CORO_RETURN_TYPE virtual_coro() const override
    {
        co_await std::suspend_never{};
    }
};

int main()
{
    Base *base = new Derived();
    base->virtual_coro();
    return 0;
}