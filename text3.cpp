/*#include <iostream>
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

}*/


//制作一个日期笔记系统
/*#include <iostream>
#include <string>
#include <map>

using namespace std;

struct note{
    int date;
    string weather;
    string content;
};


class NoteUser {
    private:

        map<int,note>notes;

    public:
        
        void setNote();
        void showNote();
        void deleteNote();
};


void NoteUser::setNote()
{
    note info;
    cout << "请输入日期：";
    cin >> info.date;

    cout << "请输入天气：";
    cin >> info.weather;

    cout << "请输入内容：";
    cin.ignore();
    getline(cin, info.content);
    notes[info.date] = info;
}
void NoteUser::showNote()
{
    int date;
    cout << "请输入要查询的日期：";
    cin >> date;
    if(notes.find(date)!=notes.end())
    {
        cout << "日期：" << notes[date].date << endl;
        cout << "天气：" << notes[date].weather << endl;
        cout << "内容：" << notes[date].content << endl;
    }
    else
    {
        cout << "没有找到该日期的笔记" << endl;
    }
}
void NoteUser::deleteNote()
{
    int date;
    cout << "请输入要删除的日记日期" << endl;
    cin >> date;
    if(notes.find(date)!=notes.end())
    {
        notes.erase(date);
        cout << "已经删除" << endl;
    }
    else{
        cout << "未找到日记 " << endl;
    }
}


int main(){
    int chioce;
    NoteUser n;
    
while(true){
    system("cls");
    cout <<"=== 日期笔记系统 ===" << endl;
    cout << "1.添加笔记" << endl;
    cout << "2.查询笔记" << endl;
    cout << "3.删除笔记" << endl;
    cout << "4.退出系统" << endl;
    cout <<"===================" << endl;
    cout << "请输入选择：";
    cin >> chioce;
    if(chioce==1){n.setNote();}
    else if(chioce==2){n.showNote();}
    else if(chioce==3){n.deleteNote();}
    else if(chioce==4){ cout << "退出系统" << endl; break;}
    else{cout << "输入错误，重新选择" << endl;}

     cout << "\n按回车键继续...";
     cin.ignore();
     cin.get();
 }
 
    return 0;
}*/

/*C++ 实战任务二：学生成绩管理系统（精简硬核版）
直接写，写完你就能应付大部分学校课程设计 + 面试小项目。
功能要求（必须全部实现）
添加学生信息（学号、姓名、语文、数学、英语）
显示所有学生信息
按学号查询学生成绩
计算并显示每个学生的总分、平均分
按总分从高到低排序
数据持久化（保存到文件，重启不丢失）
菜单循环操作*/