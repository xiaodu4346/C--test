#include <iostream>
#include <string>
using namespace std;

class Person{
    private:
     int *age;
     string *name;

    public:
     //构造函数
      Person(){age=new int(0);name=new string("");}
      void setAge(int a){*age=a;}
      void setName(string n){*name=n;}
      void showName(){cout<<"名字："<<*name <<endl;}
      void showAge(){cout << "年龄："<<*age << endl;}
    ~Person()
    {
        delete age;
        delete name;
    }
};
class Student:public Person{
    private:
     double score;

    public:
        Student(){score=0;}
        void setScore(double s){score=s;}
        void showScore();

};
void Student::showScore()
{
    cout << "成绩：" << score << endl;
}


int main (){
    int age;
    string name;
cout << "请输入学生姓名：";
cin >> name;
cout << "请输入学生年龄：";
cin >> age;
Student s;
s.setName(name);
s.showName();
s.setAge(age);
s.showAge();

}

