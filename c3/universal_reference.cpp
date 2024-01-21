#include <iostream>
/**
 * 3.1 类型区别基本含义
 * 3.2 万能引用
 */
namespace _nmsp1 {
    // void func(const int &abc) {}

//    template<typename T>
//    void func(const T &abc) {} // T(int), abc(const int&)

//    void muFunc(int &&temp) {
//        std::cout << temp << std::endl;
//    }

    template<typename T>
    void muFunc(T &&tmprv) { // 注意&&是属于tmprv类型的一部分，不是T类型的一部分
        tmprv = 12; // 不管tmprv的类型是左值引用还是右值引用，都可以给tmprv赋值，因为tmprv本身是个左值
        std::cout << tmprv << std::endl;
    }
}

/**
 * 3.3 万能引用资格的剥夺与辨认
 * 3.3.1 剥夺：const会剥夺一个引用成为万能引用的资格，被打回原型成右值引用
 * 3.3.2 辨认
 */
namespace _nmsp3 {
    template<typename T>
    void foo(const T &&rv) { // rv 此时为右值引用
        std::cout << rv << std::endl;
    }

    template<typename T>
    class C {
    public:
        void func(T &&x) {} // 右值引用，func本身没有涉及到类型推断

        template<typename V>
        void foo(V &&v) {}
    };
}

int main() {
//    _nmsp1::func(10);
//    _nmsp1::muFunc(10); // int&&
//    int a = 10;
//    _nmsp1::muFunc(a); // int&
//    std::cout << "a = " << a << std::endl;
//    a = 200;
//    _nmsp1::muFunc(std::move(a));
//    std::cout << "a = " << a << std::endl;


    /* _nmsp3::foo(10);
     int c = 11;
     _nmsp3::foo(std::move(c));*/

    _nmsp3::C<int> mc;
    mc.func(10);
    int cc = 100;
    mc.func(std::move(cc));

    mc.foo(100);
    mc.foo(cc);
    return 0;
}