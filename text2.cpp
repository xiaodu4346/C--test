#include <iostream>
#include <string>

using namespace std;


int main(){
   
   cout << "测试基础性能是否完好"  << endl;


   return 0;
}

// ==================== C++ 核心知识点全覆盖任务：学生成绩管理系统 ====================
// 作者：豆包 | 适用人群：有C++基础，想系统学习C++核心知识+提升代码能力
// 学习方式：取消注释 → 理解知识点 → 逐行敲代码 → 运行调试 → 掌握核心
// 覆盖知识点：类/对象、封装、构造/析构函数、this指针、运算符重载、继承、多态、
//             纯虚函数、抽象类、STL容器(vector/map/string)、泛型编程(模板)、
//             文件IO(fstream)、异常处理(try-catch)、命名空间、const关键字、内存管理

// ==================== 阶段1：环境准备 + C++基础语法巩固（知识点：头文件/命名空间/输入输出）
/*
知识点学习：
1. 必须包含的C++标准头文件：iostream(输入输出)、fstream(文件)、vector(动态数组)、
   algorithm(算法)、string(字符串)、stdexcept(异常)
2. 命名空间namespace：解决命名冲突，using namespace std 简化代码（新手推荐）
3. 主函数main：C++程序入口，int返回值代表程序状态
任务：编写基础框架，包含所有必要头文件
*/
/*
#include <iostream>   // 标准输入输出 cin/cout
#include <fstream>    // 文件读写 ifstream/ofstream/fstream
#include <vector>     // STL动态数组 核心容器
#include <algorithm>  // 排序、查找等通用算法
#include <string>     // 字符串类 替代char*
#include <stdexcept>  // 标准异常类
#include <iomanip>    // 格式化输出 setw/setprecision
#include <cmath>        // 数学函数：sqrt、pow、sin、abs 等
#include <cstdlib>      // 随机数、系统调用
#include <ctime>        // 时间、随机数种子
#include <map>          // 键值对容器
#include <unordered_map>// 哈希表（更快）
#include <set>          // 集合
#include <queue>        // 队列、优先队列
#include <stack>        // 栈
#include <cstring>      // C风格字符串操作
#include <sstream>      // 字符串流（字符串拆分）
using namespace std;  // 使用标准命名空间，避免每次写std::

int main() {
    // 测试基础输出
    cout << "=== C++ 学生成绩管理系统 ===" << endl;
    return 0;
}
*/

// ==================== 阶段2：封装 - 学生基类设计（知识点：类/对象/封装/构造函数/this指针）
/*
知识点学习：
1. 封装：将属性(变量)和方法(函数)私有化，对外提供公共接口（核心OOP特性）
2. 访问权限：private(私有，仅类内部访问)、public(公有，外部可访问)
3. 构造函数：创建对象时自动调用，初始化对象属性
   - 无参构造、有参构造、重载构造函数
4. this指针：指向当前对象的指针，解决成员变量与参数重名问题
5. 成员函数：类内部定义的函数，操作对象属性
任务：创建Student类，封装学号、姓名、科目、成绩，实现基础信息设置与打印
*/
/*
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// 学生类：封装学生基础信息
class Student {
private:  // 私有属性：外部无法直接访问，保证数据安全（封装核心）
    string id;       // 学号
    string name;     // 姓名
    float score;     // 成绩

public:   // 公有方法：对外提供访问接口
    // 1. 无参构造函数：创建对象时默认调用
    Student() {
        id = "未知";
        name = "未知";
        score = 0.0;
    }

    // 2. 有参构造函数：重载构造函数（函数名相同，参数不同）
    Student(string id, string name, float score) {
        // this指针：区分成员变量和形参
        this->id = id;
        this->name = name;
        this->score = score;
    }

    // 3. 公有方法：设置学生信息（封装：间接修改私有属性）
    void setInfo(string id, string name, float score) {
        this->id = id;
        this->name = name;
        // 数据校验：防止非法成绩
        if(score >=0 && score <=100) {
            this->score = score;
        } else {
            cout << "成绩输入错误！设置为0分" << endl;
            this->score = 0.0;
        }
    }

    // 4. 公有方法：打印学生信息
    void showInfo() const {  // const：承诺函数不修改对象属性
        cout << left;  // 左对齐输出
        cout << setw(15) << id << setw(10) << name << setw(8) << score << endl;
    }

    // 5. 公有get方法：获取私有属性（封装必备）
    string getId() const { return id; }
    string getName() const { return name; }
    float getScore() const { return score; }
};

// 测试类的使用
int main() {
    // 创建对象：调用有参构造
    Student s1("2025001", "张三", 92.5);
    s1.showInfo();

    // 创建对象：调用无参构造 + set方法
    Student s2;
    s2.setInfo("2025002", "李四", 88.0);
    s2.showInfo();

    return 0;
}
*/

