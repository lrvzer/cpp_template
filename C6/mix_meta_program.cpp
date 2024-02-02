#include <iostream>
#include <typeinfo>

/***
 * 第六章 元编程
 * (3) 混合元编程
 * (3.1) 常规的计算点积范例
 * (3.2) 混合元编程计算点积
 *   1) 范例演示
 *   2）C++编译的两个阶段
 *      前期阶段：此阶段的C++编译器实际充当解释器的角色，直接针对C++源码（元编程代码）进行解释执行，这一阶段的工作成果就是产生了一系列的C++代码
 *              所以元编程才被看做运行期C++代码生成器
 *      后期阶段：此阶段的C++编译器，针对前期阶段产生的结果代码进行编译、链接，最终生成可执行程序
 *   3) 代码的智能化产生与膨胀
 * (4) 类模板实例化进一步观察
 *     元编程时，小心使用条件运算符，因为不管条件是否成立，所涉及到的类都可能被实例化出来。
 *     使用std::conditional
 *
 * 元编程计算完整性概念
 * a> 状态变量：指的是InstantitionObServe的模板参数
 * b> 迭代构造（循环构造）：通过在InstantitionObServe模板中融入递归编程技术
 * c> 执行路径的选择：使用条件运算符（或者std::conditional）以及InstantitionObServe类模板的特化（达到递归结束的效果），当然也可以调用其他元函数
 * d> 整数对象（整数运算）：静态成员变量value或者枚举类型value，其他功能等价于变量（常量）
 *
 * 元编程中不能使用变量（编译期间能接受的只有静态常量），传统意义上的分支和循环在元编程中只能通过条件运算符】特化、递归等手段来实现。
 * 所以这种编程风格尝尝也被成为函数式编程
 *
 * (5) inline静态成员变量(c++17)
 *     c++11 constexpr，c++17开始，自带inline属性
 */
namespace _nmsp1
{
    template <typename T, int U>
    inline auto DotProduct(T* array1, T* array2)
    {
        T dpresult = T{};
        for (int i = 0; i < U; i++)
        {
            dpresult += array1[i] * array2[i];
        }
        return dpresult;
    };
} // namespace _nmsp1

namespace _nmsp2
{
    template <typename T, int U>
    struct DotProduct
    {
        static T result(const T* a, const T* b)
        {
            return (*a) * (*b) + DotProduct<T, U - 1>::result(a + 1, b + 1);
        }
    };

    template <typename T>
    struct DotProduct<T, 0>
    {
        static T result(const T* a, const T* b)
        {
            return T{};
        }
    };

} // namespace _nmsp2

namespace _nmsp3
{
    template <int x_v, int y_v>
    struct InstantitionObServe
    {
        // static const int value = (x_v > y_v) ? InstantitionObServe<x_v - 1, y_v>::value : InstantitionObServe<x_v, x_v>::value;
        using TmpType = typename std::conditional<(x_v > y_v),
                                                  InstantitionObServe<x_v - 1, y_v>,
                                                  InstantitionObServe<x_v, x_v>>::type;

        // static const int value = TmpType::value;
        // enum
        // {
        //     value = TmpType::value
        // };
        static inline const int value = TmpType::value;
    };

    template <int x_v>
    struct InstantitionObServe<x_v, x_v>
    {
        // static const int value = x_v;
        // enum
        // {
        //     value = x_v
        // };

        static inline const int value = x_v;
    };

} // namespace _nmsp3

namespace _nmsp4
{
    struct TST
    {
        // static const int mystatic = 1; // int相关类型: char, unsigned int, short
        // static inline double mystatic2 = 12.6;
        static constexpr double mystatic3 = 12.6;
    };

} // namespace _nmsp4

int main(int argc, char const* argv[])
{
    // int arr1[] = { 1, 2, 3 };
    // int arr2[] = { 4, 5, 6 };
    // int result = _nmsp1::DotProduct<int, 3>(arr1, arr2);
    // std::cout << result << std::endl;

    // int arr1[] = { 1, 2, 3 };
    // int arr2[] = { 4, 5, 6 };
    // int result = _nmsp2::DotProduct<int, 3>::result(arr1, arr2); // 经过编译：(*arr1) * (*arr2) + (*(arr1 + 1)) * (*(arr2 + 1)) + (*(arr1 + 2)) * (*(arr2 + 2))
    // std::cout << result << std::endl;

    std::cout << _nmsp3::InstantitionObServe<6, 4>::value << std::endl;
    return 0;
}