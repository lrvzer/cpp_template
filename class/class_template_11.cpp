#include <iostream>
#include <vector>
#include <list>

/**
 * 十一、共用体模板（联合模板）Union Template
 * 可以把联合理解成一种类类型（不要理解成类），联合也支持模板化
 */
namespace class_template_11 {
    template<typename T, typename U>
    union my_uni {
        T car_num; // 轿车编号，4字节
        U car_type; // 轿车类型，1字节
        U car_name[60]; // 轿车名，60字节
    };
}

int main() {
    class_template_11::my_uni<int, char> myu;
    myu.car_num = 156;
    std::cout << myu.car_num << std::endl;
    return 0;
}