/**
 * C++ 水平测试 - 第二阶段：数组与函数
 * 编译命令：g++ test_answer_02.cpp -o test_answer_02
 */

#include <iostream>
using namespace std;

// ========== 题目 1：数组遍历与求和 ==========
// 要求：
// 1. 定义数组 {10, 20, 30, 40, 50}
// 2. 遍历打印每个元素
// 3. 计算并输出数组和
// 4. 找出并输出最大值
void question_1() {
    cout << "========== 题目 1 ==========" << endl;
    int array [5]={10,20,30,40,50};
    for(int i=0;i<=4;i++)
    {
        cout << array[i] << " " ;
    }
    cout << endl;
    int sum=0;
    for(int i=0;i<=4;i++){sum=sum+array[i]; }
    cout << "数组和为：" << sum << endl;
    cout << endl;

    int maxNumber= array[0];
    for(int i=0;i<=4;i++)
    {  
        if(array[i]>maxNumber)
        {
              maxNumber = array[i];
       // swap=array[i+1]; i=4 时 array[5] 越界 ----错误点
    }
    
    }
    cout << "最大值是" << maxNumber;
    // 请在这里编写你的代码
    
    cout << endl;
}

// ========== 题目 2：数组逆序 ==========
// 要求：
// 1. 定义数组 {1, 2, 3, 4, 5}
// 2. 在原数组上逆序（不用新数组）
// 3. 打印逆序后的数组
void question_2() {
    cout << "========== 题目 2 ==========" << endl;
    int array1 []={1,2,3,4,5};
    int n =sizeof(array1)/sizeof(array1[0]);
    for(int left=0,right=n-1;left<right;left++,right--)//数组千万注意下标值，不要产生越界行为；
    {
        int temp =array1[left];
        array1[left] = array1[right];
        array1[right] = temp;//双指针交换
    }
    for(int i=0;i<=4;i++)
    {
        cout << array1[i] << " "; 
    }
    cout << endl;  // 【Kimi添加】题目2结束后需要换行，否则会和题目3标题连在一起
}

// ========== 题目 3：冒泡排序 ==========
// 要求：
// 1. 输入5个整数存入数组
// 2. 使用冒泡排序从小到大排序
// 3. 输出排序后的数组
//
// 冒泡排序思路：
// - 重复遍历数组，比较相邻元素
// - 如果前一个比后一个大，就交换
// - 每轮后最大元素"冒泡"到最后
void question_3() {
    cout << "========== 题目 3 ==========" << endl; 
    int array2 [5];
    for(int i=0;i<=4;i++)
    {
        cout << "请输入第" << i+1 << "个数字" << endl;
        cin >> array2[i];
    }
    cout << endl;

    // 【Kimi修改】外层循环边界修正：5个元素只需要4轮比较 (i < 4)
    // 原代码 i<5 会多跑一轮无意义的循环
    for(int i=0;i<4;i++){
       // 【Kimi修改】内层边界修正：j < 5-i-1 (size-i-1)
       // 原代码 j<4-i-1 在i=0时变成j<3，漏掉了最后两个元素的比较！
       for(int j=0;j<5-i-1;j++)
       {
        if(array2[j]>array2[j+1])
        {
        int temp = array2[j+1];
        array2[j+1] = array2[j];
        array2[j] = temp;}
       }
    }
    for(int i=0;i<=4;i++)
    {
        cout << array2[i] << " "; 
    }



    
    // 请在这里编写你的代码
    
    
    cout << endl;
}

// ========== 题目 4：二分查找 ==========
// 要求：
// 1. 定义已排序数组 {10, 20, 30, 40, 50, 60, 70}
// 2. 输入要查找的数字
// 3. 使用二分查找判断是否存在
// 4. 如果存在输出下标，否则输出"未找到"
//
// 二分查找思路：
// - 比较中间元素
// - 目标小则查左半，目标大则查右半
void question_4() {
    cout << "========== 题目 4 ==========" << endl;
    int array3 [7]={10,20,30,40,50,60,70,};
    int querryNumber;
    cin >> querryNumber;
    int left =0;
    int right =6;
    while(left<=right)
{
    if(array3[(left+right)/2] == querryNumber)
  {
    cout << "已找到，下标为:" << (left+right)/2 << endl;
    break;
  }
    else if(array3[(left+right)/2] < querryNumber)
   {
     left = (left+right)/2+1;
   }
    else
    {
      right = (left+right)/2-1;
    }
}   
    if(left > right)
    {
        cout << "未查找到" << endl;
    }
    // 请在这里编写你的代码
    
    
    cout << endl;
}

