#include <iostream>
#include <list>
#include <typeinfo>
#include <vector>

/**
 * (3) 通过容器（数组）类型萃取元素类型范例
 * (3.1) 用GetEleType类模板进行常规实现
 * (3.2) 引入函数模板PrintEleType
 * (3.3) GetEleType类模板改进
 */
namespace _nmsp1
{
    template <typename T>
    struct GetEleType;

    template <typename T>
    struct GetEleType<std::vector<T>>
    {
        using type = T;
    };

    template <typename T>
    struct GetEleType<std::list<T>>
    {
        using type = T;
    };

    template <typename T, size_t SIZE>
    struct GetEleType<T[SIZE]> // 萃取出数组元素个数
    {
        using type = T;
        static const std::size_t size = SIZE;
    };

    template <typename T>
    void PrintEleType(const T& container)
    {
        std::cout << typeid(_nmsp1::GetEleType<T>::type).name() << std::endl;
    }
} // namespace _nmsp1

namespace _nmsp2
{
    template <typename T>
    struct GetEleType
    {
        using type = typename T::value_type; // 针对容器
    };

    template <typename T, size_t SIZE>
    struct GetEleType<T[SIZE]> // 萃取出数组元素个数
    {
        using type = T;
        static const std::size_t size = SIZE;
    };

    // 别名模板
    template <typename T>
    using EleType = typename GetEleType<T>::type;

    template <typename T>
    void PrintEleType(const T& container)
    {
        std::cout << typeid(EleType<T>).name() << std::endl;
    }
} // namespace _nmsp2

int main(int argc, char const* argv[])
{
    // std::cout << typeid(_nmsp1::GetEleType<std::vector<double>>::type).name() << std::endl;
    // std::cout << typeid(_nmsp1::GetEleType<std::list<int>>::type).name() << std::endl;
    // std::cout << typeid(_nmsp1::GetEleType<float[15]>::type).name() << std::endl;
    // std::cout << _nmsp1::GetEleType<float[15]>::size << std::endl;

    // std::vector<double> mydblvec;
    // _nmsp1::PrintEleType(mydblvec);

    // std::list<int> myintlist;
    // _nmsp1::PrintEleType(myintlist);

    // float myfloatarr[15];
    // _nmsp1::PrintEleType(myfloatarr);

    std::vector<double> mydblvec;
    _nmsp2::PrintEleType(mydblvec);

    std::list<int> myintlist;
    _nmsp2::PrintEleType(myintlist);

    float myfloatarr[15];
    _nmsp2::PrintEleType(myfloatarr);
    return 0;
}