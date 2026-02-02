#include <iostream>
#include <string>//字符串,字符串以空格为结束符
#include <cmath>
#include <vector>
#include <array>
#include <fstream>//文本文件的的访问
using namespace std;

#include "struct.h"//包含自定义的头文件

//结构,就是一个类型，自己定义
//结构的声明
struct book
{
	string title;
	string author;
	float value;
};


/*无返回值函数 
void 函数名（int）
{
	//函数体
	return;//可选
}
*/
void sum(int n)
{
	for(int i=0;i<10;i++)
	{
		cout << i<< endl;
	}
}
/*

int 函数名（int）
{
	//函数体
	return 整型值；
}
*/
double lifang(double x)
{

	return x*x*x;//返回值
}

int main() {

	int x, y;
	//整型的空间大小
	//头文件climits定义了各种类型的符号常量
	int a;
	cout << sizeof(int)<< endl;
	//变量的初始化
	int b = 80;
	//0127 8进制，127 10进制 0x127 16进制

	cout << hex;//16进制
	cout << oct;//8进制 
	100L;//long int 

//char 表示字符，字母和数字是连续编码；8位表示
	//‘a’表示字符,'\'转义字符

//bool类型（布尔）true1 or false0 以最小单位为4位来表示
	  
	const int C= 3;//常量限定符,必须给初值

	float d;//32位
	double e;//48位
	long double f;

	//-23E22 表示负23乘上10的22次方
	cout << (double)a << endl;//强制类型转换

	int arry[5] = { 1,2,3,43,3, };//定义数组sizeof array;size of array[0]
	//加了\0表示字符串数组

	cin.get();//用来读掉回车键防止输入空格后，防止下面的cin.getline以为读到了一个空字符串
		//如果要输入一个字符串，里面会出现空格必须调用get line get函数，因为>>的方式会以空格结束
		cin.fail()==false;//检测输入是否正确
//ctrl + z  结束输入,表示EOF,结束输入;


	int strcmp(const*s1,const*s2);




	//结构
	//结构的声明
	// struct book
//	{
	//	char title;
	//	char author;
	//	float value;
//	}
  //定义一个结构变量
	book book1 = { "ds","dd",45 };
	bool bookarray[1];
	//成员的表示
	//结构变量名.成员名
	cout << book1.title << endl;

	//指针
	int a;
	int* p;
	p = &a;//一定给指针初始化
  //将变量a的地址放在指针p中;
	*p = *p + 1;
// new 操作申请空间;
	int* P = new int;
	*p = 1112;
	cout << *p << p << endl;


	//数组
	int a3[3];

	vector <int>a1(4);//动态
	array <double, 4>a2;//规模是常量
    int a[3][4];//二维数组


	//for循环
	//for(初值;重复条件;修正计数器值),逗号表达式，可以组合多个表达式；

	y = ++x;//表示前缀，先运算x再给y赋值；
	y = x--;//表示后缀，先给y赋值再运算x；

do{
	//循环体
} 
while ();//先执行一次循环体，再判断条件是否成立

//与运算&&，或运算||，非运算!

//三目运算a?b:c;//如果a为真，执行b，否则执行c

//switch，break语句;
int choice;
switch(choice)
{
	case 1:
		break;
	case 2:
		break;
	default:
		break;
		//continue语句，跳过本次循环，进入下一次循环
}


ofstream fout;//定义输出文件流
fout.open("test.txt");//打开文件
fout << x << " " << y << endl;//向文件中写入数据
fout.close();

ofstream fin;//定义输入文件流
fin.open("test.txt");//打开文件
//检查文件是否成功打开
if (!fout.is_open())
{
	cout << "文件不存在" << endl;
	return 1;
}
fin >> x;//从文件中读取数据
fin.close();



//调用无返回值函数
sum(10);
//调用有返回值函数	
double result;
result = lifang(3.0);	//值传递

//递归，函数自己调用自己，重点不会
	

/*c++和c的区别之一是c++支持用户自定义类型
类的声明
class 类名
	成员变量
	成员函数
	*/

/*友元
允许访问类的私有成员,可以放在任何地方，主要用于运算符重载.

分为友元函数（全局函数）和友元类
class A{
friend class B;//类B是类A的友元类
friend void func();//func是类A的友元函数
}
*/




}