// ==================== 阶段3：运算符重载 + 析构函数（知识点：运算符重载/析构函数/const）
/*
知识点学习：
1. 运算符重载：重新定义运算符的功能，让对象支持+、>、<、==等运算
2. 析构函数：~类名()，对象销毁时自动调用，释放内存（无参数无返回值）
3. const成员函数：保证函数不修改成员变量
任务：为Student类重载>、==运算符，实现成绩比较；添加析构函数
*/
/*
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Student {
private:
    string id;
    string name;
    float score;

public:
    Student() { id="未知"; name="未知"; score=0; }
    Student(string id, string name, float score) {
        this->id = id; this->name = name; this->score = score;
    }

    // 析构函数：对象销毁时自动执行
    ~Student() {
        // 简单演示：对象销毁时打印提示
        // cout << "学生对象" << name << "已销毁" << endl;
    }

    void setInfo(string id, string name, float score) {
        this->id = id; this->name = name;
        this->score = (score>=0&&score<=100) ? score : 0;
    }

    void showInfo() const {
        cout << left << setw(15) << id << setw(10) << name << setw(8) << score << endl;
    }

    // 运算符重载：重载 > 运算符，比较学生成绩
    bool operator>(const Student& s) const {
        return this->score > s.score;
    }

    // 运算符重载：重载 == 运算符，比较学号是否相同
    bool operator==(const string& id) const {
        return this->id == id;
    }

    string getId() const { return id; }
    float getScore() const { return score; }
};

int main() {
    Student s1("2025001", "张三", 95);
    Student s2("2025002", "李四", 85);

    // 使用重载的>运算符
    if(s1 > s2) {
        cout << s1.getName() << "的成绩更高" << endl;
    }

    // 使用重载的==运算符
    if(s1 == "2025001") {
        cout << "找到学号为2025001的学生" << endl;
    }
    return 0;
}
*/

// ==================== 阶段4：继承 + 派生类（知识点：继承/protected/派生类）
/*
知识点学习：
1. 继承：复用父类代码，派生类拥有父类的属性和方法（OOP核心）
   - 语法：class 派生类 : 继承方式 基类
   - 继承方式：public(公有继承，最常用)、protected、private
2. protected权限：父类和子类可访问，外部不可访问
3. 派生类构造函数：必须调用父类构造函数初始化父类属性
任务：创建GraduateStudent(研究生)派生类，继承Student，添加研究方向属性
*/
/*
#include <iostream>
#include <string>
using namespace std;

// 父类：基类
class Student {
protected:  // 保护权限：子类可以直接访问，外部不行
    string id;
    string name;
    float score;

public:
    Student() { id="未知"; name="未知"; score=0; }
    Student(string id, string name, float score) {
        this->id=id; this->name=name; this->score=score;
    }
    void showInfo() const {
        cout << "学号：" << id << " 姓名：" << name << " 成绩：" << score << endl;
    }
};

// 子类：派生类，公有继承Student
class GraduateStudent : public Student {
private:
    string researchArea;  // 研究生独有属性：研究方向

public:
    // 派生类构造函数：初始化列表调用父类构造函数
    GraduateStudent(string id, string name, float score, string area)
        : Student(id, name, score)  // 调用父类有参构造
    {
        this->researchArea = area;
    }

    // 子类独有方法：显示完整信息（包含父类+子类属性）
    void showGraduateInfo() const {
        showInfo();  // 直接调用父类公有方法
        cout << "研究方向：" << researchArea << endl;
    }
};

int main() {
    // 创建研究生对象
    GraduateStudent g1("2025003", "王五", 98, "人工智能");
    g1.showGraduateInfo();
    return 0;
}
*/

