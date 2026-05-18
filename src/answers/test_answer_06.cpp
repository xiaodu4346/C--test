/**
 * C++ 水平测试 - 第六阶段：智能指针与现代内存管理
 * 编译命令：g++ test_answer_06.cpp -o test_answer_06 -std=c++17
 * 
 * 本阶段目标：
 * 1. 理解为什么需要智能指针（告别手动 new/delete，避免内存泄漏）
 * 2. 掌握 unique_ptr：独占所有权，不能复制
 * 3. 掌握 shared_ptr：共享所有权，引用计数自动管理生命周期
 * 4. 能结合 STL 容器使用智能指针管理对象
 */

#include <iostream>
#include <memory>    // 智能指针头文件
#include <string>
#include <vector>
using namespace std;


// ============================================================
// ========== 任务 1：unique_ptr —— 独占所有权 ==========
// ============================================================
// 概念：unique_ptr 表示"独占"一块内存，同一时间只能有一个 unique_ptr 指向它。
//       当 unique_ptr 离开作用域时，它会自动 delete 所管理的对象，不需要手动释放！
//       unique_ptr **不能复制**（拷贝构造和拷贝赋值被删除），但可以转移所有权（move）。
//
// 要求：
// 1. 用 make_unique<int>(100) 创建一个 unique_ptr<int>
// 2. 用 *ptr 解引用，输出指针指向的值
// 3. 用 make_unique<string>("hello") 创建一个 unique_ptr<string>
// 4. 用 -> 调用 string 的成员函数（如 .length() 或 .empty()），输出结果
// 5. 用 .get() 获取 unique_ptr 内部保存的原始指针地址，输出地址
// 6. 尝试写一行 "auto p2 = p1;"，编译看看报错（然后注释掉），体会 unique_ptr 不能复制的特性
// 7. 用 move 转移所有权：auto p3 = move(p1); 然后检查 p1 是否为空（if (!p1)）
//
// 提示：
// - make_unique<T>(参数) 是 C++14 引入的，比直接 new 更安全
// - 判断 unique_ptr 是否为空：if (ptr) 表示有值，if (!ptr) 表示为空
// - move(p1) 后，p1 就不再拥有这块内存了，p3 接管

// 请在这里完成任务 1
void task1() {
   unique_ptr<int> p1 = make_unique<int>(100);
   cout << *p1 << endl;
   unique_ptr<string> p2 = make_unique<string>("hello");
   cout << "p2的长度为" << p2->length();
   cout << p1.get() << endl;
   auto p3 =move(p1);

   if(!p1)
   {
    cout << "p1已经为空" << endl;

   }
   if(p3)
   {
    cout << "p3有内容为" << *p3 << endl;

   }

}


// ============================================================
// ========== 任务 2：shared_ptr —— 共享所有权 ==========
// ============================================================
// 概念：shared_ptr 表示"共享"一块内存，多个 shared_ptr 可以同时指向同一个对象。
//       它内部维护一个"引用计数"，记录有多少个 shared_ptr 在管理这个对象。
//       当最后一个 shared_ptr 离开作用域或被 reset 时，引用计数变为 0，自动 delete 对象。
//
// 要求：
// 1. 用 make_shared<int>(200) 创建一个 shared_ptr<int> p1
// 2. 输出 *p1 的值
// 3. 创建 shared_ptr<int> p2 = p1; （这是合法的，共享所有权）
// 4. 输出 p1.use_count() 和 p2.use_count()，观察两者是否相等（应该都是 2）
// 5. 在内部花括号 {} 中创建 p3 = p1，输出 use_count()（应该是 3）
// 6. 花括号结束后，p3 自动销毁，再输出 p1.use_count()（应该变回 2）
// 7. 调用 p2.reset()，输出 p1.use_count()（应该变为 1）
// 8. 调用 p1.reset()，此时引用计数为 0，对象被自动释放
//
// 提示：
// - use_count() 返回当前引用计数（多少个 shared_ptr 共享该对象）
// - reset() 表示当前 shared_ptr 放弃对该对象的管理权
// - make_shared<T>(参数) 是创建 shared_ptr 的最佳方式

// 请在这里完成任务 2
void task2() {
    shared_ptr<int> p4 = make_shared<int>(200);
    cout << *p4 << endl;
    shared_ptr<int>p5 =p4;
    cout << p4.use_count() << endl;
    cout << p5.use_count() << endl;
    {
        shared_ptr<int> p6=p4;
        cout << p6.use_count() << endl;
        cout << p4.use_count() << endl;
    }
    p5.reset();
    cout << p4.use_count() << endl;
    p4.reset();
    cout << p4.use_count() << endl;


}


