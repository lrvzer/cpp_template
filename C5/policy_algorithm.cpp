#include <iostream>

#ifdef WIN32
typedef long long __int64_t;
#endif

/***
 * (5.5) 策略技术中的算法策略
 * (1) 普通策略类
 * (2) 策略类模板
 * (3) 萃取和策略技术的比较
 *     两者之间相同和不同之处
 *     a> 两种技术都像一个中间件一样，加在不同的功能代码之间，让代码之间的调用更加灵活
 *     b> 萃取技术：给进一个类型，萃取出另外一个类型或者另外一个值（注重于类型或者值）
 *        策略技术：给进一个类型，萃取出一个算法或者一个不同的功能实现（注重于动作或者行为）
 *     c> 萃取技术一般通过一个类模板来实现，通常包含类模板的泛化版本和多个特化版本
 *        策略技术用普通类或者类模板都可以实现
 */
namespace _nmsp1
{
    // 求和萃取模板
    template <typename T>
    struct SumFixedTraits;

    template <>
    struct SumFixedTraits<char>
    {
        using value_type = int;

        static value_type initValue()
        {
            return 0;
        }
    };

    template <>
    struct SumFixedTraits<int>
    {
        using value_type = __int64_t;

        static value_type initValue()
        {
            return 0;
        }
    };

    template <>
    struct SumFixedTraits<double>
    {
        using value_type = double;

        static value_type initValue()
        {
            return 0.0;
        }
    };

    // 求和策略类以实现求和算法
    template <typename value_type, typename T> // value_type和值类型，T是数组元素类型
    struct SumPolicy
    {
        // template <typename value_type, typename T> // value_type和值类型，T是数组元素类型
        static void algorithm(value_type& sum, const T& value)
        {
            sum += value;
        }
    };

    // 求和萃取模板
    template <typename T>
    struct MinFixedTraits;

    template <>
    struct MinFixedTraits<int>
    {
        using value_type = int;

        static value_type initValue()
        {
            return INT_MAX; // 整型最大值
        }
    };

    template <>
    struct MinFixedTraits<char>
    {
        using value_type = int;

        static value_type initValue()
        {
            return INT_MAX; // 整型最大值
        }
    };

    // 最小值策略类以实现最小值算法
    template <typename minT, typename T>
    struct MinaPolicy
    {
        // template <typename minT, typename T>
        static void algorithm(minT& min, const T& value)
        {
            min = min > value ? value : min;
        }
    };

    // template <typename T, typename U = SumFixedTraits<T>>
    template <typename T,
              typename U = SumFixedTraits<T>,
              // typename V = SumPolicy
              template <class, class> class V = SumPolicy>
    auto function(const T* begin, const T* end)
    {
        // using value_type = typename U::value_type;
        // value_type sum = U::initValue();
        typename U::value_type sum = U::initValue();

        for (;;)
        {
            V<typename U::value_type, T>::algorithm(sum, *begin); // T为数组成员类型，U为固定萃取类模板
            // sum += (*begin);
            if (begin == end) break;
            ++begin;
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

    // std::cout << _nmsp1::function<int>(arr, arr + 2) << std::endl;
    // std::cout << _nmsp1::function<int>(longArr, longArr + 2) << std::endl;
    // std::cout << _nmsp1::function<char>(charArr, charArr + 2) << std::endl;
    // std::cout << _nmsp1::function<double>(dbArr, dbArr + 2) << std::endl;

    std::cout << _nmsp1::function<char, _nmsp1::MinFixedTraits<char>, _nmsp1::MinaPolicy>(charArr, charArr + 2) << std::endl;
    return 0;
}
