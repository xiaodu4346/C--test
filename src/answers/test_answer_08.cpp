#include <iostream>
#include <map>
#include <string>
#include <algorithm>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <limits>

using namespace std;

class Person
{
public:
    string name;
    string id;
    virtual void printInfo()
    {
        cout << name << endl;
        cout << id << endl;
    }
    virtual ~Person() = default;
};

class Student : public Person
{
public:
    void printInfo() override
    {
        cout << "学生名字:" << name << endl;
        cout << "学生id:" << id << endl;
    }
};

class StudentManager : public Person
{
private:
    char permission;
    map<string, double> studentScore;

public:
    StudentManager(char p) : permission(p) {}

    void printInfo() override
    {
        cout << "教师名字:" << name << endl;
        cout << "教师id:" << id << endl;
        cout << "权限:" << permission << endl;
    }

    void addStudent();
    void deleteStudent();
    void saveData();
    void loadData();
    string queryStudent();
    void showRank();
    void modifyStudent(string name);
    void displayAll() const;
};

void StudentManager::addStudent()
{
    if (permission != 's')
    {
        cout << "权限不够" << '\n';
        return;
    }
    cout << "请添加学生的姓名以及总成绩" << endl;
    string name;
    double score;
    cin >> name;
    cin >> score;
    studentScore[name] = score;
    cout << "添加成功" << endl;
}

void StudentManager::deleteStudent()
{
    if (permission != 's')
    {
        cout << "权限不够" << '\n';
        return;
    }
    cout << "请输入需要删除的同学名字" << endl;
    string name;
    cin >> name;
    auto it = studentScore.find(name);

    if (it != studentScore.end())
    {
        studentScore.erase(it);
        cout << "删除成功！" << endl;
    }
    else
    {
        cout << "未找到该同学" << endl;
    }
}

void StudentManager::saveData()
{
    ofstream outfile("studentScoreData.txt", ios::trunc);
    if (!outfile)
    {
        cerr << "文件异常" << endl;
        return;
    }
    for (auto &xx : studentScore)
    {
        outfile << xx.first << " " << xx.second << '\n';
    }
    outfile.close();
    cout << "保存成功！" << endl;
}

string StudentManager::queryStudent()
{
    cout << "请输入需要查询的同学名字" << endl;
    string name;
    cin >> name;
    for (auto &ss : studentScore)
    {
        if (ss.first == name)
        {
            cout << "该同学的信息是" << ss.first << " " << ss.second << '\n';
            return name;
        }
    }
    cout << "未找到该同学" << endl;
    return "";
}

void StudentManager::modifyStudent(string name)
{
    auto it = studentScore.find(name);
    if (it != studentScore.end())
    {
        cout << "请输入新的总成绩:";
        double score = 0;
        cin >> score;
        it->second = score;
        cout << "修改成功!" << endl;
    }
    else
    {
        cout << "未找到该同学" << endl;
    }
}

void StudentManager::loadData()
{
    ifstream infile("studentScoreData.txt");
    if (!infile)
    {
        throw runtime_error("文件异常");
    }
    string name;
    double score;
    while (infile >> name >> score)
    {
        studentScore[name] = score;
    }
    infile.close();
}

void StudentManager::showRank()
{
    if (studentScore.empty())
    {
        cout << "暂无学生数据" << endl;
        return;
    }
    vector<pair<string, double>> vec(studentScore.begin(), studentScore.end());
    sort(vec.begin(), vec.end(), [](const auto &a, const auto &b)
         { return a.second > b.second; });
    int i = 1;
    for (auto &it : vec)
    {
        cout << "第" << i << "名是：" << it.first << " " << "总成绩:" << it.second << '\n';
        i++;
    }
}

void StudentManager::displayAll() const
{
    if (studentScore.empty())
    {
        cout << "暂无学生数据" << endl;
        return;
    }
    cout << "--- 所有学生成绩 ---" << endl;
    for (const auto &ss : studentScore)
    {
        cout << "姓名: " << ss.first << "  总成绩: " << ss.second << endl;
    }
}

int main()
{
    StudentManager h('s');
    try
    {
        h.loadData();
        cout << "数据加载成功！" << endl;
    }
    catch (const exception &e)
    {
        cerr << e.what() << '\n';
        cout << "将使用空数据开始运行。" << endl;
    }

    while (true)
    {
        cout << "= = = = = = = = = = =" << endl;
        cout << "学生成绩管理系统" << endl;
        cout << "1.添加学生成绩" << endl;
        cout << "2.删除学生成绩" << endl;
        cout << "3.查询及修改学生信息" << endl;
        cout << "4.查看所有学生" << endl;
        cout << "5.查看学生成绩排名" << endl;
        cout << "6.保存数据" << endl;
        cout << "0.退出系统" << endl;
        cout << "= = = = = = = = = = =" << endl;

        cout << "输入你的操作" << endl;
        int choice = 0;

        // 防御性输入检查
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入无效，请输入数字！" << endl;
            continue;
        }

        if (choice == 1)
        {
            h.addStudent();
        }
        else if (choice == 2)
        {
            h.deleteStudent();
        }
        else if (choice == 3)
        {
            string name = h.queryStudent();
            if (name.empty())
            {
                continue;
            }
            cout << "请问需要修改该同学的总成绩吗(y/n?)";
            char judge;
            cin >> judge;
            if (judge == 'y')
            {
                h.modifyStudent(name);
            }
        }
        else if (choice == 4)
        {
            h.displayAll();
        }
        else if (choice == 5)
        {
            h.showRank();
        }
        else if (choice == 6)
        {
            h.saveData();
        }
        else if (choice == 0)
        {
            cout << "是否保存数据后再退出？(y/n)";
            char saveChoice;
            cin >> saveChoice;
            if (saveChoice == 'y')
            {
                h.saveData();
            }
            cout << "感谢使用，再见！" << endl;
            break;
        }
        else
        {
            cout << "无效选项，请重新输入！" << endl;
        }

        system("pause");
        system("cls");
    }

    return 0;
}
