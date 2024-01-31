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
 */
namespace _nmsp1
{
    class A
    {
    public:
        A(int v1, int v2) : m_i(v1 + v2)
        {
        }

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
            return sumT{ .0, .0 };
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
    return 0;
}