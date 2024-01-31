#include <boost/type_index.hpp>
#include <iostream>
#include <typeinfo>

/**
 * (6) 退化（decay）技术
 *     对于const int类型，int类型就是一种退化表现
 *     const修饰符、&、&&修饰符被丢弃，数组类型变成指针类型，函数名变成了函数指针等，都是类型上的退化表现
 *     std::decay类模板作用就是把类型退化掉（把类型中的修饰符丢弃掉）
 */
template <typename T>
void func(T tmprv)
{
    std::cout << "-------strat-------" << std::endl;
    using boost::typeindex::type_id_with_cvr;
    std::cout << "T=" << type_id_with_cvr<T>().pretty_name() << std::endl;                   // 显示T类型
    std::cout << "tmprv=" << type_id_with_cvr<decltype(tmprv)>().pretty_name() << std::endl; // 显示tmprv类型
    std::cout << "--------end--------" << std::endl;
}

extern int g_array[];

namespace _nmsp1
{
    template <typename T>
    struct RemoveConst
    {
        using type = T;
    };

    template <typename T>
    struct RemoveConst<const T>
    {
        using type = T;
    };

    template <typename T>
    using RemoveConst_T = typename RemoveConst<T>::type;

    template <typename T>
    struct RemoveReference
    {
        using type = T;
    };

    template <typename T>
    struct RemoveReference<T&>
    {
        using type = T;
    };

    template <typename T>
    struct RemoveReference<T&&>
    {
        using type = T;
    };

    template <typename T>
    using RemoveReference_T = typename RemoveReference<T>::type;

    template <typename T>
    struct RemoveCR : RemoveConst<RemoveReference_T<T>>
    {
    };

    template <typename T>
    using RemoveCR_T = typename RemoveCR<T>::type;

    // template <typename T>
    // using RemoveCR_T = typename RemoveConst_T<typename RemoveReference_T<T>>;

    template <typename T>
    struct Decay : RemoveCR<T>
    {
    };

    // 有边界数组转换成指针
    template <typename T, std::size_t SIZE>
    struct Decay<T[SIZE]>
    {
        using type = T*;
    };

    // 函数名变成函数指针
    template <typename T, typename... Args>
    struct Decay<T(Args...)>
    {
        using type = T (*)(Args...);
    };

    // 无边界数组转换成指针
    template <typename T>
    struct Decay<T[]>
    {
        using type = T*;
    };

    template <typename T>
    using Decay_T = typename Decay<T>::type;

    void func()
    {
    }

    void testFunc2()
    {
        std::cout << "testFunc2" << std::endl;
    }
} // namespace _nmsp1

int main(int argc, char const* argv[])
{
    // const int a = 16;
    // const int& b = a;
    // const int&& c = 18;
    // int arr[5] = { 1, 2, 3, 4, 5 };

    // func(a);            // int
    // func(b);            // int
    // func(c);            // int
    // func(arr);          // int *
    // func(_nmsp1::func); // void (*)(void)

    // std::decay<const int&>::type nb = 26;
    // std::cout << "nb type: " << typeid(nb).name() << std::endl;

    //_nmsp1::RemoveCR_T<const int&&> rcrobj;
    // std::cout << "rcrobj type: " << typeid(rcrobj).name() << std::endl;

    // int arr[5] = { 1, 2, 3, 4, 5 };
    // _nmsp1::Decay<decltype(arr)>::type myarray;
    // std::cout << "myarray type: " << typeid(myarray).name() << std::endl;

    // _nmsp1::Decay<decltype(g_array)>::type myarray2;
    // std::cout << "myarray2 type: " << typeid(myarray2).name() << std::endl;

    // void (*p)() = _nmsp1::testFunc2;
    // p();

    // _nmsp1::Decay<decltype(_nmsp1::testFunc2)>::type rfunc;
    _nmsp1::Decay_T<decltype(_nmsp1::testFunc2)> rfunc;
    std::cout << "rfunc type: " << typeid(rfunc).name() << std::endl;

    rfunc = _nmsp1::testFunc2; // 给函数指针赋值
    rfunc();
    return 0;
}
