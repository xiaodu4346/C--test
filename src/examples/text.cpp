#include <iostream>
#include <string>
#include <map>
#include <cstdlib>
#include <limits>
#include <vector>
#include <fstream>
#include <algorithm>
using namespace std;

const int TEACHER_MAX_COUNT = 10;
const int BOOK_MAX_COUNT = 10;


template <typename T>
void getCorrectCin(T& data)
{
    while (true)
    {
        if (!(cin >> data))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "请重新输入正确的数据" << endl;
        }
        else
        {
            break;
        }
    }
}

void getCorrectPermission(char& permission)
{
    while (true)
    {
        if (cin >> permission) 
        {
            if (permission == 'T'||permission == 'F')
            {
                break;
           }
            else
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "请重新输入正确的权限T或者F" << endl;
            }
        }
       
    }
}


struct Book
{
    int titleId;
    string author;
    string publicationDate;
    bool isBorrowed = false;

};


class Teacher
{
public:
    string name;
    int    id;
    char   permission;
    vector<int>borrowedBookId;
    void setTeacher(string newName, int newId, char newPermission)
    {
        name = newName;
        id = newId;
        permission = newPermission;
    }

    void show()
    {
        std::cout << "姓名：" << name << endl;
        std::cout << "ID：" << id << endl;
        std::cout << "权限：" << permission << endl;
    }

    void clearTeacher()
    {
        name = "";
        id = 0;
        permission = 'N';

        std::cout << "当前教师信息已清空！" << endl;
    }

};


class Library 
{
private:
    Book books[BOOK_MAX_COUNT];
    int bookCount;
    Teacher teachers[TEACHER_MAX_COUNT];
    int teacherCount;

public:
    Library(): bookCount(0),teacherCount(0) {}

    void queryBooks() 
    {
        std::cout << "书籍信息如下：" << endl;
        for (int i = 0; i < bookCount; i++)
        {
            std::cout << "书籍名称：" << books[i].titleId << endl;
            std::cout << "作者：" << books[i].author << endl;
            std::cout << "出版时间：" << books[i].publicationDate << endl;
            std::cout << "-----------------------------" << endl;
        }
        if (bookCount == 0) {
            cout << "" << endl;

            cout << "(暂未添加书籍信息)" << endl;
        }
    }

    void addBooks()
    {
        std::cout << "请输入书籍ID" << endl;
        int title;
        getCorrectCin(title);
        std::cout << "请输入作者" << endl;
        string author;
        getCorrectCin(author);
        std::cout << "请输入出版时间" << endl;
        string publicationDate;
        getCorrectCin(publicationDate);

        if (bookCount >= 10) 
        {
            std::cout << "存储已满，无法添加更多书籍。" << endl;
        }
        else 
        {
            books[bookCount].titleId = title;
            books[bookCount].author = author;
            books[bookCount].publicationDate = publicationDate;
            bookCount++;
            std::cout << "书籍添加成功！" << endl;
        }
    }

    void addTeachers()
    {
        std::cout << "请输入名字" << endl;
        string name;
        getCorrectCin(name);
        std::cout << "请输入ID" << endl;
        int id;
        getCorrectCin(id);
        std::cout << "请输入权限" << endl;
        char permission;
        getCorrectPermission(permission);
        if (teacherCount >= 10) 
        {
            std::cout << "存储已满，无法添加更多教师。" << endl;
        }
        else 
        {
            teachers[teacherCount].setTeacher(name, id, permission);
            teacherCount++;
            std::cout << "教师信息添加成功！" << endl;
        }
    }

    void deleteTeachers()
    {
        std::cout << "请输入要删除的教师ID" << endl;
        int clearId;
        getCorrectCin(clearId);
       
        bool isFoundTeacher = true;
        for (int i = 0; i < teacherCount; i++)
        {
            if(teachers[i].id == clearId) 
            {
                teachers[i].clearTeacher();
                isFoundTeacher = false;
                teacherCount --;
                break;
            }
        }
        if (isFoundTeacher)
        {
            cout << "查无此人" << endl;
        }
    }

