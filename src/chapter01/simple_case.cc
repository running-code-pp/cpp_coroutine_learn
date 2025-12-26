
#include <coroutine>
#include <iostream>

struct CORO_RETURN_TYPE
{
    struct promise_type
    {
        // 添加默认构造函数
        promise_type() = default;

        // 添加析构函数（如果需要资源清理，可以在这里添加）
        ~promise_type() = default;
        // std::suspend_never 表示不要挂起，std::suspend_always 表示挂起
        CORO_RETURN_TYPE get_return_object()
        {
            std::cout << "get_return_object" << std::endl;
            return {};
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
};

CORO_RETURN_TYPE foo1()
{
    std::cout << "start coroutine foo1" << std::endl;
    // 挂起协程
    co_await std::suspend_always{};
    std::cout << "end coroutine foo1" << std::endl;
}

CORO_RETURN_TYPE foo2()
{
    std::cout << "start coroutine foo2" << std::endl;
    co_await std::suspend_never{};
    std::cout << "end coroutine foo2" << std::endl;
}

int main()
{
    std::cout << "before call coroutine foo1" << std::endl;
    foo1();
    std::cout << "after call coroutine foo1" << std::endl
              << std::endl;
    std::cout << "before call coroutine foo2" << std::endl;
    foo2();
    std::cout << "after call coroutine foo2" << std::endl;
    return 0;
}

/*
 运行输出:

before call coroutine foo1
get_return_object
initial_suspend
start coroutine foo1
after call coroutine foo1

before call coroutine foo2
get_return_object
initial_suspend
start coroutine foo2
end coroutine foo2
return_void
final_suspend
after call coroutine foo2


没有输出    co_await std::suspend_always{}; 之后的输出
 */