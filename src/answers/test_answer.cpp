/**
 * C++ 入门水平测试 - 答题文件
 * 编译命令：g++ test_answer.cpp -o test_answer
 */

#include <iostream>
#include <string>
using namespace std;

// ========== 题目 1：Hello World ==========
// 要求：输出以下内容
//   你好，C++！
//   今天是 2026-04-12
//   我正在学习 C++
void question_1() {
    cout << "========== 题目 1 ==========" << endl;
    cout << "你好，C++!" << endl;
    cout << "今天是 2026-04-12" << endl;
    cout << "我正在学习 C++" << endl;
    // 请在这里编写你的代码
    
    
    cout << endl;
}

// ========== 题目 2：变量与数据类型 ==========
// 要求：
// 1. 定义整数 age = 20
// 2. 定义小数 height = 1.75
// 3. 定义字符 grade = 'A'
// 4. 定义字符串 name = "张三"
// 5. 按格式输出：
//    姓名: [name]
//    年龄: [age]岁
//    身高: [height]米
//    等级: [grade]
void question_2() {
    cout << "========== 题目 2 ==========" << endl;
    int age =20;
    double height = 1.75;
    char grade = 'A';
    string name = "张三";
    cout << "姓名：" << name <<  endl;
    cout << "年龄：" << age << "岁" << endl;
    cout << "身高：" << height << "米" << endl;
    cout << "等级: " << grade << endl; 

    
    // 请在这里编写你的代码
    
    
    cout << endl;
}

// ========== 题目 3：输入输出与计算 ==========
// 要求：
// 1. 输入两个整数
// 2. 计算它们的和、差、积、商（整除）
// 3. 输出结果
// 注意：处理除数为0的情况，输出"除数不能为0"
//
// 示例：
//   请输入第一个整数: 10
//   请输入第二个整数: 3
//   两数之和: 13
//   两数之差: 7
//   两数之积: 30
//   两数之商: 3
void question_3() {
    cout << "========== 题目 3 ==========" << endl;
    int a,b;
    cout << "请输入第一个整数：";
    cin >> a;
    cout << "请输入第二个整数：";
    cin >> b;
    cout << "两数之和:" << a+b << endl;
    cout << "两数之差:" << a-b << endl;
    cout << "两数之积:" << a*b << endl;
    if(b==0){cout << "除数不能为0" << endl;}
    else{cout << "两数之商:" << a/b << endl;}

    
    // 请在这里编写你的代码
    
    
    cout << endl;
}

// ========== 题目 4：成绩等级判断 ==========
// 要求：
// 1. 输入一个 0-100 的整数成绩
// 2. 根据成绩输出等级：
//    90-100: 优秀
//    80-89:  良好
//    70-79:  中等
//    60-69:  及格
//    0-59:   不及格
//    其他:   输入无效
// 3. 同时输出是否及格（60分及以上为及格）
//
// 示例：
//   请输入成绩: 85
//   等级: 良好
//   是否及格: 是
void question_4() {
    cout << "========== 题目 4 ==========" << endl;
    int score;
    cout << "请输入成绩：";
    cin >> score;
    if(score >=90 && score <=100){cout << "等级：优秀" << endl;cout << "是否及格：是" << endl;}
    else if(score >=80 && score <=89){cout << "等级：良好" << endl;cout << "是否及格：是" << endl;}
    else if(score >=70 && score <=79){cout << "等级：中等" << endl;cout << "是否及格：是" << endl;}
    else if(score >=60 && score <=69){cout << "等级：及格" << endl;cout << "是否及格：是" << endl;}
    else if(score >=0 && score <=59){cout << "等级：不及格" << endl;cout << "是否及格：否" << endl;}
    else{
        cout << "输入无效" << endl;
        return;
    }
    
    // 请在这里编写你的代码
    
    
    cout << endl;
}

// ========== 题目 5：循环结构 ==========
// 要求：
// 1. 使用 for 循环打印 1 到 10 的所有整数
// 2. 使用 while 循环计算 1 到 100 所有整数的和
// 3. 使用 do-while 循环打印 10 到 1 的所有整数（倒序）
//
// 输出格式：
//   === for循环：1到10 ===
//   1 2 3 4 5 6 7 8 9 10
//   
//   === while循环：1到100求和 ===
//   1到100的和是: 5050
//   
//   === do-while循环：10到1 ===
//   10 9 8 7 6 5 4 3 2 1
void question_5() {
    cout << "========== 题目 5 ==========" << endl;
    cout << "=== for循环：1到10 ===" << endl;
    for(int i=1;i<=10;i++){cout << i << " ";}
    cout << endl;  // 【Kimi添加】for循环后需要换行，符合输出格式要求
    cout << endl;  // 【Kimi添加】空行分隔
    cout << "=== while循环：1到100求和 ===" << endl;
    int i=1,sum=0;
    while(i<=100)
    {
        sum = sum +i;
        i++;
    }
    cout << "1到100的和是：" << sum << endl;
    cout << endl;
    
    // 【Kimi添加】题目要求的第3部分：使用 do-while 循环打印 10 到 1
    cout << "=== do-while循环：10到1 ===" << endl;
    int num = 10;
    do {
        cout << num << " ";
        num--;
    } while(num >= 1);  // 注意：条件是 >= 1，确保打印到1
    cout << endl;
}


// ========== 挑战题 1：九九乘法表（选做） ==========
// 要求：使用嵌套循环打印九九乘法表（下半部分）
//
// 输出格式：
//   1×1=1
//   1×2=2 2×2=4
//   1×3=3 2×3=6 3×3=9
//   ...
void challenge_1() {
    cout << "========== 挑战题 1 ==========" << endl;
    for(int i =1;i<=9;i++)
    {
        for(int j=1;j<=i;j++)
        {
            cout << j << "×" << i << "=" << i*j << " ";
        }
        cout << endl;
    }
    
    // 请在这里编写你的代码（选做）
    
    
    cout << endl;
}

// ========== 挑战题 2：猜数字游戏（选做） ==========
// 要求：
// 程序内置一个目标数字（如 42），让用户输入猜测的数字：
// - 猜对了：输出 "恭喜你猜对了！"
// - 猜大了：输出 "太大了，再试一次"
// - 猜小了：输出 "太小了，再试一次"
// - 使用循环让用户可以一直猜直到猜对
void challenge_2() {
    cout << "========== 挑战题 2 ==========" << endl;
    
    // 请在这里编写你的代码（选做）
    
    
    cout << endl;
}

// ========== 主函数 ==========
int main() {
    cout << "\n===== C++ 入门水平测试 =====\n" << endl;
    
    // 运行基础题（必做）
    question_1();
    question_2();
    question_3();
    question_4();
    question_5();
    
    // 运行挑战题（选做，取消注释即可运行）
    // challenge_1();
    // challenge_2();
    
    cout << "\n===== 答题完成！=====\n" << endl;
    
    return 0;
}
