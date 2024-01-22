#include <iostream>

/**
 * 二、类模版
 *      泛化
 *      类模版全特化
 *      普通成员函数全特化
 */
namespace _classT
{
    template <typename T, typename U>
    struct TC
    {
        TC()
        {
            std::cout << "TC泛化版本构造函数" << std::endl;
        }

        void funcTest1()
        {
            std::cout << "funcTest1泛化版本" << std::endl;
        }

        static int m_stc; // 声明一个静态成员变量
    };

    template <>
    void TC<double, int>::funcTest1()
    {
        std::cout << "普通成员函数特化版本" << std::endl;
    }

    // 静态成员变量 泛化初始化
    template <typename T, typename U>
    int TC<T, U>::m_stc = 50; // 定义静态变量，泛化

    // 静态成员变量 特化初始化
    template <>
    int TC<double, int>::m_stc = 100; // 特化版本

    // ----类模版全特化------
    template <>
    struct TC<int, int>
    {
        TC()
        {
            std::cout << "TC<int, int>全特化版本构造函数" << std::endl;
        }

        void funcTest1();

        void funcTest2()
        {
            std::cout << "TC<int, int>::funcTest2()全特化版本" << std::endl;
        }
    };

    void TC<int, int>::funcTest1()
    {
        std::cout << "TC<int, int>::funcTest1()全特化版本" << std::endl;
    }

    // ----类模版偏特化------
    // 模版参数数量上的偏特化
    template <typename U>
    struct TC<float, U>
    {
        TC()
        {
            std::cout << "TC<float, U>偏特化版本构造函数" << std::endl;
        }

        void funcTest1();
    };

    template <typename U>
    void TC<float, U>::funcTest1()
    {
        std::cout << "template <typename U> void TC<float, U>::funcTest1()偏特化版本" << std::endl;
    }

    // 模版参数范围上的偏特化
    // int -> const int; T -> T*; T -> T&; T -> T&&
    template <typename T, typename U>
    struct TC<const T, U *>
    {
        TC()
        {
            std::cout << "TC<const T, U *>偏特化版本构造函数" << std::endl;
        }
        void funcTest1();
    };
    template <typename T, typename U>
    void TC<const T, U *>::funcTest1()
    {
        std::cout << "void TC<const T, U *>::funcTest1()偏特化版本" << std::endl;
    }
}

int main()
{
    _classT::TC<int, double> tc1;
    tc1.funcTest1();
    std::cout << "TC.m_stc: " << tc1.m_stc << std::endl;

    _classT::TC<int, int> tc2;
    tc2.funcTest1();

    _classT::TC<double, int> tc3;
    tc3.funcTest1();
    std::cout << "TC.m_stc: " << tc3.m_stc << std::endl;

    _classT::TC<float, int> tc4;
    tc4.funcTest1();

    _classT::TC<const float, int *> tc5;
    tc5.funcTest1();
    return 0;
}