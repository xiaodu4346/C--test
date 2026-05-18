/**
 * C++ 水平测试 - 第三阶段：指针与引用
 * 编译命令：g++ test_answer_03.cpp -o test_answer_03
 */

#include <iostream>
#include <cstring>  // 用于字符串操作
using namespace std;

// ========== 题目 1：指针基础 ==========
void question_1() {
    cout << "========== 题目 1：指针基础 ==========" << endl;
    int num = 100;
    int *ptr = &num;
    cout << num << endl;
    cout << &num << endl;
    cout << ptr << endl;
    cout << *ptr << endl;

    *ptr = 200;
    cout << "修改后的num值为:" << *ptr << endl; 
    cout << endl;
}

// ========== 题目 2：指针与数组 ==========
void question_2() {
    cout << "========== 题目 2：指针与数组 ==========" << endl;
    int arr[] = {10, 20, 30, 40, 50};
    int size = sizeof(arr) / sizeof(arr[0]);
    int *ptr = arr;
    int sum = 0;
    
    for (int i = 0; i < size; i++) {
        cout << *ptr << " ";
        sum += *ptr;
        ptr++;   // 每次只移动1位
    }
    cout << endl;
    cout << "指针的元素和是：" << sum << endl;
    cout << endl;
}

// ========== 题目 3：指针传参交换 ==========
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void question_3() {
    cout << "========== 题目 3：指针传参交换 ==========" << endl;
    int x = 10, y = 20;
    cout << "交换前: x = " << x << ", y = " << y << endl;
    swap(&x, &y);   // 指针传参必须传地址！
    cout << "交换后: x = " << x << ", y = " << y << endl;
    cout << endl;
}

// ========== 题目 4：引用基础 ==========
void question_4() {
    cout << "========== 题目 4：引用基础 ==========" << endl;
    int num = 50;
    int &ref = num;
    cout << "num = " << num << ", ref = " << ref << endl;
    cout << "num地址 = " << &num << ", ref地址 = " << &ref << endl;

    ref = 100;
    cout << "修改后 num = " << num << ", ref = " << ref << endl;
    cout << "【引用和指针的区别】引用是别名，不能空，不能改绑定；指针存地址，可以空，可以改指向。" << endl;
    cout << endl;
}

// ========== 题目 5：引用传参交换 ==========
void swapByRef(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void question_5() {
    cout << "========== 题目 5：引用传参交换 ==========" << endl;
    int m = 100, n = 200;
    cout << "交换前: m = " << m << ", n = " << n << endl;
    swapByRef(m, n);
    cout << "交换后: m = " << m << ", n = " << n << endl;
    cout << endl;
}

// ========== 题目 6：动态内存分配 ==========
void question_6() {
    cout << "========== 题目 6：动态内存分配 ==========" << endl;
    int *ptr = new int(42);
    cout << "值：" << *ptr << endl;
    cout << "地址：" << ptr << endl;
    *ptr = 100;
    cout << "修改后值：" << *ptr << endl;
    delete ptr;
    cout << "手动释放是为了防止内存泄漏" << endl;
    cout << endl;
}

// ========== 题目 7：动态数组 ==========
void question_7() {
    cout << "========== 题目 7：动态数组 ==========" << endl;
    int n = 0;
    cin >> n;
    int sum = 0;
    int *ptr = new int[n];
    cout << "请输入" << n << "个整数：" << endl;
    for (int i = 0; i < n; i++) {
        cin >> ptr[i];
        sum += ptr[i];
    }
    cout << "和：" << sum << endl;
    cout << "平均值：" << (double)sum / n << endl;
    delete[] ptr;   // ptr 还在数组开头，安全释放
    cout << endl;
}

// ========== 题目 8：指针与字符串 ==========
void question_8() {
    cout << "========== 题目 8：指针与字符串 ==========" << endl;
    char str[] = "Hello World";
    char* p = str;
    
    // 1. 遍历输出
    cout << "逐个字符: ";
    while (*p != '\0') {
        cout << *p << " ";
        p++;
    }
    cout << endl;
    
    // 2. 计算长度
    p = str;
    int len = 0;
    while (*p != '\0') {
        len++;
        p++;
    }
    cout << "字符串长度: " << len << endl;
    
    // 3. 小写转大写
    p = str;
    while (*p != '\0') {
        if (*p >= 'a' && *p <= 'z') {
            *p = *p - ('a' - 'A');
        }
        p++;
    }
    cout << "转大写后: " << str << endl;
    cout << endl;
}

// ========== 挑战题 1：数组逆序（指针版）==========
void reverseArray(int* arr, int size) {
    int* left = arr;
    int* right = arr + size - 1;
    
    while (left < right) {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}

void challenge_1() {
    cout << "========== 挑战题 1：数组逆序（指针版）==========" << endl;
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size = sizeof(arr) / sizeof(arr[0]);
    
    cout << "原始数组: ";
    for (int i = 0; i < size; i++) cout << arr[i] << " ";
    cout << endl;
    
    reverseArray(arr, size);
    
    cout << "逆序数组: ";
    for (int i = 0; i < size; i++) cout << arr[i] << " ";
    cout << endl;
    cout << endl;
}

// ========== 挑战题 2：字符串拷贝（指针版）==========
void myStrcpy(char* dest, const char* src) {
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}

void challenge_2() {
    cout << "========== 挑战题 2：字符串拷贝 ==========" << endl;
    char source[] = "Hello C++";
    char destination[50];
    
    myStrcpy(destination, source);
    
    cout << "源字符串: " << source << endl;
    cout << "目标字符串: " << destination << endl;
    cout << endl;
}

// ========== 主函数 ==========
int main() {
    cout << "\n===== 第三阶段：指针与引用 =====\n" << endl;
    
    question_1();
    question_2();
    question_3();
    question_4();
    question_5();
    question_6();
    question_7();   // 需要手动输入
    question_8();
    challenge_1();
    challenge_2();
    
    cout << "\n===== 答题完成！=====\n" << endl;
    return 0;
}