// ==================== 阶段5：多态 + 虚函数 + 纯虚函数（知识点：多态/虚函数/抽象类）
/*
知识点学习：
1. 多态：父类指针/引用指向子类对象，调用同名函数时执行子类版本（OOP核心）
2. 虚函数：virtual关键字修饰，实现多态的基础
3. 纯虚函数：virtual 返回值 函数名() = 0; 包含纯虚函数的类=抽象类（不能创建对象）
任务：创建抽象人类Person，Student和GraduateStudent继承，实现多态打印信息
*/
/*
#include <iostream>
#include <string>
using namespace std;

// 抽象类：包含纯虚函数
class Person {
public:
    // 纯虚函数：定义接口，子类必须实现
    virtual void show() const = 0;
};

// 学生类继承抽象人类
class Student : public Person {
protected:
    string id;
    string name;
public:
    Student(string id, string name) { this->id=id; this->name=name; }
    // 重写父类纯虚函数：实现多态
    void show() const override {
        cout << "本科生：" << name << " 学号：" << id << endl;
    }
};

// 研究生类继承学生类
class GraduateStudent : public Student {
private:
    string researchArea;
public:
    GraduateStudent(string id, string name, string area)
        : Student(id, name) {
        this->researchArea = area;
    }
    // 重写虚函数：子类独有实现
    void show() const override {
        cout << "研究生：" << name << " 学号：" << id << " 方向：" << researchArea << endl;
    }
};

int main() {
    // 多态核心：父类指针指向子类对象
    Person* p1 = new Student("2025001", "张三");
    Person* p2 = new GraduateStudent("2025002", "李四", "机器学习");

    // 自动调用对应子类的show函数
    p1->show();
    p2->show();

    // 释放堆内存
    delete p1;
    delete p2;
    return 0;
}
*/

// ==================== 阶段6：STL容器实战（知识点：vector/string/algorithm）
/*
知识点学习：
1. STL：C++标准模板库，提供现成容器和算法，大幅提升开发效率
2. vector：动态数组，自动扩容，支持增删改查
3. algorithm：sort排序、find查找、for_each遍历
任务：用vector存储多个学生对象，实现排序、查找、遍历
*/
/*
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <iomanip>
using namespace std;

class Student {
private:
    string id;
    string name;
    float score;
public:
    Student(){}
    Student(string id, string name, float score):id(id),name(name),score(score){}
    string getId() const {return id;}
    float getScore() const {return score;}
    void show() const {
        cout << left << setw(15) << id << setw(10) << name << setw(8) << score << endl;
    }
};

// 排序规则：按成绩降序
bool compareByScore(const Student& s1, const Student& s2) {
    return s1.getScore() > s2.getScore();
}

int main() {
    // 1. 创建vector容器，存储Student对象
    vector<Student> stuList;

    // 2. 添加数据
    stuList.push_back(Student("2025001", "张三", 95));
    stuList.push_back(Student("2025002", "李四", 88));
    stuList.push_back(Student("2025003", "王五", 92));

    // 3. 遍历容器：for循环遍历
    cout << "=== 学生列表 ===" << endl;
    for(int i=0; i<stuList.size(); i++) {
        stuList[i].show();
    }

    // 4. 排序：使用algorithm的sort函数
    sort(stuList.begin(), stuList.end(), compareByScore);
    cout << "\n=== 按成绩降序排序后 ===" << endl;
    for(auto& s : stuList) {  // 范围for循环（C++11新特性）
        s.show();
    }

    return 0;
}
*/

