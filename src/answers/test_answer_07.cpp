#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

using namespace std;

// ==================== 任务 1：文本文件读写 ====================
// 1. 写入文件：创建 data.txt，写入以下内容：
//    张三 20 85
//    李四 22 92
//    王五 21 78
//    每个人的信息占一行，格式为：姓名 年龄 成绩
// 2. 读取文件：打开 data.txt，逐行读取内容并输出到屏幕
// 3. 追加内容：向文件末尾追加一行 "赵六 23 88"，然后再次读取并输出全部内容
// 提示：使用 <fstream>，写入用 ofstream，读取用 ifstream，追加用 ofstream 并指定 ios::app，读取整行可用 getline()

void task1_file_io() {
    cout << "===== 任务 1：文本文件读写 =====" << endl;

    // 1. 写入文件
   ofstream outfile("data.txt");
   if(!outfile)
   {
    cerr << "读取文件失败" << endl;
   }
   outfile << "张三 20 85" << endl;
   outfile << "李四 22 92" << endl;
   outfile << "王五 21 78" << endl;
   
   outfile.close();
    // 2. 读取文件并输出
    ifstream infile("data.txt");
    if(! infile)
    
    {
        cerr << "读取文件失败" << endl;
    }
    string line;
    while(getline(infile,line))
    {
        cout << line << endl;
    }
    infile.close();

    // 3. 追加内容
    ofstream appendfile("data.txt",ios::app);
    if(!appendfile)
    {
        cerr << "报错" << endl;
    }
    appendfile << "赵六 23 56" << endl;

    appendfile.close();
    // 再次读取全部内容
   
    cout << endl;
}

// ==================== 任务 2：安全除法函数 ====================
// 1. 编写函数 double safeDivide(int a, int b)：
//    如果 b == 0，抛出 runtime_error("错误：除数不能为0")
//    否则返回 a / b 的结果
// 2. 在 main 中测试：
//    safeDivide(10, 2) → 正常输出结果
//    safeDivide(10, 0) → 捕获异常，输出异常信息

double safeDivide(int a,int b)
{
    if(b == 0)
    {
       throw runtime_error("除数不能为零");
    }
  
    return static_cast<double>(a)/b;
}

void task2_safe_divide() {
    cout << "===== 任务 2:安全除法函数 =====" << endl;

    
    try
    {
        int result = safeDivide(10,2);
        cout << "值为"  << result << endl;

    }
    catch(const exception& e)
    {
        cerr << e.what() << '\n';
    }
    
    try
    {
        int result = safeDivide(10,0);
        cout << "值为"  << result << endl;

    }
    catch(const exception& e)
    {
        cerr << e.what() << '\n';
    }
    
    

    
    cout << endl;
}

// ==================== 任务 3：数组越界检查 ====================
// 1. 编写函数 int getElement(int arr[], int size, int index)：
//    如果 index < 0 或 index >= size，抛出 out_of_range("错误：数组下标越界")
//    否则返回 arr[index]
// 2. 在 main 中用 {10, 20, 30} 测试：
//    正常访问下标 1
//    异常访问下标 5

int getElement(int arr[],int size,int index)
{
    if(index<0||index>=size)
    {
        throw out_of_range("越界异常");
    }
    return arr[index];
}


void task3_array_bounds() {
    cout << "===== 任务 3：数组越界检查 =====" << endl;

   int data[]={10,20,30};
   int size =sizeof(data)/sizeof(data[0]);
   try
   {
    cout << getElement(data,size,2) << endl;
   }
   catch(const exception& e)
   {
    cerr << e.what() << '\n';
   }
   
 
}

// ==================== 任务 4：函数模板 maxValue ====================
// 1. 编写函数模板 template <typename T> T maxValue(T a, T b)，返回两个值中较大的那个
// 2. 在 main 中分别用以下类型测试：
//    maxValue(3, 5) → int 版本
//    maxValue(3.5, 2.1) → double 版本
//    maxValue(string("apple"), string("banana")) → string 版本（按字典序比较）
template<typename T>
T maxValue(T a,T b)
{
 return (a>b)?a:b;
}

void task4_max_template() {
    maxValue(3, 5) ;
    maxValue(3.5, 2.1);
    maxValue("apple","banana");


}
   

// ==================== 任务 5：模板打印数组 ====================
// 1. 编写函数模板 template <typename T> void printArray(T arr[], int size)，打印数组所有元素
// 2. 在 main 中测试：
//    int 数组：{1, 2, 3, 4, 5}
//    double 数组：{1.1, 2.2, 3.3}
//    string 数组：{"hello", "world", "cpp"}

template<typename T>
void printArray(T arr[],int size)
{
 for(int i=0;i<size;i++)
 {
    cout << arr[i] << " ";
 }
}

void task5_print_array() {
    int array1[] ={1, 2, 3, 4, 5 };
    double array2[]={1.1, 2.2, 3.3};
    string array3[]={"hello", "world", "cpp"};

    printArray(array1,5);
    printArray(array2,3);
    printArray(array3,3);
}
  

// ==================== 主函数 ====================
int main() {
    task1_file_io();
    task2_safe_divide();
    task3_array_bounds();
    task4_max_template();
    task5_print_array();

    return 0;
}
