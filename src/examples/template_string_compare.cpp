#include <iostream>
#include <string>

using namespace std;

template <typename T>
T maxValue(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    // 测试1：直接传字符串字面量
    cout << "const char* 比较结果: " << maxValue("apple", "banana") << endl;
    
    // 测试2：显式构造 string
    cout << maxValue(string("apple"), string("banana")) << endl;
    
    // 测试3：看字面量到底是什么类型
    auto s1 = "apple";
    auto s2 = "banana";
    cout << "typeid of apple:   " << typeid(s1).name() << endl;
    cout << "typeid of banana:  " << typeid(s2).name() << endl;
    
    return 0;
}
