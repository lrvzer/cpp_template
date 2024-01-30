#include <iostream>
#include <list>
#include <typeinfo>
#include <vector>

/**
 * (4) 引用类型的移除和增加
 * (4.1) 引用类型的移除
 * (4.2) 引用类型的增加：根据给定的类型来创建一个左值或者右值引用
 *       std::add_lvalue_reference类模板，给进来一个类型，返回类型对应的左值引用类型
 *       std::add_rvalue_reference类模板，给进来一个类型，返回类型对应的右值引用类型
 *       std::is_lvalue_reference
 *       std::is_rvalue_reference
 */
namespace _nmsp1
{
    template <class T1, class T2>
    void print_is_same()
    {
        std::cout << "T1类型为: " << typeid(T1).name() << std::endl;
        std::cout << "T2类型为: " << typeid(T2).name() << std::endl;
        std::cout << "T1类型和T2类型是否相等: " << std::is_same<T1, T2>() << std::endl;
    }
} // namespace _nmsp1

namespace _nmsp2
{
    template <class T>
    struct RemoveReference
    {
        using type = T;
    };

    template <class T>
    struct RemoveReference<T&>
    {
        using type = T;
    };

    template <class T>
    struct RemoveReference<T&&>
    {
        using type = T;
    };

    template <class T>
    using RemoveReference_T = typename RemoveReference<T>::type;

} // namespace _nmsp2

namespace _nmsp3
{
    template <typename T>
    struct AddLValueReference
    {
        using type = T&; // 引用折叠：有左值引用，结果必然为左值引用
    };

    template <typename T>
    using AddLValueReference_T = typename AddLValueReference<T>::type; // 可简化为 template <typename T> using AddLValueReference_T = T&;

    template <typename T>
    struct AddRValueReference
    {
        using type = T&&;
    };

    template <typename T>
    using AddRValueReference_T = typename AddRValueReference<T>::type;

} // namespace _nmsp3

int main(int argc, char const* argv[])
{
    // std::remove_reference<int>::type a;
    // std::remove_reference<int&>::type b;
    // std::remove_reference<int&&>::type c;

    // _nmsp1::print_is_same<decltype(a), decltype(b)>();
    // _nmsp1::print_is_same<decltype(a), decltype(c)>();

    // _nmsp2::RemoveReference_T<int> a;
    // _nmsp2::RemoveReference_T<int&> b;
    // _nmsp2::RemoveReference_T<int&&> c;

    // int a = 5;
    // std::add_lvalue_reference<decltype(a)>::type b = a;  // int&
    // std::add_rvalue_reference<decltype(a)>::type c = 16; // int&&

    // using btype = std::add_lvalue_reference_t<decltype(a)>;
    // using ctype = std::add_rvalue_reference_t<decltype(a)>;

    // std::cout << std::is_lvalue_reference<btype>::value << std::endl;
    // std::cout << std::is_rvalue_reference<ctype>::value << std::endl;

    // std::add_rvalue_reference_t<int&> e = a;   // int&
    // std::add_rvalue_reference_t<int&&> f = 10; // int&&

    int anew = 15;
    int&& cnew = 15;
    _nmsp3::AddLValueReference_T<decltype(anew)> bnew = anew; // int&
    _nmsp3::AddLValueReference_T<decltype(cnew)> dnew = cnew; // int&

    _nmsp3::AddRValueReference_T<decltype(bnew)> enew = anew; // int&
    _nmsp3::AddRValueReference_T<decltype(cnew)> enew = 111;  // int&&
    return 0;
}