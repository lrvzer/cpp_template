#include <iostream>

/**
 * 六、成员函数模板
 *  (6.1) 基本概念、构造函数模版
 *      a.类模板中的成员函数，只有源程序代码中出现调用这个成员函数的代码时，这些成员函数才会出现在一个实例化了的类模板中
 *      b.类模板中的成员函数模板，只有源程序代码中出现调用这个成员函数模板的代码时，这些成员函数模板的具体实例才会出现在一个实例化了的类模板中
 *      c.不支持虚成员函数模板，因为虚函数表(VTBL)的大小是固定的
 *        原因：如果允许虚函数模板，则每次用新的参数类型调用该虚函数模板时，就必须给对应的虚函数表再增加一项，
 *             这意味着只有链接程序才能去构造虚函数表，并在表中设置有关函数，因此，成员函数模板决不能是虚函数。
 *        类模板中可以有普通的虚成员函数（虚函数），普通成员函数如果不被调用的情况下不会被实例化，
 *        但是，对于虚函数，不管是否被调用，编译器都会把他实例化出来，因为编译器要创建虚函数表(VTBL)，该表中的每个具体表项都对应一个虚函数地址，
 *        所以编译器必然得把所有虚函数实例化出来
 *
 * (6.2) 拷贝构造函数模板与拷贝赋值运算符模板
 *       拷贝构造函数模板永远不可能成为拷贝构造函数；
 *       编译器不会调用拷贝构造函数模板来代替拷贝构造函数；
 *       拷贝构造函数模板调用时机：当类型不同（同一个类模板A实例化出来的，如A<double>和A(float)）的两个对象，用一个拷贝构造另一个时。
 * (6.3) 特化
 *       有的称：目前的C++标准不允许在类模板之外全特化一个未被特化的类模板的成员函数
 */
namespace class_template_6 {
    template<typename T1>
    class A {
    public:
        // 拷贝构造函数模板
        template<typename U>
        A(const A<U> &other) {
            std::cout << "A(const A<U> &other)\n";
        }

        A(const A<T1> &other) {
            std::cout << "A(const A<U> &other)\n";
        }

        // 拷贝赋值运算符模板
        template<class U>
        A<T1> &operator=(const A<U> &other) {
            std::cout << "A<T1> &operator=(const A<U> &other)\n";
            return *this;
        }

        A<T1> &operator=(const A<T1> &other) {
            std::cout << "A<T1> &operator=(const A<T1> &other)\n";
            return *this;
        }

    public:
        template<typename T2>
        A(T2 val1, T2 val2);

        A(double dv1, double dv2) {
            std::cout << "A(double dv1, double dv2)\n";
        }

        A(T1 tv1, T1 Tv2) {
            std::cout << "A(T1 tv1, T1 Tv2)\n";
        }

    public:
//        template<typename T3>
//        void myft(T3 tmpt) {
//            std::cout << tmpt << std::endl;
//        }

        template<typename T3, typename T4>
        void myft(T3 tmpt, T4 tmpt2) {
            std::cout << "void myft(T3 tmpt, T4 tmpt2)泛化" << std::endl;
            std::cout << tmpt << std::endl;
            std::cout << tmpt2 << std::endl;
        }

        template<typename T4>
        void myft(int tmpt, T4 tmpt2);
//        {
//            std::cout << "void myft(int tmpt, T4 tmpt2)偏特化" << std::endl;
//            std::cout << tmpt << std::endl;
//            std::cout << tmpt2 << std::endl;
//        }

//        template<>
//        void myft(int tmpt, float tmpt2);
//        {
//            std::cout << "void myft(int tmpt, float tmpt2)偏特化" << std::endl;
//            std::cout << tmpt << std::endl;
//            std::cout << tmpt2 << std::endl;
//        }

        T1 m_ic;
        static constexpr int m_stcvalue = 200;
    };

    // 类外实现类模板的构造函数模板
    template<typename T1>
    template<typename T2>
    A<T1>::A(T2 val1, T2 val2) {
        std::cout << "A<T1>::A(T2 val1, T2 val2)" << std::endl;
    }

    // 类外实现
    template<typename T1>
    template<typename T4>
    void A<T1>::myft(int tmpt, T4 tmpt2) {
        std::cout << "void myft(int tmpt, T4 tmpt2)偏特化" << std::endl;
        std::cout << tmpt << std::endl;
        std::cout << tmpt2 << std::endl;
    }

    // 类外实现全特化 error
//    template<typename T1>
//    template<>
//    void A<T1>::myft(int tmpt, float tmpt2) {
//        std::cout << "void myft(int tmpt, float tmpt2)偏特化" << std::endl;
//        std::cout << tmpt << std::endl;
//        std::cout << tmpt2 << std::endl;
//    }

    template<>
    class A<double> {
    public:
        template<typename T3, typename T4>
        void myft(T3 tmpt, T4 tmpt2) {
            std::cout << "A<float>::myft(T3 tmpt, T4 tmpt2)泛化" << std::endl;
            std::cout << tmpt << std::endl;
            std::cout << tmpt2 << std::endl;
        }
    };

    template<>
    void A<double>::myft(int tmpt, float tmpt2) {
        std::cout << "A<float>::myft(int tmpt, float tmpt2)泛化" << std::endl;
        std::cout << tmpt << std::endl;
        std::cout << tmpt2 << std::endl;
    }
}

int main() {
    class_template_6::A<float> a1(11, 12);
    // a1.myft(3);
    class_template_6::A<float> a2(1.1, 2.1);
    class_template_6::A<float> a3(1.1f, 2.1f);
    a3.m_ic = 111.0f;

    class_template_6::A<float> a4(a3); // a3和a4类型相同

    class_template_6::A<int> a5(a3);

    a4 = a3;
    a5 = a3;

    a5.myft(1, "string");
    a5.myft(3, 2);
    a5.myft(3, 2.0);

    class_template_6::A<double> a6;
    a6.myft(10, 1.0f);
    return 0;
}