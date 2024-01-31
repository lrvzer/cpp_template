#include <iostream>

#ifdef WIN32
typedef long long __int64_t;
#endif

/**
 * 值萃取（value traits）
 * 总结数组元素是类类型时初始化initValue的方法：
 * a> 在针对A特化的SumFixedTraits类模板中只对initValue进行声明，然后在某个.cpp源文件中对initValue进行定义和初始化
 * b> 采用C++17引入的inline变量的解决方式，直接在针对类A特化的SumFixedTraits类模板中解决问题
 * c> 在SumFixedTraits的特化版本中引入静态成员函数initValue（inline）的方式解决
 *
 *
 * (2) 判断是否是void类型
 *     std::is_void: 判断某个类型是不是void类型
 *
 * (3) 判断两个类型是否相同
 *     std::is_same
 */
namespace _nmsp1
{
    class A
    {
    public:
        A(int v1, int v2) : m_i(v1 + v2)
        {
        }

        A& operator+(const A& obj)
        {
            m_i += obj.m_i;
            return *this;
        }

    public:
        int m_i;
    };

    template <typename T>
    struct SumFixedTraits;

    template <>
    struct SumFixedTraits<char>
    {
        using sumT = int; // 返回类型为int

        // static const sumT initValue = 0;
        static sumT initValue()
        {
            return 0;
        }
    };

    template <>
    struct SumFixedTraits<int>
    {
        using sumT = __int64_t; // 返回类型为long long

        // static const sumT initValue = 0;
        static sumT initValue()
        {
            return 0;
        }
    };

    template <>
    struct SumFixedTraits<double>
    {
        using sumT = double; // 返回类型为long long

        // static const sumT initValue = 0.0; // error
        // static constexpr sumT initValue = 0.0;
        static sumT initValue()
        {
            return 0.0;
        }
    };

    template <>
    struct SumFixedTraits<A>
    {
        using sumT = A;

        // static const sumT initValue{ 0, 0 }; // error
        // static const sumT initValue; // 这是声明，不是定义 方案1
        // inline static const sumT initValue{ 0, 0 }; // 2
        static sumT initValue()
        {
            return sumT{ 0, 0 };
        }
    };

    // A const SumFixedTraits<A>::initValue = A{ 0, 0 }; // 定义并初始化 方案1

    template <typename T>
    auto function(const T* begin, const T* end)
    {
        using SumT = typename SumFixedTraits<T>::sumT;
        // SumT sum{}; // 零初始化，如果数值型变量被初始化为0，如果是指针型变量被初始化为nullptr，bool类型变量被初始化为false
        // SumT sum = SumFixedTraits<T>::initValue;
        SumT sum = SumFixedTraits<T>::initValue();
        for (;;)
        {
            sum += (*begin);
            if (begin == end) break;
            begin++;
        }
        return sum;
    }

} // namespace _nmsp1

namespace _nmsp2
{
    template <typename T>
    struct voidValueTraits
    {
        static const bool value = false;
    };

    template <>
    struct voidValueTraits<void>
    {
        static const bool value = true;
    };

} // namespace _nmsp2

namespace _nmsp3
{
    template <typename T1, typename T2>
    struct IsSameType
    {
        static const bool value = false;
    };

    template <typename T1>
    struct IsSameType<T1, T1>
    {
        static const bool value = true;
    };

    template <typename T1, typename T2>
    const bool IsSameType_V = IsSameType<T1, T2>::value;
} // namespace _nmsp3

namespace _nmsp4
{
    template <typename T1, typename T2>
    struct IsSameType : std::false_type
    {
    };

    template <typename T1>
    struct IsSameType<T1, T1> : std::true_type
    {
    };

    template <typename T1, typename T2>
    const bool IsSameType_V = IsSameType<T1, T2>::value;
} // namespace _nmsp4

int main(int argc, char const* argv[])
{
    int arr[] = { 10, 15, 20 };
    int longArr[] = { 1000000000, 1500000000, 2000000000 };
    char charArr[] = "abc";
    double dbArr[] = { 12.8, 15.8, 20.6 };

    std::cout << _nmsp1::function<int>(arr, arr + 2) << std::endl;
    std::cout << _nmsp1::function<int>(longArr, longArr + 2) << std::endl;
    std::cout << _nmsp1::function<char>(charArr, charArr + 2) << std::endl;
    std::cout << _nmsp1::function<double>(dbArr, dbArr + 2) << std::endl;

    _nmsp1::A myaobjArr[] = {
        _nmsp1::A{2,   3 },
        _nmsp1::A{ 6,  8 },
        _nmsp1::A{ 11, 12},
    };
    // std::cout << _nmsp1::function<_nmsp1::A>(myaobjArr, myaobjArr + 2).m_i << std::endl;

    // std::cout << std::is_void<int>::value << std::endl;
    // std::cout << std::is_void<void>::value << std::endl;
    // std::cout << _nmsp2::voidValueTraits<int>::value << std::endl;
    // std::cout << _nmsp2::voidValueTraits<void>::value << std::endl;

    // std::cout << _nmsp3::IsSameType<int, int>::value << std::endl;
    // std::cout << _nmsp3::IsSameType<int, double>::value << std::endl;
    // std::cout << _nmsp3::IsSameType_V<int, int> << std::endl;
    // std::cout << _nmsp3::IsSameType_V<int, double> << std::endl;

    // std::cout << _nmsp4::IsSameType_V<int, int> << std::endl;
    // std::cout << _nmsp4::IsSameType_V<int, double> << std::endl;
    return 0;
}