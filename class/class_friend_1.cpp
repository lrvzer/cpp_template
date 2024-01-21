#include <iostream>

/**
 * 类模板中的友元
 * 1.让类模板的某个实例成为友元
 */

namespace class_template_friend {
    template<typename U>
    class B;

    template<typename T>
    class A {
        friend class B<long>;

    private:
        int data;
    };

    template<typename U>
    class B {
    public:
        void callBAF() {
            A<int> aTmp;
            aTmp.data = 5;
            std::cout << aTmp.data << std::endl;
        }
    };
}

int main() {
    class_template_friend::B<long> bo;
    bo.callBAF();
    return 0;
}