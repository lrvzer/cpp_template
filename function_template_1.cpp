#include <iostream>

namespace funcT {
    template<typename T>
    T sub(T tv1, T tv2) {
        return tv1 - tv2;
    }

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
    T multi(T value) {
        return value * 2;
    }
}

int main() {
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
    return 0;
}