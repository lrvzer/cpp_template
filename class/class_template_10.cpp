#include <iostream>
#include <vector>
#include <list>

/**
 * 十、模板模板参数（Template Template Parameters）
 *    让模板参数本身成为模板
 *    a.int：类型，简单类型/内部类型
 *    b.vector、list：C++标准库中的容器，是类模板（类名），vector<int>或者list<double>就属于模板被实例化了的参数，称为类型（类类型）
 */
namespace class_template_10 {
    // T：类型参数模板，代表容器中元素类型
    // Container：代表的不是一个类型（不能是一个类型模板），而是一个类模板
    // Container不叫做类型模板参数，而叫做模板模板参数，表示这个模板参数本身又是一个模板
    template<
            typename T,
//            typename Container = std::vector // error
//            template<class> class Container = std::vector
            template<typename W> typename Container = std::vector // W可以省略
    >
    class MyClass1 {
    public:
        Container<T> myc;
    public:
        void func();

        MyClass1() {
            for (int i = 0; i < 10; ++i) {
                myc.push_back(i); // 是否正确取决于实例化该类模板时所提供的模板参数类型
            }
        }
    };

    template<typename T,
            template<typename> typename Container
    >
    void MyClass1<T, Container>::func() {
        std::cout << "void MyClass1<T, Container>::func()" << std::endl;
    }

    template<
            template<typename W, W *point> typename Container = std::vector
    >
    class MyClass2 {
//        W *m_p; // 错误：不可以在这里使用w（w叫做：模板模板参数Container的模板参数）
    };

    template<
//            template<typename> typename Container = std::vector
            template<typename> typename = std::vector  // Container如果在类中没有使用，可以直接省略
    >
    class MyClass3 {
    };
}

int main() {
    class_template_10::MyClass1<double, std::list> mylistobj2; // double是容器中的元素类型，std::list是容器类型
    mylistobj2.func();
    return 0;
}