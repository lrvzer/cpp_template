#include <iostream>

/**
 * std::declval 只有声明，没有实现，无法被调用
 * 一般用于与decltype，sizeof等关键字配合来进行类型推导、占用内存空间计算等。
 * 功能：返回某个类型T的右值引用（编译时完成），不管该类型是否有默认构造函数或者该类型是否可以创建对象
 *
 * 1.从类型转换的角度来讲，将任意一个类型换成右值引用类型
 * 2.从假想创建某类型对象的角度来讲，配合decltype，令在decltype表达式中，不必经过该类型的构造函数就能使用该类型的成员函数
 * 3.std::declval不能被调用，也不能创建任何对象，但std::declval能在不创建对象的情况下，
 *   达到创建一个该类型对象的效果或者说程序员可以假定创建出了一个该类型对象
 *
 * (2) std::declval为什么返回右值引用类型
 * (2.1) 返回类型本身是不好的
 *       因为返回类型本身，导致为了遵循语义限制，编译器内部创建了临时的A类对象
 * (2.2) 返回右值引用还是左值引用
 * (2.3) 调用引用限定符修饰的修饰的成员函数范例
 *
 * (3) 推导返回值范例
 */
namespace _nmsp1
{
    class A
    {
    public:
        A(int i)
        {
            printf("A::A(int i), this=%p\n", this);
        }

        // private:
        double aFunc()
        {
            printf("A::aFunc(), this=%p\n", this);
            return 12.1;
        }

    private:
        ~A() {}
    };
} // namespace _nmsp1

namespace _nmsp2
{
    template <typename T>
    T mydeclval0() noexcept;

    template <typename T>
    T& mydeclval1() noexcept;

    template <typename T>
    T&& mydeclval2() noexcept;
} // namespace _nmsp2

namespace _nmsp3
{
    class ALR
    {
    public:
        void onAnyValue()
        {
            std::cout << "ALT::onAnyValue()\n";
        }

        void onLValue() &
        {
            std::cout << "ALT::onLValue() &\n";
        }

        void onRValue() &&
        {
            std::cout << "ALT::onRValue() &&\n";
        }
    };
} // namespace _nmsp3

namespace _nmsp4
{
    /// @brief 函数类型 int(int, int)
    int myfunc(int a, int b)
    {
        return a + b;
    }

    template <typename T_F, typename... U_Args>
    decltype(std::declval<T_F>()(std::declval<U_Args>()...)) TestFnRtnImpl(T_F func, U_Args... args)
    {
        auto rtnvalue = func(args...);
        return rtnvalue;
    }

    template <typename T_F, typename... U_Args>
    auto TestFnRtnImplPost(T_F func, U_Args... args) -> decltype(func(args...))
    {
        auto rtnvalue = func(args...);
        return rtnvalue;
    }
} // namespace _nmsp4

int main()
{
    // using YT = decltype(std::declval<_nmsp1::A>()); // YT = _nmsp1::A &&
    // _nmsp1::A myObj(10);
    // using YD = decltype(myObj.aFunc()); // double
    // using YC = decltype(std::declval<_nmsp1::A>().aFunc());

    // using MDT = decltype(_nmsp2::mydeclval0<_nmsp1::A>());          // _nmsp1::A
    // using MDTF = decltype(_nmsp2::mydeclval0<_nmsp1::A>().aFunc()); // double
    // std::cout << "sizeof(_nmsp1::mydeclval<_nmsp1::A>())=" << sizeof(_nmsp2::mydeclval0<_nmsp1::A>()) << std::endl;

    // _nmsp3::ALR alr;
    // alr.onAnyValue();
    // alr.onLValue();
    // alr.onRValue(); // error

    auto rv = _nmsp4::TestFnRtnImpl(_nmsp4::myfunc, 5, 8); // int _nmsp4::TestFnRtnImpl<int (*)(int a, int b), int, int>(int (*func)(int a, int b), int args, int args)
    std::cout << "rv: " << rv << std::endl;

    typedef int (*PPP)(int a, int b);
    PPP p = _nmsp4::myfunc;
    std::cout << p(11, 12) << std::endl;

    auto rvp = _nmsp4::TestFnRtnImplPost(_nmsp4::myfunc, 2, 8);
    std::cout << "rvp: " << rvp << std::endl;
    return 0;
}