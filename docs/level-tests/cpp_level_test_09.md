# C++ 水平测试题 - 第九阶段：Modern C++ 核心特性

> 目标：掌握 C++11/14/17 带来的现代化语法，写出更简洁、更安全的代码

---

## 一、auto 与 decltype（15 分）

### 任务 1：auto 类型推导

1. 定义以下变量，全部使用 `auto`：
   - 整数 `a = 10`
   - 浮点数 `b = 3.14`
   - 字符串 `c = "hello"`
   - vector `vec = {1, 2, 3, 4, 5}`

2. 用 `typeid(x).name()` 输出它们的类型名

3. 用 `auto&` 遍历上述 vector，将每个元素乘以 2

**要求**：体会 `auto` 如何让代码更简洁

---

## 二、范围 for 循环（15 分）

### 任务 2：三种遍历方式对比

给定 `vector<int> nums = {10, 20, 30, 40, 50}`，分别用三种方式遍历：

1. **普通 for 循环**（下标遍历）
2. **迭代器遍历**（`vector<int>::iterator`）
3. **范围 for 循环**（`for (auto& n : nums)`）

每种方式输出：`元素: xx`

**思考题**：哪种方式需要修改时应该用 `auto&`，哪种只读用 `const auto&`？

---

## 三、nullptr（10 分）

### 任务 3：nullptr vs NULL vs 0

1. 编写函数重载：
   ```cpp
   void foo(int x) { cout << "int: " << x << endl; }
   void foo(int* p) { cout << "pointer: " << p << endl; }
   ```

2. 分别调用 `foo(0)`、`foo(NULL)`、`foo(nullptr)`，观察输出差异

3. 总结：`nullptr` 相比 `NULL` 和 `0` 的优势

---

## 四、Lambda 表达式（25 分）

### 任务 4：Lambda 基础

1. 编写一个 Lambda，实现两个整数相加，调用并输出结果
2. 编写一个 Lambda，捕获外部变量 `int factor = 10`，实现 `x * factor`
3. 编写一个 Lambda，用 `[=]` 捕获所有变量，用 `[&]` 捕获所有引用

### 任务 5：Lambda + STL

给定 `vector<int> nums = {5, 2, 8, 1, 9, 3, 7}`：

1. 用 `sort` + Lambda 按**降序**排序
2. 用 `find_if` + Lambda 找到第一个大于 6 的元素
3. 用 `count_if` + Lambda 统计偶数的个数
4. 用 `for_each` + Lambda 将每个元素打印为 `值: xx`

---

## 五、enum class（10 分）

### 任务 6：强类型枚举

1. 定义 `enum class Color { Red, Green, Blue }`
2. 定义 `enum class Status { OK = 200, NotFound = 404, Error = 500 }`
3. 创建变量 `Color c = Color::Red`，`Status s = Status::OK`
4. 用 `static_cast<int>(s)` 输出状态码

**体会**：`enum class` 相比传统 `enum` 的优势（类型安全、不隐式转换）

---

## 六、默认/删除函数（10 分）

### 任务 7：= default 与 = delete

1. 定义类 `SafeString`，显式写出 `SafeString() = default;`
2. 将拷贝构造函数标记为 `= delete`，禁止复制
3. 将移动构造函数标记为 `= default`
4. 尝试复制对象，观察编译错误

---

## 七、结构化绑定（C++17）（15 分）

### 任务 8：结构化绑定

1. 定义 `pair<string, int> student = {"张三", 85};`
   - 用结构化绑定解包：`auto [name, score] = student;`
   - 输出 `姓名: xx, 成绩: xx`

2. 定义 `map<string, int> scores = {{"张三", 85}, {"李四", 92}, {"王五", 78}};`
   - 用范围 for + 结构化绑定遍历：`for (const auto& [name, score] : scores)`
   - 输出每个学生信息

3. 定义数组 `int arr[3] = {10, 20, 30};`
   - 用结构化绑定：`auto [a, b, c] = arr;`

---

## 答题要求

1. **文件命名**：`test_answer_09.cpp`
2. **编译命令**：`g++ test_answer_09.cpp -o test_answer_09 -std=c++17`
3. **每道题用注释分隔**

---

## 评分标准

| 得分 | 水平评估 | 后续建议 |
|------|----------|----------|
| 0-40 | Modern C++ 薄弱 | 重点学习 Lambda 和 auto |
| 41-70 | 初级 | 加强练习 STL + Lambda 组合 |
| 71-90 | 良好 | 学习移动语义、完美转发 |
| 91-100 | 优秀 | 学习并发编程、设计模式 |

---

**Modern C++，写更优雅的代码！** 💪
