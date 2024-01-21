#include <iostream>
#include <map>

/**
 * 九、别名模板与成员别名模板
 *  别名模板 = "Alias Template"，c++11新标准中引入的，引入的目的不但能简化书写，而且可以达到一些通过其他手段难以达到的效果。
 */
namespace class_template_9 {
    template<typename T>
    using str_map_t = std::map<std::string, T>;

    template<typename T>
    class A {
        template<typename W>
        using str_map_t = std::map<std::string, W>;
    public:
        str_map_t<int> map;
    };
}

int main() {
    class_template_9::str_map_t<int> mapt;
    mapt.insert({"first", 10});
    mapt.insert({"second", 12});

    class_template_9::A<int> obj;
    obj.map.insert({"first", 11});
    obj.map.insert({"second", 13});
    return 0;
}