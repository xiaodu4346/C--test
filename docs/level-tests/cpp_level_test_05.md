# C++ 水平测试 - 第五阶段：STL 标准库入门

> 说明：本阶段测试你对 vector、map、string 和 algorithm 的掌握。
>
> **完成方式**：在当前目录创建 `test_answer_05.cpp` 文件，使用 `-std=c++17` 编译。

**编译命令**：
```powershell
g++ -std=c++17 test_answer_05.cpp -o test_answer_05
```

**模板代码**：
```cpp
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    // 你的代码
    return 0;
}
```

---

## 一、任务题

### 任务 1：vector 动态数组
创建一个 `vector<int>` 存储学生成绩，按顺序完成以下操作：

1. 添加成绩：85, 92, 78, 95, 88（用 `push_back`）
2. 输出所有成绩（用**下标遍历**）
3. 计算并输出平均分（注意避免整数除法陷阱，用 `static_cast<double>`）
4. 删除最后一个成绩（用 `pop_back`）
5. 再次输出所有成绩（用**范围 for 循环**）
6. 用 `sort` 对成绩排序，输出排序后的结果
7. 用 `find` 查找成绩 92 是否存在，输出查找结果和位置

**提示**：
- `sort(vec.begin(), vec.end())` 默认升序
- `find` 返回迭代器，找不到返回 `vec.end()`
- 迭代器减 `begin()` 可得到下标：`it - vec.begin()`

---

### 任务 2：map 学生成绩查询系统
1. 创建 `map<string, int>`，存储 3 名学生：
   - 张三:85, 李四:92, 王五:78
2. 实现查询函数 `searchScore(map<string, int>& scores, string name)`：
   - 找到则输出 `"xxx 的成绩是: xx"`
   - 找不到则输出 `"未找到 xxx 的成绩"`
3. 在 `main` 中测试：
   - 查询 "李四"
   - 查询 "赵六"（不存在）
   - 添加新学生 "赵六":88
   - 再次查询 "赵六"
   - 修改 "张三" 的成绩为 90
   - 遍历输出所有学生信息（用范围 for 循环）

**提示**：
- map 查找用 `scores.find(name)` 或 `scores.count(name)`
- 修改直接用 `scores[name] = 新值`
- 范围 for 中 `pair.first` 是键，`pair.second` 是值

---

### 任务 3：string + algorithm 单词处理
给定字符串 `string sentence = "hello world cpp programming is fun";`

1. 按**空格**拆分成多个单词，存入 `vector<string>`
   - 提示：用 `find` 和 `substr` 实现
2. 输出单词总数
3. 找出并输出**最长的单词**（用 `max_element` + Lambda）
4. 用 `sort` 对所有单词按字典序排序，输出结果
5. 用 `find` 查找单词 `"cpp"` 是否存在
6. 给定 `string s2 = "HELLO WORLD"`，把它全部转成小写输出
   - 提示：`transform(s2.begin(), s2.end(), s2.begin(), ::tolower)`

---

## 提示
- `max_element` 和 `find` 都在 `<algorithm>` 中
- Lambda 语法：`[](const string& a, const string& b) { return a.length() < b.length(); }`
- `string::npos` 表示找不到