    void showTeacher()
    {
        std::cout << "下面是所有老师信息" << endl;
        for (int i = 0; i < teacherCount; i++)
        {
            cout << teachers[i].name << endl;
            cout << teachers[i].id << endl;
            cout << teachers[i].permission << endl;
            cout << "-----------------------------" << endl;
        }
        if (teacherCount == 0) 
        {
            cout << "" << endl;

            cout << "(暂未添加老师信息)" << endl;
        }
        
    }

    void borrowBooks()
    {
        cout << "请输入借阅书籍的老师姓名" << endl;
        string borrowName;
        getCorrectCin(borrowName);
        cout << "请再输入借阅书籍的老师ID" << endl;
        int borrowId;
        getCorrectCin(borrowId);
        cout << "请最后再输入该教师借阅的书籍ID" << endl;
        int titleId;
        getCorrectCin(titleId);
        bool isFoundBook = true;                                
        for (int i = 0; i < teacherCount; i++)
        {
            if (teachers[i].name == borrowName && teachers[i].id == borrowId)
            {
                if (books[i].isBorrowed == false && teachers[i].permission == 'T')
                {
                    teachers[i].borrowedBookId.push_back(titleId);
                    isFoundBook = false;
                    books[i].isBorrowed = true;
                    break;
                }
            }
        }
        if (isFoundBook)
        {
            cout << "你输入的老师信息有误或书籍不存在" << endl;
        }
    }

    void returnBooks()
    {
        cout << "请输入归还书籍的老师姓名" << endl;
        string borrowName;
        getCorrectCin(borrowName);
        cout << "请再输入归还书籍的老师ID" << endl;
        int returnId;
        getCorrectCin(returnId);
        cout << "请最后再输入该教师归还的书籍ID" << endl;
        int titleId;
        getCorrectCin(titleId);
        bool isFoundBook = true;
        for (int i = 0; i < TEACHER_MAX_COUNT; i++)
        {
            if (teachers[i].name == borrowName && teachers[i].id == returnId) 
            {
                if (books[i].isBorrowed == true)
                {
                    auto new_end = remove(teachers[i].borrowedBookId.begin(), teachers[i].borrowedBookId.end(), titleId);
                    teachers[i].borrowedBookId.erase(new_end, teachers[i].borrowedBookId.end());
                    isFoundBook = false;
                    books[i].isBorrowed = false;
                }
            }
        }
        if (!(isFoundBook))
        {
            cout << "你输入的老师信息有误或书籍不存在" << endl;
        }
    }

    void queryTeacher()
    {
        cout << "请输入查询老师的姓名" << endl;
        string queryName;
        getCorrectCin(queryName);
        cout << "请再输入查询老师的ID" << endl;
        int queryId;
        getCorrectCin(queryId);
        bool isquery = false;
        for (int i = 0; i < TEACHER_MAX_COUNT; i++)
        {
            if (teachers[i].name == queryName && teachers[i].id == queryId)
            {
                cout << teachers[i].name << endl;
                cout << teachers[i].id << endl;
                cout << teachers[i].permission << endl;
                cout << teachers[i].borrowedBookId[i] << endl;//想要输出vector数组中指定的内容未实现
                isquery = true;
            }
        }
        if (!(isquery))
        {
            cout << "输入的老师信息有误或不存在" << endl;
        }
    }
    void saveData();

    void loadingData();
};

void Library::saveData()
{
    ofstream outFile("library_data.txt");
    if (!outFile.is_open()) {
        cerr << "文件打开失败，无法写入！" << endl;
    }
    outFile << bookCount << endl;
    for (int i = 0; i < bookCount; i++)
    {
        outFile << books[i].titleId << endl;
        outFile << books[i].author << endl;
        outFile << books[i].publicationDate << endl;
        outFile << books[i].isBorrowed << endl;
    }
    outFile << teacherCount << endl;
    for (int i = 0; i < teacherCount; i++)
    {
        outFile << teachers[i].name << endl;
        outFile << teachers[i].id << endl;
        outFile << teachers[i].permission << endl;
    }
    cout << "数据保存成功" << endl;
    outFile.close();
}

