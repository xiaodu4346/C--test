// /*#include <iostream>
// #include <string>
// using namespace std;

// class Person{
//     private:
//      int *age;
//      string *name;

//     public:
//      //构造函数
//       Person(){age=new int(0);name=new string("");}
//       void setAge(int a){*age=a;}
//       void setName(string n){*name=n;}
//       void showName(){cout<<"名字："<<*name <<endl;}
//       void showAge(){cout << "年龄："<<*age << endl;}
//     ~Person()
//     {
//         delete age;
//         delete name;
//     }
// };
// class Student:public Person{
//     private:
//      double score;

//     public:
//         Student(){score=0;}
//         void setScore(double s){score=s;}
//         void showScore();

// };
// void Student::showScore()
// {
//     cout << "成绩：" << score << endl;
// }


// int main (){
//     int age;
//     string name;
// cout << "请输入学生姓名：";
// cin >> name;
// cout << "请输入学生年龄：";
// cin >> age;
// Student s;
// s.setName(name);
// s.showName();
// s.setAge(age);
// s.showAge();

// }*/


// //制作一个日期笔记系统
// /*#include <iostream>
// #include <string>
// #include <map>

// using namespace std;

// struct note{
//     int date;
//     string weather;
//     string content;
// };


// class NoteUser {
//     private:

//         map<int,note>notes;

//     public:
        
//         void setNote();
//         void showNote();
//         void deleteNote();
// };


// void NoteUser::setNote()
// {
//     note info;
//     cout << "请输入日期：";
//     cin >> info.date;

//     cout << "请输入天气：";
//     cin >> info.weather;

//     cout << "请输入内容：";
//     cin.ignore();
//     getline(cin, info.content);
//     notes[info.date] = info;
// }
// void NoteUser::showNote()
// {
//     int date;
//     cout << "请输入要查询的日期：";
//     cin >> date;
//     if(notes.find(date)!=notes.end())
//     {
//         cout << "日期：" << notes[date].date << endl;
//         cout << "天气：" << notes[date].weather << endl;
//         cout << "内容：" << notes[date].content << endl;
//     }
//     else
//     {
//         cout << "没有找到该日期的笔记" << endl;
//     }
// }
// void NoteUser::deleteNote()
// {
//     int date;
//     cout << "请输入要删除的日记日期" << endl;
//     cin >> date;
//     if(notes.find(date)!=notes.end())
//     {
//         notes.erase(date);
//         cout << "已经删除" << endl;
//     }
//     else{
//         cout << "未找到日记 " << endl;
//     }
// }


// int main(){
//     int chioce;
//     NoteUser n;
    
// while(true){
//     system("cls");
//     cout <<"=== 日期笔记系统 ===" << endl;
//     cout << "1.添加笔记" << endl;
//     cout << "2.查询笔记" << endl;
//     cout << "3.删除笔记" << endl;
//     cout << "4.退出系统" << endl;
//     cout <<"===================" << endl;
//     cout << "请输入选择：";
//     cin >> chioce;
//     if(chioce==1){n.setNote();}
//     else if(chioce==2){n.showNote();}
//     else if(chioce==3){n.deleteNote();}
//     else if(chioce==4){ cout << "退出系统" << endl; break;}
//     else{cout << "输入错误，重新选择" << endl;}

//      cout << "\n按回车键继续...";
//      cin.ignore();
//      cin.get();
//  }
 
//     return 0;
// }*/

// /*C++ 实战任务二：学生成绩管理系统（精简硬核版）
// 直接写，写完你就能应付大部分学校课程设计 + 面试小项目。
// 功能要求（必须全部实现）
// 添加学生信息（学号、姓名、语文、数学、英语）
// 显示所有学生信息
// 按学号查询学生成绩
// 计算并显示每个学生的总分、平均分
// 按总分从高到低排序
// 数据持久化（保存到文件，重启不丢失）
// 菜单循环操作*/

#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

// struct StudentInfo{

//     string id;
//     string name;
//     double chinese;
//     double math;
//     double english;
// };

// class StudentSystem{
//     private:
//     vector<StudentInfo>studentInfo;
//     public:
//     void addStudent();
//     void showStudent();
//     void queryStudent();
//     void countScore();
//     void sortStudent();
//     void saveData();
//     void LoadData();

// };

// void StudentSystem::addStudent(){}
// void StudentSystem::showStudent(){}
// void StudentSystem::queryStudent(){}
// void StudentSystem::countScore(){}
// void StudentSystem::sortStudent(){}
// void StudentSystem::saveData(){}
// void StudentSystem::LoadData(){}

class Jilei
{
    public:
        void show()
        {
          cout << "展示" << endl;
        }
};

class PaiShengLei:public Jilei
{
    public:
      void  show() 
      {
        cout << "111" << endl;
      }

};


