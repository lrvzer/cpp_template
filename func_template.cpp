#include <iostream>

/**
 * 函数模板
 * (1) template <typename T> / template <class T>
 *     T为类型模板参数，可换成其他标识符
 *     typename可以使用class取代
 *
 * (2) 实例化
 *     用具体的"类型"代替"类型模板参数"的过程就叫做实例化
 *
 *     在编译阶段，编译器会查看函数模板的函数体部分，来确定能否针对某一类型进行函数模板的实例化。
 *     在编译阶段，编译器需要能够找到函数模板的函数体部分
 *
 * (3) 模板参数推断
 *     1) 常规的参数推断
 *        通过<>可以只指定一部分模板参数的类型，另外一部分模板参数的类型可以通过调用时给的实参推断
 *        auto代替函数模板返回类型
 *        decltype
 *     2) 各种推断的比较以及空模板参数列表的推断
 *        自动推断
 *        指定类型模板参数，优先级比自动推断高
 *        指定空模板参数列表<>: 作用就是调用函数模板而不是普通的函数
 */
namespace funcT {
    template<typename T>
    T sub(T tv1, T tv2) { return tv1 - tv2; }

    template<typename T, typename U, typename V>
    V add_v1(T tv1, U tv2) {
        return tv1 + tv2;
    }

    template<typename V, typename T, typename U>
    V add_v2(T tv1, U tv2) {
        return tv1 + tv2;
    }

    template<typename T, typename U>
    auto add_v3(T tv1, U tv2) {
        return tv1 + tv2;
    }

    template<typename T, typename U>
    auto add_v4(T tv1, U tv2) -> decltype(tv1 + tv2) {
        return tv1 + tv2;
    }

    template<typename T>
    T multi(T value) { return value * 2; }
} // namespace funcT

/**
 * (4) 重载
 *     函数（函数模板）名字相同时，参数数量或者参数类型不同
 *     函数模板和普通函数可以同时存在，两者都存在时，编译器优先选择普通函数
 *     如果选择最合适的函数/函数模板，编译器内部有比较复杂的排序规则，规则也在不断地更新
 */
namespace funcT {
    template<typename T>
    void func(T tv) {
        std::cout << "template func(T) called" << std::endl;
    }

    template<typename T>
    void func(T *tv) {
        std::cout << "func(T*) called." << std::endl;
    }

    void func(int tv) { std::cout << "func(int) called." << std::endl; }
} // namespace funcT

/**
 * (5) 特化
 *     泛化：大众化的，常规的。
 *     特化：从泛化版本抽出来的一组子集
 *     全特化：泛化中所有参数都用具体的类型表示
 *            等价于实例化一个函数模板，并不等价于一个函数重载
 *     偏特化
 *          模板参数数量上的偏特化，对于函数模板来讲，不能实现
 *          模板参数范围上的偏特化，对于函数模板来讲，不能实现
 */
namespace funcT {
    template<typename T, typename U>
    void tfunc(T &tmprv, U &tmpuv) {
        std::cout << "tfunc泛化版本" << std::endl;
        std::cout << tmprv << '\n' << tmpuv << std::endl;
    }

// 全特化
    template<>
    void tfunc<int, double>(int &tmprv, double &tmpuv) // <int, double>可省略
    {
        std::cout << "tfunc特化版本" << std::endl;
        std::cout << tmprv << '\n' << tmpuv << std::endl;
    }

// 重载
    template<typename T, typename U>
    void tfunc(const T &tmprv, U &tmpuv) {
        std::cout << "tfunc重载版本" << std::endl;
        std::cout << tmprv << '\n' << tmpuv << std::endl;
    }
} // namespace funcT

/**
 * (6) 缺省参数
 */
namespace funcT {
    int mf_1(int tmp1, int tmp2) { return 1; }

    int mf_2(int tmp1, int tmp2) { return 2; }

    typedef int (*FunType)(int, int);

    template<typename T, typename F = FunType>
    void testFunc(T i, T j, F funcpoint = mf_1) {
        std::cout << funcpoint(i, j) << std::endl;
    }
} // namespace funcT

/**
 * (7) 非类型模板参数
 *     1) 基本概念
 *        模板参数可以是非类型模板参数（普通参数）
 *        C++17支持非类型模板参数为auto类型
 *        指定非类型模板参数的值时，一般给的都是常量。因为编译器在编译的时候就要能够确定非类型模板参数的值
 *        一般允许做非类型模板参数的类型如下：
 *             整型或者枚举类型
 *             指针类型
 *             左值引用类型
 *             auto或者decltype(auto)
 *             其他
 *     2) 比较奇怪的语法
 */
namespace funcT {
    template<typename T, typename U, int val = 100>
// 非类型模板参数val
    auto add_v5(T tv1, T tv2) {
        return tv1 + tv2 + val;
    }

    template<double *dp>
    auto mfc() { std::cout << *dp << std::endl; }

    double g_d = 1.4; // 全局变量

    template<typename, int>
    auto add_v6() { return 11; }

//     template <typename T, typename int value>
//     auto add_v7(T t)
//     {
//         return 11;
//     }
} // namespace funcT

int main() {
    std::cout << funcT::add_v5<int, int, 200>(10, 20) << std::endl;
    funcT::mfc<&funcT::g_d>();
    std::cout << funcT::add_v6<double, 12>() << std::endl;

#if 0
    funcT::testFunc(10, 11);
    funcT::testFunc(10, 11, funcT::mf_2);
#endif

#if 0
    const char *cp = "cpp";
    int i = 12;
    funcT::tfunc(cp, i);

    int a = 10;
    double b = 11.2;
    funcT::tfunc(a, b);

    const int c = 100;
    funcT::tfunc(c, b);
#endif

#if 0
    funcT::func(1.1);
    const char *p = "abc";
    funcT::func(p);
    funcT::func(10);
#endif

#if 0
    int isubv = funcT::sub<int>(3, 5);
    std::cout << "isubv=" << isubv << std::endl; // isubv=-2

    double dsubv = funcT::sub<double>(3.3, 5);
    std::cout << "dsubv=" << dsubv << std::endl; // dsubv=-1.7

    std::cout << "add_v1: " << funcT::add_v1<int, double, double>(15, 17.8) << std::endl; // 32.8
    std::cout << "add_v2: " << funcT::add_v2<double>(15, 17.8) << std::endl;

    std::cout << funcT::multi(15) << std::endl;
    int ret = funcT::multi<int>(16.9);
    std::cout << ret << std::endl;

    auto ret3 = funcT::multi<>(16.9);
    std::cout << ret3 << std::endl;
#endif
    return 0;
}