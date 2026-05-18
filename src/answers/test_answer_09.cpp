/**
 * C++ 水平测试 - 第九阶段：Modern C++ 核心特性
 * 编译命令：g++ test_answer_09.cpp -o test_answer_09 -std=c++17
 *
 * 本阶段目标：掌握 C++11/14/17 带来的现代化语法
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <typeinfo>

using namespace std;

// ========== 任务 1：auto 类型推导 ==========
void task1_auto() {
    cout << "===== 任务 1：auto 类型推导 =====" << endl;

    auto a = 12;
    auto b = 12.5;
    auto c = "sdada";
    auto vec = vector<int>{1,2,3,4};
    cout << "a的类型推导之后是" << typeid(a).name() << endl;
    cout << "b的类型推导之后是" << typeid(b).name() << endl;
    cout << "c的类型推导之后是" << typeid(c).name() << endl;
    
    // 用 auto& 遍历 vector，每个元素乘以 2
    cout << "遍历并将每个元素乘以 2：";
    for (auto& n : vec) {
        n *= 2;
        cout << n << " ";
    }
    cout << endl;

    cout << endl;
}

// ========== 任务 2：三种遍历方式对比 ==========
void task2_range_for() {
    cout << "===== 任务 2：三种遍历方式对比 =====" << endl;

    vector<int> nums = {10, 20, 30, 40, 50};

    // 方式 1：普通 for 循环（下标遍历）
    cout << "--- 下标遍历 ---" << endl;
    for(size_t i =0;i < nums.size();i++)
    {
        cout << "元素: " << nums[i] << endl;
    }

    // 方式 2：迭代器遍历
    cout << "--- 迭代器遍历 ---" << endl;
    for(auto it = nums.begin();it != nums.end();it++)  // 注意：迭代器推荐用 != 而不是 <
    {
        cout << "元素: " << *it << endl;
    }
    

    // 方式 3：范围 for 循环
    cout << "--- 范围 for ---" << endl;
    for (const auto& n : nums) 
    { 
        cout << "元素: " << n << endl;
    }

    cout << endl;
}

// ========== 任务 3：nullptr vs NULL vs 0 ==========
void foo(int x) {
    cout << "调用 int 版本: " << x << endl;
}

void foo(int* p) {
    cout << "调用指针版本: " << p << endl;
}

void task3_nullptr() {
    cout << "===== 任务 3：nullptr =====" << endl;
    
    foo(0);         // 调用 int 版本！因为 0 是整数
    // foo(NULL);   // 可能调用 int 版本（NULL 本质是 0）
    foo(nullptr);   // 调用指针版本！nullptr 是真正的空指针
   
    cout << "【知识点】nullptr 是 C++11 引入的关键字，专门表示空指针，" << endl;
    cout << "         不会像 NULL 或 0 那样被当成整数。现代 C++ 请用 nullptr！" << endl;

    cout << endl;
}

// ========== 任务 4：Lambda 基础 ==========
void task4_lambda_basic() {
    cout << "===== 任务 4：Lambda 基础 =====" << endl;

    // 1. 两个整数相加的 Lambda
    // 语法：[捕获列表](参数) -> 返回类型 { 函数体 }
    auto add = [](int a, int b) -> int {
        return a + b;
    };
    cout << "3 + 5 = " << add(3, 5) << endl;

    // 2. 捕获外部变量 factor
    int factor = 10;
    // [factor] 表示：把外面的 factor "拷贝" 一份进来用
    auto multiply = [factor](int x) {
        return x * factor;
    };
    cout << "5 * 10 = " << multiply(5) << endl;
    // 验证：Lambda 里改不了外面的 factor（因为 [factor] 是按值捕获的副本）

    // 3. [=] 按值捕获所有变量，[&] 按引用捕获所有变量
    int x = 1, y = 2;
    
    // [=]：把 x、y 都拷贝一份进来，安全，但改不了外面的
    auto capture_all_by_value = [=]() {
        return x + y;  // 用的是拷贝，返回 3
    };
    cout << "[=] 捕获求和: " << capture_all_by_value() << endl;

    // [&]：x、y 都按引用捕获，用的是"原件"
    auto capture_all_by_ref = [&]() {
        x++;  // 这里真的把外面的 x 加了 1！
        y++;  // 这里真的把外面的 y 加了 1！
        cout << "[&] 内部: x=" << x << ", y=" << y << endl;
    };
    capture_all_by_ref();
    cout << "[&] 执行后，外面的 x=" << x << ", y=" << y << endl;

    cout << endl;
}

// ========== 任务 5：Lambda + STL ==========
void task5_lambda_stl() {
    cout << "===== 任务 5：Lambda + STL =====" << endl;

    vector<int> nums = {5, 2, 8, 1, 9, 3, 7};
    cout << "原始数组: ";
    for (int n : nums) cout << n << " ";
    cout << endl;

    // 1. sort + Lambda 降序排序
    // sort 默认是升序（从小到大），我们传一个 Lambda 告诉它：按"大于"来排
    sort(nums.begin(), nums.end(), [](int a, int b) {
        return a > b;  // a 大于 b 时，a 排在前面 → 降序！
    });
    cout << "降序排序后: ";
    for (int n : nums) cout << n << " ";
    cout << endl;

    // 2. find_if + Lambda 找第一个大于 6 的元素
    // find_if：找到第一个满足条件的元素
    auto it = find_if(nums.begin(), nums.end(), [](int x) {
        return x > 6;  // 条件：大于 6
    });
    if (it != nums.end()) {
        cout << "第一个大于 6 的元素是: " << *it << endl;
    } else {
        cout << "没有找到大于 6 的元素" << endl;
    }

    // 3. count_if + Lambda 统计偶数个数
    // count_if：统计满足条件的元素个数
    int even_count = count_if(nums.begin(), nums.end(), [](int x) {
        return x % 2 == 0;  // 条件：能被 2 整除（偶数）
    });
    cout << "偶数个数: " << even_count << endl;

    // 4. for_each + Lambda 打印每个元素
    // for_each：对每个元素执行操作
    cout << "for_each 打印: " << endl;
    for_each(nums.begin(), nums.end(), [](int x) {
        cout << "值: " << x << endl;
    });

    cout << endl;
}

// ========== 任务 6：enum class 强类型枚举 ==========
void task6_enum_class() {
    cout << "===== 任务 6：enum class =====" << endl;

    // 传统 enum 的问题：
    // 1. 会隐式转换成 int，容易出错
    // 2. 枚举值会"泄露"到外部命名空间，可能重名
    
    // enum class（强类型枚举）：
    // 1. 不会隐式转换，必须用 static_cast<int>() 才能转
    // 2. 枚举值必须用 Color::Red 这样访问，不会污染外部

    // 1. 定义 enum class Color
    enum class Color { Red, Green, Blue };

    // 2. 定义 enum class Status
    enum class Status { OK = 200, NotFound = 404, Error = 500 };

    // 3. 创建变量
    Color c = Color::Red;       // 必须用 Color:: 前缀
    Status s = Status::OK;      // 必须用 Status:: 前缀

    // 输出状态码：enum class 不能隐式转 int，必须显式转换
    cout << "Status OK = " << static_cast<int>(s) << endl;
    cout << "Status NotFound = " << static_cast<int>(Status::NotFound) << endl;
    cout << "Status Error = " << static_cast<int>(Status::Error) << endl;

    cout << endl;
}

// ========== 任务 7：= default 与 = delete ==========

// 类定义放在函数外面
class SafeString {
public:
    // = default：告诉编译器"你帮我生成默认版本"
    SafeString() = default;
    
    // = delete：告诉编译器"禁止生成这个函数"
    SafeString(const SafeString&) = delete;  // 禁止拷贝构造
    SafeString& operator=(const SafeString&) = delete;  // 禁止拷贝赋值
    
    // = default：允许移动构造（C++11 新特性，转移资源而不是复制）
    SafeString(SafeString&&) = default;
    SafeString& operator=(SafeString&&) = default;
    
    string data;
};

void task7_default_delete() {
    cout << "===== 任务 7：default / delete =====" << endl;

    SafeString s1;
    s1.data = "hello";
    cout << "s1.data = " << s1.data << endl;

    // 移动构造：把 s1 的资源"转移"给 s2，s1 变空
    SafeString s2 = std::move(s1);
    cout << "移动后 s2.data = " << s2.data << endl;
    cout << "移动后 s1.data = " << s1.data << " (已转移)" << endl;

    // SafeString s3 = s2;  // 错误！拷贝构造被 = delete 禁止了
    cout << "【知识点】= delete 禁止拷贝，= default 让编译器自动生成。" << endl;
    cout << "         常用于管理唯一资源（如文件句柄、网络连接）。" << endl;

    cout << endl;
}

// ========== 任务 8：结构化绑定（C++17） ==========
void task8_structured_binding() {
    cout << "===== 任务 8：结构化绑定 =====" << endl;

    // 1. pair 解包
    // pair：一对值，first 是第一个，second 是第二个
    pair<string, int> student = {"张三", 85};
    
    // 以前要这样写：
    // string name = student.first;
    // int score = student.second;
    
    // C++17 结构化绑定：一行解包！
    auto [name, score] = student;
    cout << "姓名: " << name << ", 成绩: " << score << endl;

    // 2. map 遍历 + 结构化绑定
    map<string, int> scores = {{"张三", 85}, {"李四", 92}, {"王五", 78}};
    cout << "--- map 遍历 ---" << endl;
    for (const auto& [n, s] : scores) {  // n 是名字，s 是成绩
        cout << n << ": " << s << endl;
    }

    // 3. 数组解包
    int arr[3] = {10, 20, 30};
    auto [a, b, c] = arr;  // 把数组的三个元素分别赋给 a、b、c
    cout << "数组解包: a=" << a << ", b=" << b << ", c=" << c << endl;

    cout << endl;
}

// ========== 主函数 ==========
int main() {
    cout << "===== 第九阶段：Modern C++ 核心特性 =====\n" << endl;

    task1_auto();
    task2_range_for();
    task3_nullptr();
    task4_lambda_basic();
    task5_lambda_stl();
    task6_enum_class();
    task7_default_delete();
    task8_structured_binding();

    cout << "===== 答题完成！=====\n" << endl;
    return 0;
}
