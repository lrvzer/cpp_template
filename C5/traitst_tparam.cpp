#include <iostream>

#ifdef WIN32
typedef long long __int64_t;
#endif

/***
 * (5.4) 将trait类模板用作模板参数
 */
namespace _nmsp1
{
    template <typename T>
    struct SumFixedTraits;

    template <>
    struct SumFixedTraits<char>
    {
        using sumT = int;

        static sumT initValue()
        {
            return 0;
        }
    };

    template <>
    struct SumFixedTraits<int>
    {
        using sumT = __int64_t;

        static sumT initValue()
        {
            return 0;
        }
    };

    template <>
    struct SumFixedTraits<double>
    {
        using sumT = double;

        static sumT initValue()
        {
            return 0.0;
        }
    };

    template <typename T, typename U = SumFixedTraits<T>>
    auto function(const T* begin, const T* end)
    {
        // using SumT = typename U::sumT;
        // SumT sum = U::initValue();
        typename U::sumT sum = U::initValue();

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