// ==================== 阶段7：泛型编程 - 函数模板 + 类模板（知识点：模板/泛型编程）
/*
知识点学习：
1. 泛型编程：不关心数据类型，一套代码支持多种类型（C++高级特性）
2. 函数模板：template <typename T> 定义通用函数
3. 类模板：template <class T> 定义通用类
任务：编写通用模板，实现任意类型数据的打印、比较
*/
/*
#include <iostream>
#include <string>
using namespace std;

// 1. 函数模板：打印任意类型数据
template <typename T>
void print(T data) {
    cout << "通用打印：" << data << endl;
}

// 2. 函数模板：比较任意类型数据大小
template <typename T>
T getMax(T a, T b) {
    return a > b ? a : b;
}

// 3. 类模板：通用数组类
template <class T>
class MyArray {
private:
    T* arr;
    int size;
public:
    MyArray(int len) {
        size = len;
        arr = new T[size];
    }
    // 重载[]运算符
    T& operator[](int index) {
        return arr[index];
    }
    ~MyArray() { delete[] arr; }
};

int main() {
    // 测试函数模板
    print(100);         // int
    print(3.14);        // double
    print("Hello C++"); // string

    // 测试比较模板
    cout << "最大值：" << getMax(99, 88) << endl;
    cout << "最大值：" << getMax(5.6, 7.8) << endl;

    // 测试类模板
    MyArray<int> intArr(3);
    intArr[0] = 10;
    intArr[1] = 20;
    cout << "数组元素：" << intArr[0] << endl;

    return 0;
}
*/

// ==================== 阶段8：文件操作（知识点：文件读写/持久化）
/*
知识点学习：
1. 文件流：ofstream(写文件)、ifstream(读文件)、fstream(读写)
2. 文本文件读写：将学生信息保存到本地文件，读取文件恢复数据
任务：实现学生信息写入文件、从文件读取学生信息
*/
/*
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student {
public:
    string id;
    string name;
    float score;
    Student(){}
    Student(string id, string name, float score):id(id),name(name),score(score){}
};

int main() {
    // 1. 写入文件：ofstream
    ofstream outFile("student.txt");
    if(outFile.is_open()) {
        Student s1("2025001", "张三", 95);
        // 写入数据，用空格分隔
        outFile << s1.id << " " << s1.name << " " << s1.score << endl;
        outFile.close();
        cout << "学生信息已写入文件" << endl;
    }

    // 2. 读取文件：ifstream
    ifstream inFile("student.txt");
    if(inFile.is_open()) {
        Student s2;
        inFile >> s2.id >> s2.name >> s2.score;
        cout << "从文件读取：" << s2.id << " " << s2.name << " " << s2.score << endl;
        inFile.close();
    }
    return 0;
}
*/

// ==================== 阶段9：异常处理（知识点：try-catch-throw/异常处理）
/*
知识点学习：
1. 异常处理：程序出错时不崩溃，优雅处理错误
2. 关键字：try(检测异常)、throw(抛出异常)、catch(捕获异常)
任务：对成绩输入、文件操作添加异常处理
*/
/*
#include <iostream>
#include <stdexcept>
using namespace std;

// 设置成绩，非法则抛出异常
void setScore(float score) {
    if(score <0 || score >100) {
        // 抛出标准异常
        throw invalid_argument("成绩必须在0-100之间！");
    }
    cout << "成绩设置成功：" << score << endl;
}

int main() {
    try {
        // 可能出错的代码
        setScore(150);
    }
    catch(invalid_argument& e) {
        // 捕获并处理异常
        cout << "错误：" << e.what() << endl;
    }
    return 0;
}
*/

