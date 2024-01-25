#include <functional>
#include <iostream>

/**
 * (1) std::function
 * 可调用对象包装器，是C++11新标准引入的类模板
 * 函数名（函数指针）、具有operator()成员函数的类对象，lambda表达式等等，都属于可调用对象
 *
 * (2) 模拟std::function
 */
namespace _nmsp1
{
    void myfunc(int tmpvalue) // 普通函数
    {
        std::cout << "myfunc is executed, tmpvalue: " << tmpvalue << std::endl;
    }

    void callObjFunc(std::function<void(int)> obj)
    {
        obj(120);
    }
} // namespace _nmsp1

namespace _nmsp2
{

    // 引入CFObjHandler类模板，作为可调用对象处理器
    template <typename T, typename... Args>
    class CFObjHandler
    {
    public:
        virtual T invoke(Args... args) const {} // 虚函数
    };

    template <typename U, typename T, typename... Args>
    class CFObjHandlerImpl : public CFObjHandler<T, Args...>
    {
    public:
        CFObjHandlerImpl(U&& tmpFuncObj) : functor(std::forward<U>(tmpFuncObj))
        {
        }

        virtual T invoke(Args... args) const
        {
            return functor(std::forward<Args>(args)...);
        }

    private:
        U functor; // U是一个可调用对象类型，functor用于保存可调用对象
    };

    // 模拟std::function
    // 泛化版本
    template <typename T>
    class CallFuncObj;

    // 特化版本
    template <typename T, typename... Args>
    class CallFuncObj<T(Args...)>
    {
    public:
        // 构造函数模板
        template <typename U>
        CallFuncObj(U&& acobj)
        {
            handler = new CFObjHandlerImpl<U, T, Args...>(std::forward<U>(acobj));
        }

        // 析构函数
        ~CallFuncObj()
        {
            if (handler != nullptr)
                delete handler;
        }

    public:
        // 重载operator()，实现该类对象的可调用
        T operator()(Args... args) const
        {
            return handler->invoke(std::forward<Args>(args)...);
        }

    private:
        CFObjHandler<T, Args...>* handler;
    };

    void callObjFunc(CallFuncObj<void(int)> obj)
    {
        obj(120);
    }
} // namespace _nmsp2

int main(int argc, char const* argv[])
{
    // _nmsp1::callObjFunc(_nmsp1::myfunc);

    // _nmsp1::callObjFunc([](int tv)
    //                     { std::cout << "lambda is executed, tv: " << tv << std::endl; });

    _nmsp2::callObjFunc(_nmsp1::myfunc);

    _nmsp2::callObjFunc([](int tv)
                        { std::cout << "lambda is executed, tv: " << tv << std::endl; });
    return 0;
}
