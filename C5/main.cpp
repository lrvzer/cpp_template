#include <iostream>

/**
 * 第一节 萃取技术及fixed traits（固定萃取）演示
 */
namespace _nmsp1
{
    /**
     * 计算数组中元素的和值
     */
    template <typename T>
    T function(const T* begin, const T* end)
    {
        T sum{}; // 零初始化，如果数值型变量被初始化为0，如果是指针型变量被初始化为nullptr，bool类型变量被初始化为false
        for (;;)
        {
            sum += (*begin);
            if (begin == end) break;
            begin++;
        }
        return sum;
    }
} // namespace _nmsp1

int main(int argc, char const* argv[])
{
    int arr[] = { 10, 12 };
    char charArr[] = "abc";
    int sum = _nmsp1::function<int>(arr, arr + 1);
    std::cout << sum << std::endl;
    return 0;
}