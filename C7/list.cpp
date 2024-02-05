#include <iostream>
#include <list>
#include <vector>

/***
 * STL标准模板库代码-list以及迭代器、find_if
 * 1. list容器简单实现
 * (1.1) 基础代码
 */

namespace _nmsp1
{
    template <typename T>
    struct mylist_node
    {
        explicit mylist_node(const T& x) : data(x) {}

        mylist_node* next;
        mylist_node* prev;
        T data;
    };

    template <typename T>
    struct mylist_iterator
    {
        // 为防止隐式转换导致隐含的错误，构造函数全部用explicit修饰
        explicit mylist_iterator();

        explicit mylist_iterator(mylist_node<T>* tmpnode) : node(tmpnode) {}

        T& operator*()
        {
            return node->data;
        }

        mylist_iterator& operator++() // 前置++，遍历的时候提倡使用前置++（避免产生临时对象）
        {
            node = node->next;
            return *this;
        }

        mylist_iterator operator++(int) // 后置++
        {
            mylist_iterator tmp(*this);
            tmp.node = node->next;
            // node = node->next; // 也可以写成 ++*this
            return tmp;
        }

        bool operator!=(const mylist_iterator& tmpobj)
        {
            return node != tmpobj.node;
        }

        bool operator==(const mylist_iterator& tmpobj)
        {
            return node == tmpobj.node;
        }

        mylist_node<T>* node; // 定义指向容器中元素的指针
    };

    template <typename T>
    class mylist
    {
    public:
        using iterator = mylist_iterator<T>; // 迭代器类型

    public:
        explicit mylist()
        {
            // head = new mylist_node<T>(); 直接使用会报错
            void* point = new char[sizeof(mylist_node<T>)];
            head = reinterpret_cast<mylist_node<T>*>(point);
            head->next = head;
            head->prev = head;
        }

        ~mylist()
        {
            clear();
            delete (void*)head;
            head = nullptr;
        }

    public:
        iterator begin()
        {
            return iterator(head->next);
        }

        iterator end()
        {
            return iterator(head);
        }

    public:
        void push_back(const T& tmpelem)
        {
            mylist_node<T>* pnewnode = new mylist_node<T>(tmpelem);
            if (head->next == head) // empty list
            {
                pnewnode->next = head;
                pnewnode->prev = head;

                head->next = pnewnode;
                head->prev = pnewnode;
            }
            else
            {
                pnewnode->next = head;
                pnewnode->prev = head->prev;

                // pnewnode->prev->next = pnewnode;
                head->prev->next = pnewnode;
                head->prev = pnewnode;
            }
        }

        void clear()
        {
            if (head->next != head)
            {
                mylist_node<T>* currentNode = head->next;
                while (currentNode != head)
                {
                    mylist_node<T>* pNode = currentNode->next;
                    delete currentNode; // 释放当前节点所指向的内存
                    currentNode = pNode;
                }
            }
        }

    private:
        mylist_node<T>* head;
    };

    class A
    {
    public:
        explicit A(int tmpi) : m_i(tmpi) {}

        // operator==
        int m_i;
    };
} // namespace _nmsp1

namespace _nmsp2
{
    template <typename T, typename U>
    T my_find_if(T first, T last, U funcobj)
    {
        for (; first != last; ++first)
        {
            if (funcobj(*first))
            {
                break;
            }
        }
        return first;
    }
} // namespace _nmsp2

int main(int argc, char const* argv[])
{
#if WIN
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    // std::list<int> msgList;
    // msgList.push_back(1);  // 1
    // msgList.push_front(2); // 2 1
    // msgList.push_back(3);  // 2 1 3
    // for (std::list<int>::iterator pos = msgList.begin(); pos != msgList.end(); ++pos)
    // {
    //     std::cout << *pos << std::endl;
    // }

    _nmsp1::mylist<_nmsp1::A> msgList;

    // if (msgList.begin() != msgList.end())
    // {
    //     std::cout << "not empty" << std::endl;
    // }

    // if (msgList.begin() == msgList.end())
    // {
    //     std::cout << "is empty" << std::endl;
    // }

    // msgList.push_back(_nmsp1::A(2));
    // msgList.push_back(_nmsp1::A(1));
    // msgList.push_back(_nmsp1::A(3));

    // for (_nmsp1::mylist<_nmsp1::A>::iterator pos = msgList.begin(); pos != msgList.end(); ++pos)
    // {
    //     std::cout << (*pos).m_i << std::endl;
    // }

    std::vector<int> a = { 1, 2, 3, 4, 5 };
    auto ret = _nmsp2::my_find_if(a.begin(), a.end(), [](int val) -> bool
                                  {
                        if (val > 0) return true;
                        return false; });

    if (ret != a.end())
        std::cout << (*ret) << std::endl;
    return 0;
}