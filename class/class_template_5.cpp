#include <iostream>

/**
 * 五、非类型模板参数
 *    数字是常量，类型一般也限制在整型、指针类型等
 *    5.1 全局指针不能作为模板参数
 *    5.2 字符串常量也不能作为模板参数
 */
namespace class_template_5 {
    // template <typename T, typename U, size_t size = 8>
    template<typename T, typename U, auto size = 8>
    struct TC {
        T m_arr[size]; // 编译期间就确定了大小
        void foo();
    };

    // template <typename T, typename U, size_t size>
    template<typename T, typename U, auto size>
    void TC<T, U, size>::foo() {
        std::cout << "foo()泛化版本" << std::endl;
    }

    template<const char *p>
    struct TC2 {
        TC2() {
            printf("TC2: p = %s\n", p);
        }
    };

//    const char *g_s = "kkk";
    const char g_s[] = "kkk";

}

int main() {
    class_template_5::TC<double, double> mytc1;
    mytc1.foo(); // foo()泛化版本
    for (size_t i = 0; i < 8; ++i) {
        mytc1.m_arr[i] = static_cast<double>(i);
    }
    std::cout << mytc1.m_arr[7] << std::endl;

    class_template_5::TC<double, double, 18> mytc2;
    mytc2.m_arr[10] = 16.8;
    std::cout << mytc2.m_arr[10] << std::endl;

    class_template_5::TC2<class_template_5::g_s> tc;
    return 0;
}