#include <iostream>
#include <string>
#include <map>
#include <cstdlib>
#include <limits>
using namespace std;
struct Book //结构体/类名首字母大写
{
    string titleid;
    string author;
    string publicationdate;
};

class Teacher //结构体/类名首字母大写
{
public:
    string t_name;
    int    t_id;
    char   t_permission;
    map<string, string> borrowedbooks;
    void setteacher(string name1, int id1, char permission1)
    {
        t_name = name1;
        t_id = id1;
        t_permission = permission1;
    }


    void show()
    {
        cout << "姓名：" << t_name << endl;
        cout << "ID：" << t_id << endl;
        cout << "权限：" << t_permission << endl;

    }

    void clearTeacher()
    {
        t_name = "";          
        t_id = 0;             
        t_permission = 'N';   
       
        cout << "当前教师信息已清空！" << endl;
    }
};





int main() {
    //1. 把单个`book a1`改为`book books[10]`（最多存10本书），新增`int bookCount = 1`记录已存书籍数（初始化1本示例书）；
    Book books[10];
   
    int bookCount = 0; 

    Teacher teachers[10];

    int teacherCount = 0;
    while (true) {
        cout << " * * * * * * * * * * * * * * * *" << endl;
        cout << " * * 欢迎进入图书馆管理系统！* * " << endl;
        cout << " * * * * * * * * * * * * * * * *" << endl;
        cout << " * * 查询书籍请按1       * * * *" << endl;
        cout << " * * 导入人员信息请按2   * * * *" << endl;
        cout << " * * 删除人员信息请按3   * * * *" << endl;
        cout << " * * 查询借阅情况请按4  * * * *" << endl;
        cout << " * * 添加书籍请按5      * * * *" << endl;
        cout << " * * 退出系统请按6      * * * *" << endl;
        cout << " * * * * * * * * * * * * * * * *" << endl;
        cout << " * * * * * * * * * * * * * * * *" << endl;

      
        cout << "请输入您的选择：" << endl;
        int n;
    
        // 修复1：检测非数字输入，重置std::cin状态
        if (!(std::cin >> n)) {
            std::cin.clear(); // 重置std::cin错误状态
            // 清空缓冲区所有错误字符（比如w、换行）
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            n = 0; // 让switch走default，和原有逻辑一致
        }


        switch (n)
        {
        case 1: {
            cout << "书籍信息如下：" << endl;
            for (int i = 0; i < bookCount; i++) 
            {
                cout << "书籍名称：" << books[i].titleid << endl;
                cout << "作者：" << books[i].author << endl;
                cout << "出版时间：" << books[i].publicationdate << endl;
                cout << "-----------------------------" << endl;
            }
            //做出循环，遍历数组(图书信息)
            break;
        }
        case 2: {
            cout << "请输入名字" << endl;
            string name;
            std::cin >> name;
            cout << "请输入ID" << endl;
            int id;
            std::cin >> id;
            cout << "请输入权限" << endl;
            char permission;
            std::cin >> permission;
            if (std::cin.fail() || std::cin.peek() != '\n') {
                std::cin.clear(); // Clear the error flag
                std::cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
                cout << "输入无效，请输入一个字符：" << std::endl;
                std::cin >> permission;
            }
            if (teacherCount >= 10) {
                cout << "存储已满，无法添加更多教师。" << endl;
            } else {
                teachers[teacherCount].setteacher(name, id, permission);
                teacherCount++;
                cout << "教师信息添加成功！" << endl;
            }
            break;
        }
        case 3:{
            cout << "请输入要删除的教师ID" << endl;
            int clearID;
            cin >> clearID;
            for (int i = 0;i <10; i++)
            {
                if(teachers[i].t_id == clearID)
                {
                    teachers[i].clearTeacher();
                    break;
                }
            }

        }

        case 4: {
              cout <<"请输入查询的教师ID"<<endl;
              int searchId;
              cin >> searchId;
              for(int i = 0; i <=10; i++) 
              {
                  if (teachers[i].t_id == searchId) 
                  {
                      teachers[i].show();
                      break;
                  }
              }
              
           
            break;
        }
        case 5: {
            cout << "请输入书籍名称" << endl;
            string title;
            std::cin >> title;
            cout << "请输入作者" << endl;
            string author;
            std::cin >> author;
            cout << "请输入出版时间" << endl;
            string publicationdate;
            std::cin >> publicationdate;
          
                if (bookCount >= 10) {
                    cout << "存储已满，无法添加更多书籍。" << endl;
                } else {
                    books[bookCount].titleid = title;
                    books[bookCount].author = author;
                    books[bookCount].publicationdate = publicationdate;
                    bookCount++;
                    cout << "书籍添加成功！" << endl;
                }
            break;
        }
        case 6: {
            cout << "退出系统" << endl;//1. 补充 `case 4` 分支（退出系统），输入4时打印“退出系统”并结束程序；
            return 0;
        }
        default: {
            cout << "输入错误，请选择1-4" << endl;//2. 给 `switch` 添加 `default` 分支，输入非1-4的数字时提示“输入错误，请选择1-4”；
            break;
        }

        }
        cout << "按回车继续";
        std::cin >> n;
        system("cls");

    }

    return 0;
}
/*
---

## 第一阶段：修复现有代码问题（基础必做）
### 任务1：修正语法/逻辑错误，让代码“真能用”
#### 目标
修复现有代码中能运行但逻辑残缺、语法不规范的问题，保证系统能正常响应菜单选择。
#### 具体要求

2. 给 `switch` 添加 `default` 分支，输入非1-4的数字时提示“输入错误，请选择1-4”；
3. 优化“导入人员信息”逻辑：现有代码是硬编码“张三”，改为**让用户手动输入**教师姓名、ID、权限、借阅书籍、借阅时间（用`std::cin`接收输入，传给`setteacher`）；
4. 修复交互体验：每个功能执行完后，暂停程序（比如`std::cin.get()`），让用户看完结果再退出，而非直接结束。

#### 验收标准
- 输入1：正常显示书籍信息；
- 输入2：提示用户输入教师信息，输入完成后成功保存；
- 输入3：显示用户刚输入的教师借阅信息；
- 输入4：打印“退出系统”并结束程序；
- 输入5：提示“输入错误，请选择1-4”。

---

## 第二阶段：扩展基础功能（核心练习）
### 任务2：支持多本书/多个教师的存储（数组应用）
#### 目标
摆脱“只能存1本书、1个教师”的限制，用数组实现多数据存储，练习数组遍历、增删逻辑。
#### 具体要求

2. 新增“添加书籍”功能（菜单加选项5）：用户输入书名、作者、出版时间，存入`books`数组，`bookCount++`；
3. 优化“查询书籍”功能（选项1）：遍历`books`数组，显示所有已存储的书籍信息（而非只显示1本）；
4. 把单个`teacher b1`改为`teacher teachers[10]`（最多存10个教师），新增`int teacherCount = 0`记录数量，“导入人员信息”（选项2）时存入数组，`teacherCount++`；
5. 优化“查询借阅情况”（选项3）：遍历`teachers`数组，显示所有教师的借阅信息。

#### 验收标准
- 选5添加多本书后，选1能看到所有添加的书籍；
- 选2添加多个教师后，选3能看到所有教师的借阅信息；
- 数组存满10个时，添加新数据提示“存储已满”。

### 任务3：新增“删除教师借阅信息”功能（数组删除逻辑）
#### 目标
练习数组元素的删除逻辑（前移覆盖），理解“索引操作”和“边界判断”。
#### 具体要求
1. 菜单新增选项6：“删除教师借阅信息”；
2. 用户输入要删除的教师ID，遍历`teachers`数组找到对应教师；
3. 找到则删除（数组元素前移覆盖），`teacherCount--`；未找到则提示“无该教师ID”；
4. 注意边界：无教师信息时，删除功能提示“暂无借阅信息”。

#### 验收标准
- 添加2个教师后，删除其中1个，再查询能看到只剩1个；
- 删除不存在的ID，提示“无该教师ID”；
- 无教师信息时选删除，提示“暂无借阅信息”。

---

## 第三阶段：优化代码结构（面向对象基础）
### 任务4：规范命名+封装功能（代码可读性/可维护性）
#### 目标
摆脱“拼音命名”“裸逻辑”，养成良好的编码习惯，练习函数封装。
#### 具体要求
1. 命名规范：
   - 结构体/类名首字母大写：`struct book`→`struct Book`，`class teacher`→`class Teacher`；
   - 成员变量改用英文：`shuming`→`title`，`zuozhe`→`author`，`chubanshijian`→`publishDate`，`t_name`→`name`等；
2. 功能封装：
   - 把“查询书籍”“添加书籍”“添加教师”“删除教师”等逻辑封装成独立函数（比如`void queryBooks(Book books[], int count)`、`void addTeacher(Teacher teachers[], int &count)`）；
   - 主函数只保留菜单逻辑，调用封装后的函数，让主函数更简洁。

#### 验收标准
- 变量/类名无拼音，符合C++通用规范；
- 主函数代码行数减少，核心逻辑在独立函数中；
- 函数参数清晰（比如传数组+数量，删除功能传引用修改数量）。

### 任务5：新增学生类（继承练习）
#### 目标
练习类的继承，理解“父类/子类”“公共属性/独有属性”的设计思路。
#### 具体要求
1. 定义父类`LibraryMember`（图书馆成员），包含公共属性：`name`、`id`、`borrowedBook`、`borrowTime`，以及公共方法`showInfo()`；
2. 让`Teacher`类继承`LibraryMember`，新增独有属性`permission`（权限），重写`showInfo()`显示权限；
3. 新增`Student`子类，继承`LibraryMember`，新增独有属性`grade`（年级），重写`showInfo()`显示年级；
4. 菜单新增选项7：“添加学生借阅信息”，选项8：“查询所有成员（教师+学生）”。

#### 验收标准
- 学生类能正常添加，显示信息时包含年级；
- 教师类显示信息时包含权限；
- 查询所有成员时，能同时显示教师和学生的信息。

---

## 第四阶段：进阶特性（可选，提升能力）
### 任务6：改用map容器管理数据（STL练习）
#### 目标
摆脱数组的“固定大小”限制，练习STL容器的使用，提升数据查询效率。
#### 具体要求
1. 把存储书籍的数组`Book books[10]`改为`map<string, Book>`（键：书籍ISBN/书名，值：Book对象）；
2. 把存储教师/学生的数组改为`map<string, Teacher>`和`map<string, Student>`（键：教师/学生ID）；
3. 优化“查询/删除”功能：通过ID/书名直接查找，无需遍历数组；
4. 新增“按书名查询书籍”功能：输入书名，快速找到对应书籍信息。

#### 验收标准
- 添加书籍/成员后，通过ID/书名能快速查询，效率比数组高；
- map自动去重（相同ID/书名无法重复添加）。

### 任务7：新增“书籍借阅状态”+“逾期判断”（逻辑练习）
#### 目标
练习日期处理、条件判断，提升业务逻辑设计能力。
#### 具体要求
1. 给`Book`结构体新增属性`status`（借阅状态：0=可借，1=已借出）；
2. 给`LibraryMember`新增属性`returnTime`（应归还时间，格式：YYYY-MM-DD）；
3. 新增“借阅书籍”功能：用户选择书籍，判断是否可借，可借则修改状态为已借出，绑定到借阅人；
4. 新增“逾期查询”功能：对比当前日期（简化为手动输入）和应归还时间，提示“XX用户借阅的XX书已逾期”。

#### 验收标准
- 已借出的书籍无法再次借阅；
- 输入当前日期后，能正确判断并提示逾期信息。

---

## 练习建议
1. 按阶段完成：先做第一、二阶段（基础），再做第三阶段（面向对象核心），第四阶段根据掌握情况选做；
2. 每完成一个任务，先测试所有功能是否正常，再进行下一个；
3. 遇到问题先自己排查（比如数组越界、继承语法错误），卡壳时可以对照之前给你的优化代码参考。

## 验收小技巧
每完成一个任务，用“场景测试”验证：
- 比如完成任务2后，测试“添加3本书→查询→看到3本”“添加2个教师→删除1个→查询只剩1个”；
- 完成任务5后，测试“添加1个教师+1个学生→查询所有成员→能看到教师权限和学生年级”。

通过这些任务，你不仅能完善图书馆系统，还能掌握C++的核心知识点：数组操作、类与继承、函数封装、STL容器、业务逻辑设计，是非常贴合新手的实战练习～*/
