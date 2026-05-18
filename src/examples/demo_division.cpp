#include <iostream>
using namespace std;

int main() {
    int sum = 437;
    int count = 5;
    
    // 不转换：整数除法
    double avg1 = sum / count;
    
    // 转换后：浮点数除法
    double avg2 = static_cast<double>(sum) / count;
    
    cout << "不转换的结果: " << avg1 << endl;
    cout << "转换后的结果: " << avg2 << endl;
    
    return 0;
}
