#include <iostream>

/**
 * 第五节 类模板中可变参的逐步展开
 * (5.1) myclasst<Args...>继承
 * (5.2) myclasst<Args>...继承
 * (5.3) myclasst<Args, char>...继承
 * (5.4) myclasst<Args, Args...>...继承
 */
namespace _nmsp1
{
    template <typename... Args>
    class myclasst
    {
    public:
        myclasst()
        {
            std::cout << "myclasst::myclasst()执行了，可变参数个数=" << sizeof...(Args) << std::endl;
        }
    };

    template <typename... Args>
    class myclasst2 : public myclasst<Args...> // 实例化一个类
    {
    public:
        myclasst2()
        {
            std::cout << "myclasst2::myclasst2()执行了，可变参数个数=" << sizeof...(Args) << std::endl;
        }
    };
} // namespace _nmsp1

namespace _nmsp2
{
    template <typename... Args>
    class myclasst
    {
    public:
        myclasst()
        {
            std::cout << "myclasst::myclasst()执行了，可变参数个数=" << sizeof...(Args) << std::endl;
        }
    };

    template <typename... Args>
    class myclasst2 : public myclasst<Args>... // 实例化多个类
    {
    public:
        myclasst2()
        {
            std::cout << "myclasst2::myclasst2()执行了，可变参数个数=" << sizeof...(Args) << std::endl;
        }
    };
} // namespace _nmsp2

namespace _nmsp3
{
    template <typename... Args>
    class myclasst
    {
    public:
        myclasst()
        {
            std::cout << "myclasst::myclasst()执行了，可变参数个数=" << sizeof...(Args) << std::endl;
        }
    };

    template <typename... Args>
    class myclasst2 : public myclasst<Args, char>... // 实例化多个类
    {
    public:
        myclasst2()
        {
            std::cout << "myclasst2::myclasst2()执行了，可变参数个数=" << sizeof...(Args) << std::endl;
        }
    };
} // namespace _nmsp3

namespace _nmsp4
{
    template <typename... Args>
    class myclasst
    {
    public:
        myclasst()
        {
            std::cout << "myclasst::myclasst()执行了，可变参数个数=" << sizeof...(Args) << std::endl;
        }
    };

    template <typename... Args>
    class myclasst2 : public myclasst<Args, Args...>... // 实例化多个类
    {
    public:
        myclasst2()
        {
            std::cout << "myclasst2::myclasst2()执行了，可变参数个数=" << sizeof...(Args) << std::endl;
        }
    };
} // namespace _nmsp3

int main()
{
    // _nmsp1::myclasst2<double, float, int> s; // _nmsp1::myclasst2<double, float, int>; _nmsp1::myclasst<double, float, int>
    // _nmsp2::myclasst2<double, float, int> s; // _nmsp2::myclasst2<double, float, int>; _nmsp2::myclasst<double>; _nmsp2::myclasst<float>; _nmsp2::myclasst<int>
    // _nmsp3::myclasst2<double, float, int> s; // _nmsp3::myclasst2<double, float, int>; _nmsp3::myclasst<double, char>; _nmsp2::myclasst<float, char>; _nmsp2::myclasst<int, char>
	_nmsp4::myclasst2<double, float, int> s; // _nmsp4::myclasst2<double, float, int>; _nmsp3::myclasst<double, double, float, int>; _nmsp2::myclasst<float, double, float, int>; _nmsp2::myclasst<int, double, float, int>
    return 0;
}