void Library::loadingData()
{
    ifstream inFile("library_data.txt");
    if (!inFile.is_open()) {
        cerr << "文件打开失败，无法读取！" << endl;
    }
    inFile >> bookCount;
    for (int i = 0; i < bookCount; i++)
    {
        inFile >> books[i].titleId;
        inFile >> books[i].author;
        inFile >> books[i].publicationDate;
        inFile >> books[i].isBorrowed;
    }
    inFile >> teacherCount;
    for (int i = 0; i < teacherCount; i++)
    {
        inFile >> teachers[i].name;
        inFile >> teachers[i].id;
        inFile >> teachers[i].permission;
    }
    inFile.close();
}

int main()
{
    Library manager;
     manager.loadingData();
    while (true) 
    {
        std::cout << " ===============================" << endl;
        std::cout << " === 欢迎进入图书馆管理系统！=== " << endl;
        std::cout << " ===============================" << endl;
        std::cout << " * * 查询所有书籍请按1   * * * *" << endl;
        std::cout << " * * 显示人员信息请按2   * * * *" << endl;
        std::cout << " * * 添加人员信息请按3   * * * *" << endl;
        std::cout << " * * 删除人员信息请按4   * * * *" << endl;
        std::cout << " * * 添加借阅信息请按5   * * * *" << endl;
        std::cout << " * * 添加归还信息请按6   * * * *" << endl;
        std::cout << " * * 查询借阅信息请按7   * * * *" << endl;
        std::cout << " * * 添加书籍请按8       * * * *" << endl;
        std::cout << " * * 保存数据请按9       * * * *" << endl;
        std::cout << " * * 退出系统请按10      * * * *" << endl;
        std::cout << " ===============================" << endl;
        std::cout << " ===============================" << endl;

        std::cout << "请输入您的选择：" << endl;
        int menuChoice;

        getCorrectCin(menuChoice);

        if (menuChoice == 1){
            manager.queryBooks();
        }
        else if (menuChoice == 2){ 
           manager.showTeacher();
        }
        else if (menuChoice == 3){
            manager.addTeachers();
        }
        else if (menuChoice == 4){
            manager.deleteTeachers();
        }
        else if (menuChoice == 5){
            manager.borrowBooks();
        }
        else if (menuChoice == 6){
            manager.returnBooks();
        }
        else if (menuChoice == 7) {
            manager.queryTeacher();
        }
        else if (menuChoice == 8){
            manager.addBooks();
        }
        else if (menuChoice == 9) {
            manager.saveData();
        }
        else if (menuChoice == 10){
            std::cout << "退出系统" << endl;
            return 0;
        }
        else {
            std::cout << "输入错误，请选择1-9" << endl;
        }

        std::cout << "按回车继续" << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        std::cin.get();
        system("cls");
    }
    return 0;
}
/*你现在有了一个基础的图书馆管理系统雏形，包含书籍和教师信息的增删查功能，但功能还比较基础且存在一些待完善的细节。接下来我为你设计了**分阶段、由浅入深**的练习任务，帮助你逐步完善这个系统，同时巩固C++核心知识点。


## 一、基础修复与优化任务（必做）

### 任务2：完善基础功能的用户体验
1. 为所有功能添加“空数据”提示：比如查询书籍时如果没有任何书籍，提示“暂无书籍信息”；删除教师时如果没找到对应ID，提示“未找到该ID的教师”。
2. 优化输入清理逻辑：在每次输入（如书籍名称、教师ID）后，确保输入缓冲区无残留垃圾数据，避免后续输入出错。
3. 为教师权限添加合法性校验：规定权限只能是`T`（有借阅权限）或`F`（无借阅权限），输入其他字符时提示错误并重新输入。

## 二、核心功能扩展任务（进阶）
### 任务3：实现书籍借阅/归还功能
基于现有代码的`Teacher`类中`borrowedBooks`（键：书籍ID，值：借阅日期），新增以下功能：
1. **借阅书籍**：
   - 前置条件：教师存在、书籍存在、教师有借阅权限（`permission='T'`）、书籍未被借出、教师借阅数量不超过限制（比如最多借3本）。
   - 实现逻辑：菜单新增选项6（借阅书籍），输入教师ID和书籍ID，校验通过后将书籍ID和当前日期存入教师的`borrowedBooks`，并标记书籍为“已借出”（需为`Book`结构体新增`bool isBorrowed`字段）。
2. **归还书籍**：
   - 菜单新增选项7（归还书籍），输入教师ID和书籍ID，校验通过后从教师的`borrowedBooks`中删除该书籍，并将书籍的`isBorrowed`改为`false`。
3. **查询教师借阅记录**：
   - 菜单新增选项8（查询教师借阅记录），输入教师ID，展示该教师已借阅的所有书籍信息（书籍名称、作者、借阅日期）。

### 任务4：实现书籍/教师的查询优化
1. **按条件查询书籍**：新增选项9（按条件查书籍），支持按“书籍名称模糊查询”“作者查询”“出版日期查询”。
2. **查询所有教师信息**：新增选项10（查询所有教师），展示所有教师的基本信息，以及每个教师当前借阅的书籍数量。

### 任务5：实现数据持久化（选做）
将书籍和教师信息保存到文件中，避免程序退出后数据丢失：
1. **保存数据**：菜单新增选项11（保存数据），将`Library`中的`books`和`teachers`数组写入`library_data.txt`文件。
2. **加载数据**：程序启动时自动读取`library_data.txt`中的数据，恢复到`books`和`teachers`数组中（如果文件不存在则跳过）。

## 三、代码架构优化任务（高阶）
### 任务6：重构代码结构
1. 将`Book`结构体和`Teacher`类、`Library`类分别拆分到独立的头文件（`.h`）和源文件（`.cpp`）中（如`Book.h`、`Teacher.h`、`Library.h`、`Library.cpp`），避免所有代码都写在一个文件中。
2. 封装私有成员：`Teacher`类中的`name`、`id`、`permission`当前是`public`，改为`private`，并提供对应的`getter/setter`方法（如`getName()`、`setName()`）。
3. 替换数组为容器：将`Library`中存储书籍和教师的数组（`Book books[BOOK_MAX_COUNT]`、`Teacher teachers[TEACHER_MAX_COUNT]`）替换为`std::vector`，取消数量限制（`TEACHER_MAX_COUNT`、`BOOK_MAX_COUNT`），让系统更灵活。

### 任务7：添加异常处理
为关键操作（如文件读写、输入校验、借阅/归还逻辑）添加异常处理：
1. 自定义异常类（如`BookNotExistException`、`TeacherNoPermissionException`）。
2. 在可能出错的地方抛出异常，并在`main`函数中捕获异常，给出友好的错误提示。

---

### 总结
1. **基础阶段**：先修复代码BUG，优化输入输出和用户体验，确保系统能稳定运行。
2. **进阶阶段**：核心是实现书籍借阅/归还的业务逻辑，完善查询功能，理解“关联数据”（教师-书籍）的处理方式。
3. **高阶阶段**：重点是代码架构优化（模块化、封装、容器替换）和健壮性提升（异常处理、数据持久化），贴近实际项目开发规范。

你可以按照这个梯度逐步完成，每完成一个任务都可以运行测试，确保功能正常后再进行下一个。如果在某个任务中遇到具体问题（比如借阅逻辑的实现、文件读写的语法），可以随时问我。*/