int main(){
       
    PaiShengLei p1;
    p1.show();
//     StudentSystem s;
//     int choice;
//     while(true){
//         system("cls");

//     }
// }*/
// #include <iostream>
// #include <fstream>
// #include <iomanip>
// #include <string>
// #include <algorithm>
// #include "struct.h"

// // void sumEelement1(int a,int b)
// // {
// //     int sum = a+b;
// //     cout << sum <<'\n';
// // }
// // void sumEelement2(int* a,int *b)
// // {
// //     int sum =*a+*b;
// //     cout << sum << endl;

// // }
// // void sumEelement3(int&a,int&b)
// // {
// //     int sum=a+b;
// //     cout << sum << endl;

// // }
// // int e =234;

// // int sum(int a,int b,int c)
// // {
// //     return a+b+c;
// // }

// // class Student
// // {

// // public:
// //     string name;
// //     long long id;

// //     void printInfo()
// //     {
// //         cout << "学生的姓名是：" << name << endl;
// //         cout << "学生的学号是：" << id << endl;



// // // };
// // class Student
// // {
// // private:
// // int age;
// // string name;

// // public:
// // void setInfo(int age, string name)
// // {
// //     this->age=age;
// //     this->name=name;

// // }
// // void showStudent()
// // {
// //     cout << age << endl;
// //     cout << name << endl;
// // }

// // class Circle
// // {
// // private:
// //     int r;
// //     int x,y;
    
// // public:
// //     void setCircle()
// //     {
// //         cout << "请依次输入半径,x点,y点"  << endl;
// //         cin >> r >> x >> y;
// //         cout << "输入成功!" << endl;
// //     }
// //     void judgePosition()
// //     {
// //         cout << "请输入要判断的点坐标" << endl;
// //         int x1;
// //         int y1;
// //         cin >> x1 >> y1;
// //         int juLi = r*r;
// //         int juLi2 = (x1-x)*(x1-x)+(y1-y)*(y1-y);
// //         if(juLi2 < juLi)
// //         {
// //             cout << "在圆内" << endl;

// //         }
// //         else if(juLi ==juLi2)
// //         {
// //             cout << "在圆上" << endl;

// //         }
// //         else if (juLi < juLi2)
// //         {
// //             cout << "在圆外" << endl;
// //         }
// //     }
// // };

// /*class Person
// {
// private:
//     mutable int age;//mutable可变的，即使有const也可以修改
//     string name;

// public:
//    void showInfo() const//常量成员函数
//    {
//     age = 100;
//    name = "he";错误代码示例

 }

// };
// */

// class Phone
// {
  
//     friend void fcun1(Phone &p);//全局函数做友元，函数内可以访问private内成员；
// public:
//     string passWord;
//     int numberA;
//     int numberB;
// public:
//     int mFG;
//     void showPassWord()
//     {
//         passWord = "123456";
//         cout << passWord << endl;
//     }
//     void showmFG()
//     {
//         mFG = 2024;
//         cout << mFG << endl;
//     }

// };

// void fcun1(Phone &p)
// {
//     p.passWord = "111111";
// }

// Phone operator+(Phone &p1,Phone &p2)
// {
//     Phone temp;
//     temp.numberA=p1.numberA+p2.numberA;
//     temp.numberB=p1.numberB+p2.numberB;
    
//     return temp;
// }


// int main(){
//     Phone p1;
//     p1.showPassWord();
//     p1.showmFG();
//     //p1.passWord=654321;类外无法访问private内的成员;
//     Phone p2;
//     fcun1(p2);

//     p1.numberA=10;
//     p1.numberB=10;

//     p2.numberA=10;

//     p2.numberB=10;


//     Phone p3;
//     p3 = p1+p2;

//     cout << p3.numberA << p3.numberB << '\n';
    




//     // Circle c1;
//     // c1.setCircle();
//     // c1.judgePosition();

 

// // Student s1;
// // s1.setInfo(18,"贺加豪");
// // s1.showStudent();
// // Student s2;
//     // Student s1;
//     // string name ="";
//     // cout << "输入姓名" << endl;
//     // cin >> name;
//     // s1.name =name;
//     // long long id=0;
//     // cout << "输入id" << endl;
//     // cin >> id;
//     // s1.id=id;
//     // s1.printInfo();

   
//     // int c=5,d=6;
//     // sumEelement1(c,d);
//     // int e=7,f=8;
//     // sumEelement2(&e,&f);
//     // int &h =e;
//     // int &u =f;
//     // sumEelement3(h, u);
//     // int a =123;
//     // int b =411;
//     // cout << "a:" << (long long int)&a << endl;
//     // cout << "b:"<< (long long int)&b << endl; 
//     // double c = 31.41;
//     // cout << "c:"<< (long long int)&c << endl; 
//     // cout << "e:"<< (long long int)&e << endl; 

//     // static int d= 13;
//     // const int f = 134;
//     // cout << "d:"<< (long long int)&d << endl; 
//     // cout << "f:"<< (long long int)&f << endl; 



  
// }