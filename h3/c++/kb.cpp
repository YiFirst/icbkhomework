#include <iostream>
#include <cstdlib> // malloc 和 free 需要这个头文件

class House 
{
public:
    // 1. 普通构造函数
    House(int area) : Area(area), pKey(nullptr)
    {
        pKey = malloc(area);
        std::cout << "【创建】房子造好了，面积: " << Area << "，分配的钥匙(地址): " << pKey << std::endl;
    }

    // 2. 拷贝构造函数（也就是图片中红色的代码，深拷贝）
    // 这里的 A 代表传进来的老房子
    House(const House& A) : Area(A.Area), pKey(nullptr)
    {
        pKey = malloc(A.Area); // 关键：自己重新申请一块新内存
        std::cout << "【拷贝】照着老房子盖新房，面积: " << Area << "，新配的钥匙(地址): " << pKey << std::endl;
    }

    // 3. 析构函数
    ~House()
    {
        free(pKey); // 把钥匙对应的地皮还给系统
        std::cout << "【销毁】房子拆了，退还地皮地址: " << pKey << std::endl;
    }

    // 4. 成员函数
    void Where() const
    {
        std::cout << "Hello, I live in " << pKey << std::endl;
    }

private:
    void* pKey;  // 指向实际的房子（内存地址）
    int Area;    // 房子面积
};

int main() 
{
    std::cout << "--- 开始步骤 1 ---" << std::endl;
    House A(100); // 创建对象 A，调用普通构造函数

    std::cout << "\n--- 开始步骤 2 ---" << std::endl;
    House B(A);   // 用 A 创建 B，调用拷贝构造函数（深拷贝）

    std::cout << "\n--- 检查结果 ---" << std::endl;
    A.Where();
    B.Where();

    std::cout << "\n--- 程序即将结束，开始销毁对象 ---" << std::endl;
    return 0;
}