// ==================== 阶段10：完整项目整合（所有知识点综合运用）
/*
最终任务要求：整合前面所有知识点，完成完整学生成绩管理系统
必须实现功能：
1. 添加学生信息（支持本科生/研究生，多态）
2. 显示所有学生信息
3. 按成绩排序（STL+运算符重载）
4. 按学号查找学生
5. 修改学生成绩
6. 保存信息到文件
7. 从文件加载信息
8. 异常处理（非法输入、文件不存在）
9. 泛型函数：通用打印、通用查找
10. 面向对象完整设计
*/

// ==================== 完整项目代码（直接复制运行，所有知识点终极大整合）
/*
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <stdexcept>
#include <iomanip>

using namespace std;

// 抽象人类：纯虚函数 → 多态基础
class Person {
public:
    virtual void showInfo() const = 0;
    virtual string getType() const = 0;
    virtual ~Person() = default;
};

// 学生类：继承抽象类，封装+构造函数+运算符重载
class Student : public Person {
protected:
    string id;
    string name;
    float score;

public:
    Student() : id("未知"), name("未知"), score(0.0f) {}
    Student(string id, string name, float score) {
        if (score < 0 || score > 100) throw invalid_argument("成绩非法");
        this->id = id;
        this->name = name;
        this->score = score;
    }

    void setScore(float s) {
        if (s <0 || s>100) throw invalid_argument("成绩必须0-100");
        score = s;
    }

    void showInfo() const override {
        cout << left << setw(10) << getType()
             << setw(15) << id
             << setw(10) << name
             << setw(8) << score << endl;
    }

    string getType() const override { return "本科生"; }
    string getId() const { return id; }
    float getScore() const { return score; }

    bool operator>(const Student& other) const {
        return score > other.score;
    }
};

// 研究生类：继承学生 → 继承特性
class GraduateStudent : public Student {
private:
    string research;
public:
    GraduateStudent(string id, string name, float score, string r)
        : Student(id, name, score), research(r) {}

    void showInfo() const override {
        Student::showInfo();
        cout << "        研究方向：" << research << endl;
    }

    string getType() const override { return "研究生"; }
};

// 泛型函数模板：通用查找
template<typename T, typename V>
int findIndex(const vector<T>& vec, const V& value) {
    for (int i=0; i<vec.size(); i++) {
        if (vec[i]->getId() == value) return i;
    }
    return -1;
}

// 管理类：核心逻辑
class ScoreManager {
private:
    vector<Person*> students;

public:
    ~ScoreManager() {
        for (auto p : students) delete p;
    }

    void addStudent(Person* p) {
        students.push_back(p);
    }

    void showAll() {
        cout << "\n=== 所有学生信息 ===" << endl;
        for (auto p : students) p->showInfo();
    }

    void sortByScore() {
        sort(students.begin(), students.end(), [](Person* a, Person* b) {
            Student* s1 = dynamic_cast<Student*>(a);
            Student* s2 = dynamic_cast<Student*>(b);
            return s1->getScore() > s2->getScore();
        });
        cout << "排序完成！" << endl;
    }

    void saveToFile() {
        ofstream file("score.txt");
        if (!file) throw runtime_error("文件打开失败");
        for (auto p : students) {
            Student* s = dynamic_cast<Student*>(p);
            file << s->getType() << " " << s->getId() << " " << s->getScore() << endl;
        }
        file.close();
        cout << "数据已保存到文件" << endl;
    }
};

// 主函数：程序入口
int main() {
    try {
        ScoreManager manager;
        manager.addStudent(new Student("2025001", "张三", 95));
        manager.addStudent(new GraduateStudent("2025002", "李四", 92, "AI"));

        manager.showAll();
        manager.sortByScore();
        manager.showAll();
        manager.saveToFile();
    }
    catch (exception& e) {
        cout << "系统异常：" << e.what() << endl;
    }
    return 0;
}
*/