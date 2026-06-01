#include <iostream>
#include <stdexcept>

using namespace std;

int main() {
    int arr[] = {10, 20, 30};
    int size = sizeof(arr) / sizeof(arr[0]);
    int index;

    cout << "请输入要访问的下标 (0-" << size - 1 << "): ";
    cin >> index;   // ← 用户输入

    try {
        if (index < 0 || index >= size) {
            throw out_of_range("错误：数组下标越界");
        }
        cout << "arr[" << index << "] = " << arr[index] << endl;
    } catch (const out_of_range& e) {
        cout << "捕获异常：" << e.what() << endl;
    }

    return 0;
}
