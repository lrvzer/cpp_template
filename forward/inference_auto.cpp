#include <boost/type_index.hpp>
#include <initializer_list>
#include <iostream>

/**
 * (3) auto类型常规推断：用于变量的自动类型推断
 *     声明变量的时候，根据变量初始化的类型自动为此变量选择匹配的类型，不需要程序员显式的指定类型。
 *	   auto的特点如下
 *     (a) auto的自动推断发生在编译期间
 *     (b) auto定义变量必须立即初始化，这样编译器才能推断出他的实际类型，编译器才能确定auto类型以及整个变量的类型
 *         然后在编译期间就可以用真正的类型替换掉auto这个类型占位符
 *     (c) auto的使用比较灵活，可以和指针、引用、const等限定符结合使用
 *
 * (3.1) 传值方式（非指针，非引用）：会抛弃引用、const等限定符
 * (3.2) 指针或者引用类型：不会抛弃const限定符，但是会抛弃引用
 * (3.3) 万能引用类型：与函数模板类型推断万能引用的情形完全相同
 */
template <typename T>
void func(const T& tmprv) {
    std::cout << "-------strat-------" << std::endl;
    using boost::typeindex::type_id_with_cvr;
    std::cout << "T=" << type_id_with_cvr<T>().pretty_name() << std::endl;                   // 显示T类型
    std::cout << "tmprv=" << type_id_with_cvr<decltype(tmprv)>().pretty_name() << std::endl; // 显示tmprv类型
    std::cout << "--------end--------" << std::endl;
}

int main() {

    auto x1 = 27;        // auto=int, x1=int
    const auto x2 = x1;  // auto=int, x2=int const
    const auto& x3 = x1; // auto=int, x3=int const&   // const auto& x3为引用类型
    auto x4 = x3;        // auto=int, x4=int

    // using boost::typeindex::type_id_with_cvr;
    // std::cout << "x4=" << type_id_with_cvr<decltype(x3)>().pretty_name() << std::endl;

    func(x3);             // T=int, tmprv=int const&
    auto& x5 = x3;        // auto=const int, x5=int const&
    const auto* xp = &x1; // auto=int, xp=int const*
    auto* xp2 = &x1;      // auto=int, xp3=int
    auto xp3 = &x1;       // auto=int*, xp3=int*

    auto&& wnyy0 = 2;
    auto&& wnyy1 = x1;
    auto&& wnyy2 = x3;
    return 0;
}