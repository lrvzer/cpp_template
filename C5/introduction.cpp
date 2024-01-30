#include <iostream>

/**
 * 第一节 萃取技术及fixed traits（固定萃取）演示
 * (1) 常规案例
 * SumFixedTraits类模板的作用：通过一个类型，获取另一个类型
 */

#ifdef WIN32
typedef long long __int64_t;
#endif

namespace _nmsp1
{
    /**
     * 计算数组中元素的和值
     */
    template <typename T>
    T function(const T* begin, const T* end)
    {
        T sum{}; // 零初始化，如果数值型变量被初始化为0，如果是指针型变量被初始化为nullptr，bool类型变量被初始化为false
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
    /**
     * 计算数组中元素的和值
     */
    template <typename U, typename T>
    U function(const T* begin, const T* end)
    {
        U sum{}; // 零初始化，如果数值型变量被初始化为0，如果是指针型变量被初始化为nullptr，bool类型变量被初始化为false
        for (;;)
        {
            sum += (*begin);
            if (begin == end) break;
            begin++;
        }
        return sum;
    }
} // namespace _nmsp2

namespace _nmsp3
{
    // fixed traits类模板的泛化版本
    template <typename T>
    struct SumFixedTraits;

    // 各个fixed traits类模板的特化版本
    // (1) 给进来char类型，返回的是int类型
    template <>
    struct SumFixedTraits<char>
    {
        using sumT = int; // 返回类型为int
    };

    // (2) 给进来int类型，返回的是long long / __int64_t类型
    template <>
    struct SumFixedTraits<int>
    {
        using sumT = __int64_t; // 返回类型为long long
    };

    template <typename T>
    auto function(const T* begin, const T* end)
    {
        using SumT = typename SumFixedTraits<T>::sumT;
        SumT sum{}; // 零初始化，如果数值型变量被初始化为0，如果是指针型变量被初始化为nullptr，bool类型变量被初始化为false
        for (;;)
        {
            sum += (*begin);
            if (begin == end) break;
            begin++;
        }
        return sum;
    }
} // namespace _nmsp3

int main(int argc, const char* argv[])
{
    int arr[] = { 10, 15, 20 };
    int longArr[] = { 1000000000, 1500000000, 2000000000 };
    char charArr[] = "abc";
    // std::cout << _nmsp1::function<int>(arr, arr + 2) << std::endl;
    // std::cout << _nmsp1::function<int>(longArr, longArr + 2) << std::endl;
    // std::cout << (int)_nmsp1::function<char>(charArr, charArr + 2) << std::endl;

    // std::cout << _nmsp2::function<__int64_t, int>(arr, arr + 2) << std::endl;
    // std::cout << _nmsp2::function<__int64_t, int>(longArr, longArr + 2) << std::endl;
    // std::cout << (int)_nmsp2::function<int, char>(charArr, charArr + 2) << std::endl;

    std::cout << _nmsp3::function<int>(arr, arr + 2) << std::endl;
    std::cout << _nmsp3::function<int>(longArr, longArr + 2) << std::endl;
    std::cout << _nmsp3::function<char>(charArr, charArr + 2) << std::endl;
    return 0;
}