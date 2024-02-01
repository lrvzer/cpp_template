#include <iostream>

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
 * (2.1) 数值原函数
 *       a> 编译期间能狗被调用的类模板
 * (3)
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

    void testfunc(const int &tmpvalue)
    {
        return;
    }

} // namespace _nmsp2

int main(int argc, char const* argv[])
{
    // constexpr int a = _nmsp1::myfunc(12);
    // static_assert(a == 24, "std error"); // 静态断言，编译期间断言

    // const int var3 = _nmsp2::Calc<11, 12>::addvalue;
    // static_assert(var3 == 23, "std error");
    // std::cout << var3 << std::endl;
    // std::cout << _nmsp2::Calc<11, 12>::subvalue << std::endl;

    _nmsp2::testfunc(_nmsp2::Calc<11, 12>::addvalue);
    return 0;
}