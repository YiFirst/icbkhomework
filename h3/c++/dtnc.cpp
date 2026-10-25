#include <iostream>
int main() {
    int* p = new int(42);          // new：向系统要内存，并构造 int
    std::cout << *p << '\n';       // 输出 42
    *p = 100;                      // 修改堆上的值
    std::cout << *p << '\n';       // 输出 100
    delete p;                      // delete：析构 + 把内存还回去
    p = nullptr;                   // 防止野指针
}