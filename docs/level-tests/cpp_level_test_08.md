# C++ 水平测试 - 第八阶段：综合项目实战

> 🎯 目标：把前7个阶段学的知识全部串起来，写一个能跑、能存盘、有菜单的完整程序

---

## 📁 项目：学生成绩管理系统 V2.0

### 功能需求

实现一个带命令行菜单的学生成绩管理系统，支持以下操作：

```
===== 学生成绩管理系统 =====
1. 添加学生
2. 删除学生
3. 查找学生
4. 显示所有学生
5. 按平均分排序
6. 保存到文件
7. 从文件读取
0. 退出
请选择: 
```

---

### 任务分解

#### 任务 1：设计 `Student` 类（20 分）

```cpp
class Student {
private:
    string m_id;        // 学号，唯一标识
    string m_name;      // 姓名
    vector<int> m_scores;  // 三门成绩
    
public:
    // 构造函数（带学号、姓名、三门成绩）
    Student(string id, string name, int s1, int s2, int s3);
    
    // 计算平均分
    double getAverage() const;
    
    // 格式化输出：学号 姓名 成绩1 成绩2 成绩3 平均分
    void print() const;
    
    // Getter
    string getId() const;
    string getName() const;
};
```

**要求**：
- 平均分保留 1 位小数
- `print()` 输出对齐，例如：`2021001  张三   85  92  78  85.0`

---

#### 任务 2：设计 `ScoreManager` 类（30 分）

```cpp
class ScoreManager {
private:
    vector<shared_ptr<Student>> m_students;  // 智能指针管理
    
public:
    // 添加学生（学号不能重复，重复抛异常）
    void addStudent(string id, string name, int s1, int s2, int s3);
    
    // 删除学生（学号不存在抛异常）
    void removeStudent(const string& id);
    
    // 查找学生（返回指针，找不到抛异常）
    shared_ptr<Student> findStudent(const string& id) const;
    
    // 显示所有学生
    void displayAll() const;
    
    // 按平均分降序排序
    void sortByAverage();
    
    // 获取学生数量
    size_t size() const;
    
    // 清空
    void clear();
};
```

**异常要求**：
- 学号重复 → `throw runtime_error("错误：学号已存在")`
- 学号不存在 → `throw runtime_error("错误：学号不存在")`
- 成绩不在 0~100 范围 → `throw invalid_argument("错误：成绩必须在0~100之间")`

---

#### 任务 3：文件持久化（20 分）

- **保存格式**（每行一个学生）：
  ```
  2021001 张三 85 92 78
  2021002 李四 90 88 95
  ```
- **保存到 `students.txt`**
- **从 `students.txt` 读取**，自动恢复所有学生数据
- 文件打开失败抛异常

---

#### 任务 4：模板工具函数（10 分）

```cpp
// 通用最大值函数模板
// 支持 int、double、string 等多种类型
template<typename T>
T maxValue(T a, T b) { ... }

// 在 addStudent 中用于：三门成绩中的最高分（可选展示）
```

---

#### 任务 5：`main` 函数与菜单（20 分）

- 循环显示菜单，接收用户输入
- 用 `try-catch` 包裹所有可能抛异常的操作
- 退出时询问是否保存
- **防御性编程**：输入非数字、越界等都要处理

**测试数据**（方便你测试）：
```
2021001 张三 85 92 78
2021002 李四 90 88 95
2021003 王五 76 82 80
```

---

## 📂 文件命名

- 源码：`test_answer_08.cpp`
- 数据文件：`students.txt`（程序自动生成）

## 🔧 编译命令

```bash
g++ test_answer_08.cpp -o test_answer_08 -std=c++17
```

---

## 📊 评分标准

| 得分 | 评价 |
|------|------|
| 0-40 | 基础功能未完成，重点回顾前7个阶段 |
| 41-70 | 核心功能完成，但异常处理或文件操作有瑕疵 |
| 71-90 | 功能完整，代码结构清晰，能正确处理异常 |
| 91-100 | 全部完成 + 有额外亮点（如输入验证、格式化输出、注释清晰） |

---

## 💡 提示

1. **学号查重**：遍历 `m_students`，对比 `getId()`
2. **删除学生**：用 `erase-remove_if` 惯用法，或者找到位置后 `erase`
3. **排序**：`sort(vec.begin(), vec.end(), 比较lambda)`
4. **文件读写**：打开前检查 `is_open()`，用完 `close()`
5. **输入数字后接 `getline`**：中间要 `cin.ignore()` 吃掉换行符

---

**Ready？开始实战！** 💪
