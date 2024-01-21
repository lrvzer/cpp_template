#include <iostream>

/**
 * 三、缺省参数
 * （3.1）常规缺省参数
 *        类型模板参数缺省值的规矩：如果某个模板参数有缺省值，那么从这个有缺省值的模板参数开始，后面的所有模板参数都得有缺省值
 *        类模板偏特化中的类型模版参数不可以有缺省值
 * （3.2）后面的模板参数依赖前面的模板参数
 * （3.3）在模板声明中指定缺省参数
 * 四、类型别名
 *     简化书写，使用typedef或者using
 * 
 */

// namespace _classT
// {
//     template <typename T = int, typename U = int>
//     struct TC
//     {
//         TC()
//         {
//             std::cout << "TC泛化版本构造函数" << std::endl;
//         }

//         void funcTest1()
//         {
//             std::cout << "funcTest1泛化版本" << std::endl;
//         }
//     };

//     template <typename T>
//     struct TC<T, float>
//     {
//     };
// }

// namespace _classT
// {
//     template <typename T, typename U = T *>
//     struct TC
//     {
//     };
// }

namespace _classT
{
    template <typename T, typename U, typename V = int, typename W = char>
    struct TC;

    template <typename T, typename U = char, typename V, typename W>
    struct TC;

    template <typename T, typename U, typename V, typename W>
    struct TC
    {
    };

    typedef TC<int, float> IF_TC;
    using IF_TC_U = TC<int, float>;
}

int main()
{
    // _classT::TC<> mtc1;       // 使用了缺省模版参数，<>中啥也不用提供
    // _classT::TC<double> mtc2; // <>中第一个类型不使用缺省值，第二个类型使用
    // _classT::TC<double, double *> mtc3;

    _classT::TC<int> mtc4; // 2,3,4模板参数采用缺省值

    _classT::IF_TC mytc5;
    _classT::IF_TC_U mytc6;
    return 0;
}