// ========== 题目 5：二维数组 ==========
// 要求：
// 1. 定义 3×3 矩阵:
//    1 2 3
//    4 5 6
//    7 8 9
// 2. 打印矩阵
// 3. 计算对角线之和 (1+5+9)
// 4. 计算每行的和
void question_5() {
    cout << "========== 题目 5 ==========" << endl;
    int array [3][3]={
        {1,2,3},
        {4,5,6},
        {7,8,9}
    };

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++)
        {
            cout << array[i][j] << " ";  // 【Kimi修改】去掉endl，同一行内用空格分隔
        }
        cout << endl;  // 【Kimi添加】每行结束后再换行，形成3x3矩阵格式
    }
    cout << endl;
    int diagonalSum=0;
    for(int i =0;i<3;i++)
    {
        diagonalSum = diagonalSum+array[i][i];
        
    }
    cout << "对角线之和: " << diagonalSum << endl;  // 【Kimi修改】添加标签和换行
    cout << endl;  // 【Kimi添加】空行分隔
    
    // 【Kimi修改】每行和的计算逻辑修正
    // 原逻辑有问题：在内层循环中累加，实际上只加了当前行的部分元素
    for(int i=0;i<3;i++)  // i代表行
    {
        int rowSum = 0;  // 【Kimi修改】每行开始时重置rowSum
        for(int j=0;j<3;j++)  // 【Kimi添加】内层循环遍历该行的每一列
        {
            rowSum = rowSum + array[i][j];  // array[i][j] 表示第i行第j列
        }
        cout << "第" << i+1 << "行的和为：" << rowSum << endl;  // 【Kimi修改】每行结束后再输出
    }

    cout << endl;
}

// ========== 题目 6：函数封装 ==========
// 要求：封装以下函数并在main中验证
//// 数组传参会"退化为指针"，丢失大小信息！
// int arraySum(int arr[], int size);      // 计算数组和
// int arrayMax(int arr[], int size);      // 查找最大值
// void bubbleSort(int arr[], int size);   // 冒泡排序
// void printArray(int arr[], int size);   // 打印数组

// 在这里定义你的函数
int arraySum(int arr[], int size){
    int sum=0;
    for(int i=0;i<size;i++){
        sum =sum + arr[i];
     }
        return sum;
}
int arrayMax(int arr[],int size)
{ 
    int max=arr[0];
    for(int i=0;i<size;i++)
    {
        if(arr[i]>max)
        {
            max=arr[i];
        }
    }
    return max;
}
void bubbleSort(int arr[],int size)
{
    for(int i=0;i<size;i++){
        for(int j=0;j<size-i-1;j++)
        {
            if(arr[j] > arr[j+1])
            {
         int temp = arr[j+1];
         arr[j+1] = arr[j];
         arr[j] = temp;
            }
        }
     }
    
}

void printArray(int arr[], int size){
    for(int i=0;i<size;i++)
    {
        cout << arr[i] << " ";  // 【Kimi修改】添加空格分隔，否则数字连在一起
    }
}

void question_6() {
    cout << "========== 题目 6 ==========" << endl;
    
    // 【Kimi添加】调用函数验证并打印结果
    int a[] = {3, 1, 4, 1, 5};  // 使用更有区分度的测试数据
    int size = sizeof(a) / sizeof(a[0]);
    
    cout << "原始数组: ";
    printArray(a, size);
    cout << endl;
    
    cout << "数组和: " << arraySum(a, size) << endl;
    cout << "数组最大值: " << arrayMax(a, size) << endl;
    
    bubbleSort(a, size);
    cout << "排序后数组: ";
    printArray(a, size);
    cout << endl;

    cout << endl;
}

// ========== 题目 7：函数重载 ==========
// 要求：编写重载函数 maxValue
// - int maxValue(int a, int b)              // 两个整数
// - double maxValue(double a, double b)     // 两个浮点数
// - int maxValue(int a, int b, int c)       // 三个整数

// 在这里定义你的重载函数
int maxValue(int a, int b)
{
    return a > b?a:b;
}          // 两个整数
double maxValue(double a, double b) 
{
    return a>b?a:b;
}    // 两个浮点数
int maxValue(int a, int b, int c)  
{
    return maxValue(maxValue(a,b),c);
}
void question_7() {
    cout << "========== 题目 7 ==========" << endl;
    
    // 【Kimi添加】调用重载函数验证
    cout << "maxValue(3, 5) = " << maxValue(3, 5) << endl;
    cout << "maxValue(3.5, 2.1) = " << maxValue(3.5, 2.1) << endl;
    cout << "maxValue(1, 5, 3) = " << maxValue(1, 5, 3) << endl;
    
    cout << endl;
}

// ========== 主函数 ==========
int main() {
    cout << "\n===== 第二阶段：数组与函数 =====\n" << endl;
    
    question_1();
    question_2();
    question_3();
    question_4();
    question_5();
    question_6();
    question_7();
    
    cout << "\n===== 答题完成！=====\n" << endl;
    
    return 0;
}
