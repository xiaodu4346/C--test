#include <iostream>
#include <fstream>
#include <typeinfo>

using namespace std;

int main() {
    // 1. 看 ios::app 的类型名称
    cout << "类型名: " << typeid(ios::app).name() << endl;
    
    // 2. 看它的具体数值
    cout << "ios::app  = " << ios::app << endl;
    cout << "ios::out  = " << ios::out << endl;
    cout << "ios::in   = " << ios::in << endl;
    cout << "ios::trunc= " << ios::trunc << endl;
    cout << "ios::binary=" << ios::binary << endl;
    
    // 3. 看组合后的值
    cout << "app | binary = " << (ios::app | ios::binary) << endl;
    
    // 4. 用 sizeof 看它占几个字节
    cout << "sizeof(ios::app) = " << sizeof(ios::app) << " 字节" << endl;
    
    // 5. 转成二进制看看每一位
    int val = ios::app;
    cout << "ios::app 的二进制: ";
    for (int i = 7; i >= 0; --i) {
        cout << ((val >> i) & 1);
    }
    cout << endl;
    
    return 0;
}
