#include <iostream>

/**
 * 八、变量模板与成员变量模板
 *    变量模板：Variable Template，C++14标准中引入的（一般放在.h头文件中）
 *    三种零初始化
 *      1.T t = T()
 *      2.T t = {}
 *      3.T t = T{}
 *    (8.1) 变量模板的特化
 *      1) 变量模板的全特化
 *         变量模板特化的时候，并不需要正在特化的类型（double）与变量模板的类型（char）保持一致
 *      2) 变量模板的偏特化
 *    (8.2) 默认模板参数
 *    (8.3) 非类型模版参数
 *    (8.4) 变量模板的另一种形式
 *    (8.5) 成员变量模板
 */
namespace class_template_8 {
    template<typename T>
    T g_var{}; // 写成T g_var = 0也不会出现语法错误，但该写法一般只适合数值类型
    // {}是一种对变量的初始化，叫零初始化

    // 变量模板特化的时候，并不需要正在特化的类型（double）与变量模板的类型（char）保持一致
    template<>
    char g_var<double>{};

    // 偏特化
    template<typename T>
    T g_var<T *>{120};
}

namespace class_template_8 {
    //  默认模板参数
    template<typename T = float>
    T g_var_default;
}

namespace class_template_8 {
    // 非类型模版参数
    template<typename T, int value>
    T g_var_arr[value];
}

namespace class_template_8 {
    template<typename T>
    struct B {
        const static T value = {100}; // const也可以写成constexpr，{}也可以不写
    };

    template<typename T>
    int g_var_b = B<T>::value;
}

namespace class_template_8 {
    template<typename T>
    class D {
    public:
        template<class W>
        static W m_tpi; // 静态成员变量模版声明
    };

    template<typename T>
    template<typename W>
    W D<T>::m_tpi = 5;
}

int main() {
    char *p{};
    int q{};
    class_template_8::g_var<float> = 15.6f;
    class_template_8::g_var<int> = 15;
    std::cout << class_template_8::g_var<float> << std::endl;
    std::cout << class_template_8::g_var<int> << std::endl;

    class_template_8::g_var<double> = '2';
    std::cout << class_template_8::g_var<double> << std::endl;

    std::cout << class_template_8::g_var<int *> << std::endl;
    std::cout << class_template_8::g_var<int> << std::endl;

    class_template_8::g_var_default<> = 2.0f; // <>不可省略 等价于g_var_default<float>
    std::cout << class_template_8::g_var_default<> << std::endl;

    for (int i = 0; i < 15; ++i) {
        class_template_8::g_var_arr<int, 15>[i] = i;
    }

    for (int i = 0; i < 15; ++i) {
        std::cout << class_template_8::g_var_arr<int, 15>[i] << '\t';
    }

    std::cout << '\n' << class_template_8::g_var_b<int> << std::endl;

    std::cout << class_template_8::D<float>::m_tpi<int> << std::endl;
    return 0;
}