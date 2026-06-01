# C++ 水平测试 - 第四阶段：面向对象基础

> 说明：本阶段测试你对类、对象、封装、继承和多态的掌握。
>
> **完成方式**：在当前目录创建 `test_answer_04.cpp` 文件，将你的代码写在里面。

**模板代码**：
```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    // 你的代码
    return 0;
}
```

---

## 一、任务题

### 任务 1：设计 Student 类
定义一个 `Student` 类，要求如下：

1. **私有成员**：
   - `string name`（姓名）
   - `int age`（年龄）
   - `int scores[3]`（三门成绩）

2. **公有构造函数**：
   - `Student(string n, int a, int s1, int s2, int s3)`

3. **公有成员函数**：
   - `void printInfo()`：输出格式 `"姓名: xxx, 年龄: xx, 成绩: xx xx xx"`
   - `double getAverageScore()`：返回三门成绩的平均分
   - `void setName(string newName)`：修改姓名

4. 在 `main` 中创建 2 个学生对象，调用上述方法测试。

---

### 任务 2：继承与多态
1. 定义基类 `Person`，包含：
   - `protected` 成员：`name`、`age`
   - 构造函数 `Person(string n, int a)`
   - 虚函数 `virtual void introduce()`：输出姓名和年龄
   - 虚析构函数 `virtual ~Person() = default;`

2. 定义派生类 `Student : public Person`，增加：
   - 私有成员 `int score[3]`
   - 构造函数，初始化基类成员和自己的成绩
   - 重写 `introduce()`，输出 `"姓名: xxx, 年龄: xx, 身份: 学生, 成绩: xx xx xx"`

3. 定义派生类 `Teacher : public Person`，增加：
   - 私有成员 `string subject`
   - 构造函数
   - 重写 `introduce()`，输出 `"姓名: xxx, 年龄: xx, 身份: 教师, 科目: xxx"`

4. 在 `main` 中：
   - 创建 `Person* people[2]` 指针数组
   - 分别 `new` 一个 `Student` 和一个 `Teacher`
   - 用循环调用 `introduce()`，观察多态效果
   - 记得 `delete` 释放内存

---

## 提示
- 派生类构造函数用**初始化列表**调用基类构造：`Student(...) : Person(n, a) { ... }`
- 重写虚函数时加上 `override` 关键字，防止拼写错误
- 基类指针指向派生类对象时，调用虚函数会执行派生类版本（多态）
