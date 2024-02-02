#include <iostream>
#include <typeinfo>

/***
 * 第六章 元编程
 * 将各种计算从运行期提前至编译器进行，以达到提供程序运行时性能提升的目的，是一种增加程序编译时间从而提升程序运行效率的一种编程模式，
 * 会涉及到很多与循环相关的代码，很多操作针对的是类型、常量，此种循环往往会采用递归手段
 *
 * 范例：typelist(类型列表)、tuple(元组)
 * Boost库中有一个叫做MPL（Meta-Programming Library）库，用于辅助模板元编程
 *
 * (2) 元函数
 * constexpr 自带inline属性，该属性是在C++17引入的
 * (2.1) 数值元函数
 *       a> 编译期间能够被调用的类模板
 *       b> constexpr修饰的函数
 *       c> constexpt修饰的变量模板
 * (2.1) 类型元函数
 * 只要用于元编程中，在编译期间能够被调用，都可以视为元函数
 */
namespace _nmsp1
{
    constexpr inline int myfunc(int abc)
    {
        return abc * 2;
    }
} // namespace _nmsp1

namespace _nmsp2
{
    template <int x_v, int y_v>
    struct Calc
    {
        // enum
        // {
        //     addvalue = x_v + y_v,
        //     subvalue = x_v - y_v
        // };
        static constexpr int addvalue = x_v + y_v; // const可以用constexpr替代
    };

    void testfunc(const int& tmpvalue)
    {
        return;
    }
} // namespace _nmsp2

namespace _nmsp3
{
    template <int n_v>
    struct Factorial
    {
        enum
        {
            value = n_v * Factorial<n_v - 1>::value,
        };
    };

    // 递归调用的出口
    template <>
    struct Factorial<1>
    {
        enum
        {
            value = 1,
        };
    };
} // namespace _nmsp3

namespace _nmsp4
{
    constexpr int Factorial(int n_v)
    {
        return n_v == 1 ? 1 : (n_v * Factorial(n_v - 1));
    }
} // namespace _nmsp4

namespace _nmsp5
{
    constexpr int Factorial(int n_v)
    {
        int result = 1;
        for (int i = 1; i <= n_v; i++)
        {
            result *= i;
        }
        return result;
    }
} // namespace _nmsp5

namespace _nmsp6
{
    // v1
    // 变量模板（result代表的是常量）
    // template <int Arg>
    // constexpr int result = Arg * result<Arg - 1>;

    // template <>
    // constexpr int result<1> = 1;

    // v2
    template <int Arg>
    constexpr int result()
    {
        return Arg * result<Arg - 1>();
    }

    template <>
    constexpr int result<1>()
    {
        return 1;
    }

    // ----求和----
    template <int... FTArgs>
    constexpr int resultsum = 0;

    template <int First, int... FTArgs>
    constexpr int resultsum<First, FTArgs...> = First + resultsum<FTArgs...>;

    // ---折叠表达式 求和---
    template <int... FTArgs>
    constexpr int resultsum2()
    {
        return (... + FTArgs);
    }

} // namespace _nmsp6

namespace _nmsp7
{
    // template <typename T>
    // struct AddPoint // 类型元函数
    // {
    //     using type = T*;
    // };

    template <typename T>
    using AddPoint = T*;
} // namespace _nmsp7

int main(int argc, char const* argv[])
{
    // constexpr int a = _nmsp1::myfunc(12);
    // static_assert(a == 24, "std error"); // 静态断言，编译期间断言

    // const int var3 = _nmsp2::Calc<11, 12>::addvalue;
    // static_assert(var3 == 23, "std error");
    // std::cout << var3 << std::endl;
    // std::cout << _nmsp2::Calc<11, 12>::subvalue << std::endl;

    // _nmsp2::testfunc(_nmsp2::Calc<11, 12>::addvalue);

    // std::cout << _nmsp3::Factorial<5>::value << std::endl;
    // static_assert(_nmsp3::Factorial<5>::value == 120, "std error");
    // int tempvalue1 = _nmsp3::Factorial<5>::value;

    // std::cout << _nmsp4::Factorial(5) << std::endl;
    // static_assert(_nmsp4::Factorial(5) == 120, "std error");
    // constexpr int tempvalue2 = _nmsp4::Factorial(5);

    // std::cout << _nmsp5::Factorial(5) << std::endl;
    // static_assert(_nmsp5::Factorial(5) == 120, "std error");
    // int tempvalue3 = _nmsp5::Factorial(5);

    // std::cout << _nmsp6::result<5> << std::endl;
    // static_assert(_nmsp6::result<5> == 120, "std error");
    // int tempvalue4 = _nmsp6::result<5>;

    // std::cout << _nmsp6::result<5>() << std::endl;
    // static_assert(_nmsp6::result<5>() == 120, "std error");
    // int tempvalue5 = _nmsp6::result<5>();

    // std::cout << _nmsp6::resultsum<1, 2, 3> << std::endl;
    // static_assert(_nmsp6::resultsum<1, 2, 3> == 6, "std error");

    // std::cout << _nmsp6::resultsum2<1, 2, 3>() << std::endl;

    // _nmsp7::AddPoint<const char>::type s1 = "I Love China!";
    // printf("%s\n", typeid(s1).name()); // char const *

    _nmsp7::AddPoint<const char> s2 = "I Love China!";
    printf("%s\n", typeid(s2).name()); // char const *
    return 0;
}