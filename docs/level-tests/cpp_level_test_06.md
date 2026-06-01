# C++ 水平测试 - 第六阶段：智能指针与现代内存管理

> 说明：本阶段测试你对 `unique_ptr` 和 `shared_ptr` 的理解，告别手动 `new/delete`。
>
> **完成方式**：在当前目录创建 `test_answer_06.cpp` 文件，使用 `-std=c++17` 编译。

**编译命令**：
```powershell
g++ -std=c++17 test_answer_06.cpp -o test_answer_06
```

**模板代码**：
```cpp
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

int main() {
    // 你的代码
    return 0;
}
```

---

## 一、任务题

### 任务 1：unique_ptr —— 独占所有权
1. 用 `make_unique<int>(100)` 创建一个 `unique_ptr<int>`
2. 用 `*ptr` 解引用，输出指针指向的值
3. 用 `make_unique<string>("hello")` 创建一个 `unique_ptr<string>`
4. 用 `->` 调用 `string` 的成员函数（如 `.length()`），输出结果
5. 用 `.get()` 获取内部原始指针地址，输出地址
6. 尝试写一行 `auto p2 = p1;`，编译看看报错（然后注释掉），体会 `unique_ptr` **不能复制**
7. 用 `move` 转移所有权：`auto p3 = move(p1);` 然后检查 `p1` 是否为空（`if (!p1)`）

**提示**：
- `make_unique<T>(参数)` 是 C++14 引入的，比直接 `new` 更安全
- `move(p1)` 后，`p1` 不再拥有这块内存，`p3` 接管

---

### 任务 2：shared_ptr —— 共享所有权
1. 用 `make_shared<int>(200)` 创建 `shared_ptr<int> p1`
2. 输出 `*p1` 的值
3. 创建 `shared_ptr<int> p2 = p1;`（共享所有权，合法）
4. 输出 `p1.use_count()` 和 `p2.use_count()`，观察是否相等（应该都是 2）
5. 在内部花括号 `{}` 中创建 `p3 = p1`，输出 `use_count()`（应该是 3）
6. 花括号结束后，`p3` 自动销毁，再输出 `p1.use_count()`（应该变回 2）
7. 调用 `p2.reset()`，输出 `p1.use_count()`（应该变为 1）
8. 调用 `p1.reset()`，此时引用计数为 0，对象被自动释放

**提示**：
- `use_count()` 返回当前引用计数
- `reset()` 表示当前 `shared_ptr` 放弃管理权

---

### 任务 3：综合应用 —— 智能指针 + 类 + STL
定义一个简单的 `Student` 类：
```cpp
class Student {
public:
    string name;
    int age;
    Student(string n, int a) : name(n), age(a) {
        cout << "构造函数：" << name << endl;
    }
    ~Student() {
        cout << "析构函数：" << name << endl;
    }
    void show() const {
        cout << "姓名：" << name << ", 年龄：" << age << endl;
    }
};
```

在 `main` 中完成：
1. 创建 `vector<shared_ptr<Student>> students;`
2. 用 `make_shared<Student>(...)` 添加 3 个学生
3. 用范围 for 循环遍历，调用 `->show()` 输出信息
4. 查找学生 "李四"：找到后输出 "找到李四" 并调用 `show()`
5. 输出 `students[0].use_count()`（此时应该是 1）
6. 再定义 `shared_ptr<Student> extra = students[0];`，再次输出 `use_count()`（变为 2）
7. 调用 `extra.reset()`，再次输出 `use_count()`（变回 1）
8. 观察函数结束时所有对象的析构输出

---

## 核心目标
- 理解为什么需要智能指针（避免内存泄漏）
- 掌握 `unique_ptr`：独占所有权，不能复制，可以 `move`
- 掌握 `shared_ptr`：共享所有权，引用计数自动管理生命周期
- 能结合 STL 容器使用智能指针管理对象
