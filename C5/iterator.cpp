#include <iostream>
#include <list>
#include <typeinfo>
#include <vector>

/**
 * (2) 迭代器范例
 * 输出型迭代器：struct output_iterator_tag
 * 输入型迭代器：struct input_iterator_tag
 * 前向迭代器：struct forward_iterator_tag
 * 双向迭代器：struct bidirectional_iterator_tag
 * 随机访问迭代器：struct random_access_iterator_tag
 *
 * vector容器 - 随机访问迭代器
 * list容器 - 双向迭代器
 *
 * (1) 在容器中，标识出所属迭代器的种类
 * (2) fixed traits类模板，iterator_traits的实现
 */
namespace _nmsp1
{
    void _display_category(std::output_iterator_tag mytag)
    {
        std::cout << "output_iterator_tag" << std::endl;
    }

    void _display_category(std::input_iterator_tag mytag)
    {
        std::cout << "input_iterator_tag" << std::endl;
    }

    void _display_category(std::forward_iterator_tag mytag)
    {
        std::cout << "forward_iterator_tag" << std::endl;
    }

    void _display_category(std::bidirectional_iterator_tag mytag)
    {
        std::cout << "bidirectional_iterator_tag" << std::endl;
    }

    void _display_category(std::random_access_iterator_tag mytag)
    {
        std::cout << "random_access_iterator_tag" << std::endl;
    }

    template <typename T>
    void display_category(T iter)
    {
        typename std::iterator_traits<T>::iterator_category cagy;
        _display_category(cagy);

        if (typeid(typename std::iterator_traits<T>::iterator_category) == typeid(std::random_access_iterator_tag))
        {
            std::cout << "find random_access_iterator_tag\n";
        }
    }

    // ---------------------------------
    class _List_iterator
    {
    public:
        using iterator_category = std::bidirectional_iterator_tag; // 代表
        // ...
    };

    template <class T>
    class List
    {
    public:
        using iterator = _List_iterator;
        // ...
    };

    // ---------------------------------
    class _Vector_iterator
    {
    public:
        using iterator_category = std::random_access_iterator_tag; // 代表
        // ...
    };

    template <class T>
    class Vector
    {
    public:
        using iterator = _Vector_iterator;
        // ...
    };

    // ---------------------------------
    template <typename IterT> // IterT迭代器类型
    struct iterator_traits
    {
        using iterator_category = typename IterT::iterator_category;
        // ...
    };
} // namespace _nmsp1

int main(int argc, char const* argv[])
{
    /**
     * _nmsp1::display_category(std::vector<int>::iterator());
     * (1) 实参std::vector<int>::iterator()创建了一个临时的_Vector_iterator类对象
     *     _nmsp1::display_category类模板中的T，被推断为_Vector_iterator类型
     * (2) _nmsp1::display_category中typename std::iterator_traits<T>::iterator_category cagy;
     *     等价于 std::iterator_traits<_Vector_iterator>::iterator_category cagy;
     * (3) 在std::iterator_traits类模板定义中，存在using iterator_category = typename _Iter::iterator_category;
     *     等价于 iterator_category = _Vector_iterator::iterator_category
     * (4) 根据_Vector_iterator中存在using iterator_category = random_access_iterator_tag;
     *     所以_Vector_iterator::iterator_category等价于random_access_iterator_tag
     * 所以，最终 std::iterator_traits<T>::iterator_category cagy; 等价于 random_access_iterator_tag cagy;
     */
    _nmsp1::display_category(std::vector<int>::iterator());
    _nmsp1::display_category(std::list<int>::iterator());
    return 0;
}