// ============================================================
// ========== 任务 3：综合应用 —— 智能指针 + 类 + STL ==========
// ============================================================
// 目标：用 shared_ptr 管理自定义类的对象，并放入 vector 中，模拟"学生管理系统"。
//       体会"不需要手动 delete"的便利。
//
// 步骤 1：在下面定义一个简单的 Student 类
//   class Student {
//   public:
//       string name;
//       int age;
//       Student(string n, int a) : name(n), age(a) {
//           cout << "构造函数：" << name << endl;
//       }
//       ~Student() {
//           cout << "析构函数：" << name << endl;
//       }
//       void show() const {
//           cout << "姓名：" << name << ", 年龄：" << age << endl;
//       }
//   };
//
// 步骤 2：在 task3() 中实现以下功能
//   1. 创建 vector<shared_ptr<Student>> students;
//   2. 用 make_shared<Student>("张三", 20) 添加 3 个学生
//   3. 用范围 for 循环遍历 students，调用 ->show() 输出每个学生信息
//   4. 查找学生 "李四"：遍历 vector，找到后输出 "找到李四" 并调用 show()
//   5. 输出 students[0].use_count()（此时应该是 1，因为 vector 里只有一个 shared_ptr 指向它）
//   6. 再定义一个 shared_ptr<Student> extra = students[0]; 
//      然后输出 students[0].use_count()（此时应该变为 2）
//   7. 调用 extra.reset()，再次输出 use_count()（变回 1）
//   8. task3 函数结束时，students vector 自动销毁，所有 Student 对象自动释放
//      观察析构函数的输出顺序
//
// 提示：
// - shared_ptr 访问成员用 ->，解引用用 *
// - vector 中的元素是 shared_ptr，遍历时用 const auto& s : students
// - 查找时用 if (s->name == "李四")
// - 观察析构函数输出，确认对象真的被自动释放了

// 步骤 1：请在这里定义 Student 类
class Student {
public:
    string name;
    int age;
    
    // 构造函数：对象创建时调用
    Student(string n, int a) : name(n), age(a) {
        cout << "  [构造函数] " << name << " 被创建" << endl;
    }
    
    // 析构函数：对象销毁时调用
    ~Student() {
        cout << "  [析构函数] " << name << " 被销毁" << endl;
    }
    
    // 显示信息
    void show() const {
        cout << "    姓名: " << name << ", 年龄: " << age << endl;
    }
};

// 请在这里完成任务 3
void task3() {
    cout << "  开始添加学生..." << endl;
    
    // 1. 创建 vector，里面存 shared_ptr<Student>
    vector<shared_ptr<Student>> students;
    
    // 2. 添加 3 个学生（make_shared 自动创建对象并包装成 shared_ptr）
    students.push_back(make_shared<Student>("张三", 20));
    students.push_back(make_shared<Student>("李四", 22));
    students.push_back(make_shared<Student>("王五", 21));
    
    // 3. 遍历输出所有学生信息
    cout << "  所有学生信息：" << endl;
    for (const auto& s : students) {
        s->show();
    }
    
    // 4. 查找 "李四"
    cout << "  查找学生 \"李四\"：" << endl;
    bool found = false;
    for (const auto& s : students) {
        if (s->name == "李四") {
            cout << "    ✅ 找到李四！" << endl;
            s->show();
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "    ❌ 未找到李四" << endl;
    }
    
    // 5. 查看 students[0] 的引用计数（此时只有 vector 里的一个 shared_ptr 指向张三）
    cout << "  students[0]（张三）的引用计数: " << students[0].use_count() << endl;
    
    // 6. 再定义一个 extra 指向 students[0]（张三被两个指针共享了）
    shared_ptr<Student> extra = students[0];
    cout << "  extra = students[0] 后，引用计数: " << students[0].use_count() << endl;
    
    // 7. extra 放弃管理权
    extra.reset();
    cout << "  extra.reset() 后，引用计数: " << students[0].use_count() << endl;
    
    cout << "  task3 即将结束，vector 会销毁..." << endl;
    // 8. 函数结束时，students vector 销毁，里面所有 shared_ptr 都销毁
    //    引用计数变为 0，三个 Student 对象自动释放
}


// ============================================================
int main() {
    cout << "===== 第六阶段：智能指针与现代内存管理 =====\n" << endl;

    cout << "--- 任务1：unique_ptr ---" << endl;
    task1();

    cout << "\n--- 任务2：shared_ptr ---" << endl;
    task2();

    cout << "\n--- 任务3：综合应用 ---" << endl;
    task3();

    cout << "\n===== main 函数结束 =====" << endl;
    return 0;
}
