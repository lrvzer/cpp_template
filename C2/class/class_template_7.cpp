#include <iostream>

/**
 * 七、类/类模板嵌套中的类模板(嵌套)
 */
namespace class_template_7 {
    template<typename T1>
    class A {
    public:
        template<typename U>
        class OtherC {
        public:
            void myfoc() {
                std::cout << "OtherC::myfoc()" << std::endl;
            }

            void myfoc2();
        };
    };

    template<typename T1>
    template<typename U>
    void A<T1>::OtherC<U>::myfoc2() {
        std::cout << "OtherC::myfoc2()" << std::endl;
    }

    template<>
    class A<double> {
    public:
        template<typename U>
        class OtherC {
        public:
            void myfoc();
        };
    };

    template<typename U>
    void A<double>::OtherC<U>::myfoc() {
        std::cout << "OtherC::myfoc()" << std::endl;
    }

}

int main() {
    class_template_7::A<float>::OtherC<int> ao;
    ao.myfoc();
    ao.myfoc2();

    class_template_7::A<double>::OtherC<int> di;
    di.myfoc();
    return 0;
}