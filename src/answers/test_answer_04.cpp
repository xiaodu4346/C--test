/**
 * C++ 水平测试 - 第四阶段：面向对象基础
 * 任务 1：设计 Student 类
 * 编译命令：g++ test_answer_04.cpp -o test_answer_04
 */

#include <iostream>
#include <string>
using namespace std;

// ========== 任务 1：学生类设计 ==========
// 要求：
// 1. 定义类 Student
// 2. 私有成员：name(string)、age(int)、scores[3](int数组)
// 3. 公有构造函数：Student(string n, int a, int s1, int s2, int s3)
// 4. 公有成员函数：
//    - void printInfo()：输出 "姓名: xxx, 年龄: xx, 成绩: xx xx xx"
//    - double getAverageScore()：返回三门成绩的平均分
//    - void setName(string newName)：修改姓名
// 5. main函数中创建2个学生对象，调用上述方法测试

class Student1 {
private:
    // 请在这里声明私有成员变量
    string name;
    int age;
    int score[3];
    
public:
    // 请在这里实现构造函数
    Student1(string n, int a, int s1, int s2, int s3) {
        name = n;
        age = a;
        score[0] = s1;
        score[1] = s2;
        score[2] = s3;
    }
    
    // 请在这里实现 printInfo 函数
    void printInfo()
    {
        cout << "姓名：" << name << endl;
        cout << "年龄：" << age << endl;
        for(int i =0;i<3;i++)
        {
        cout << "成绩：" << score[i] << endl;
        }
    }
    
    // 请在这里实现 getAverageScore 函数
    double getAverageScore()
    {
        double averageScore=0;
       for(int i=0;i<3;i++)
       {
        averageScore +=score[i];
       } 
       return averageScore/3.0;
    }
    
    // 请在这里实现 setName 函数
    void setName(string newname)
    {
        this->name = newname;
    }

};

// ========== 任务 2：继承与多态 ==========
class Person
{
protected:
    string name;
    int age;
public:
    Person(string n, int a) : name(n), age(a) {}
    virtual void introduce()
    {
        cout << "姓名: " << name << ", 年龄: " << age << endl;
    }
    virtual ~Person() = default;
};

class Student : public Person
{
private:
    int score[3];
public:
    Student(string n, int a, int s1, int s2, int s3) : Person(n, a) {
        score[0] = s1;
        score[1] = s2;
        score[2] = s3;
    }
    void introduce() override {
        cout << "姓名: " << name << ", 年龄: " << age << ", 身份: 学生, 成绩: ";
        for(int i = 0; i < 3; i++)
        {
            cout << score[i] << " ";
        }
        cout << endl;
    }
};

class Teacher : public Person {
private:
    string subject;
public:
    Teacher(string n, int a, string s) : Person(n, a), subject(s) {}
    void introduce() override {
        cout << "姓名: " << name << ", 年龄: " << age << ", 身份: 教师, 科目: " << subject << endl;
    }
};

int main() {
    cout << "===== 第四阶段：面向对象基础 - 任务1 =====\n" << endl;
    
    // 请在这里创建学生对象并测试
    // 提示：                
    Student1 stu1("张三", 18, 85, 90, 78);
    cout << "平均分: " << stu1.getAverageScore() << endl;
    stu1.printInfo();
    stu1.setName("张三丰");
    stu1.printInfo();
    
    cout << "\n===== 第四阶段：面向对象基础 - 任务2 =====\n" << endl;
    
    Person* people[2];
    people[0] = new Student("张三", 18, 85, 90, 78);
    people[1] = new Teacher("李老师", 35, "数学");
    
    for(int i = 0; i < 2; i++) {
        people[i]->introduce();
    }
    
    for(int i = 0; i < 2; i++) {
        delete people[i];
    }
    
    return 0;
}