/**
 * C++ 水平测试 - 第五阶段：STL 标准库入门
 * 编译命令：g++ test_answer_05.cpp -o test_answer_05 -std=c++17
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
using namespace std;

// ========== 任务 1：vector 动态数组 ==========
// 要求：
// 1. 创建一个 vector<int> 存储学生成绩
// 2. 实现以下功能（在 main 中按顺序调用）：
//    - 添加成绩：85, 92, 78, 95, 88（用 push_back）
//    - 输出所有成绩（用下标遍历）
//    - 计算并输出平均分
//    - 删除最后一个成绩（用 pop_back）
//    - 再次输出所有成绩（用范围 for 循环遍历）
//    - 用 sort 对成绩排序，输出排序后的结果
//    - 用 find 查找成绩 92 是否存在，输出查找结果
// 3. 每个步骤前面加上清晰的提示文字

// 提示：
// - vector 大小用 .size() 获取
// - sort(vec.begin(), vec.end()) 是升序排序
// - find 返回迭代器，如果找不到返回 vec.end()

// 请在这里完成任务 1
void task1() {
    
    //grades.push_back(值);插入值
    //grades.size();求数组的大小
    //grades[];输出值
    //grades.pop_back;删除数组里面的最后一个元素
    //sort(grades.begin(),grades.end());sort数组排序
   
    vector<int>grades;
    grades.push_back(85);
    grades.push_back(92);
    grades.push_back(78);
    grades.push_back(95);
    grades.push_back(88);
 // 2. 输出所有成绩（下标遍历）
    cout << "所有的成绩是：" ;
    for(size_t i=0;i<grades.size();i++)
    {
        cout << grades[i] << "";

    }
    
  
    // 3. 计算平均分
    int sum=0;
    for(size_t i=0;i < grades.size();i++)
    {
        sum += grades[i];
    }
    double avg = static_cast<double>(sum)/grades.size();
    cout << "平均分等于:" << avg << endl;

    
    
    // 4. 删除最后一个成绩
    grades.pop_back();
  
    // 5. 再次输出（范围 for 循环）
  
    for (int score:grades)
    {
        cout << score << " ";

    }
  
    // 6. sort 排序
    sort(grades.begin(),grades.end());
    cout << "排序后的结果是：" << endl;
    for (int score:grades)
    {
        cout << score << " ";

    }
    cout << endl;
    // 7. find 查找 92

    auto it= find(grades.begin(),grades.end(),92);
    if(it != grades.end())
    {
        cout << "找到92位置是:" << (it-grades.begin()) ;
    }
    else{
        cout << "未找到92" ;
    }
}




// ========== 任务 2：map 学生成绩查询系统 ==========
// 要求：
// 1. 创建一个 map<string, int>，存储 3 名学生的姓名和成绩：
//    张三:85, 李四:92, 王五:78
// 2. 实现一个查询函数 searchScore(map<string, int>& scores, string name)：
//    - 如果找到该学生，输出 "xxx 的成绩是: xx"
//    - 如果找不到，输出 "未找到 xxx 的成绩"
// 3. 在 main 中测试以下场景：
//    - 查询 "李四"
//    - 查询 "赵六"（不存在）
//    - 添加新学生 "赵六":88
//    - 再次查询 "赵六"
//    - 遍历输出所有学生信息（用范围 for 循环）
// 4. 修改 "张三" 的成绩为 90，再次查询 "张三"

// 提示：
// - map 查找用 scores.find(name) 或 scores.count(name)
// - 修改直接用 scores[name] = 新值
// - 范围 for 循环格式：for (const auto& pair : scores) { pair.first 是键, pair.second 是值 }

// 请在这里完成任务 2
void searchScore(map<string,int>&scores,string name)
{
    auto it =scores.find(name);
    if(it!=scores.end()){
        cout << name << "的成绩是：" << it->second << endl;

    }
    else{
        cout << "未找到" << name << "的成绩" << endl;

    }
}

void task2() {
    map<string,int>ss;
    ss["张三"]=85;
    ss["李四"]=93;
    ss["王五"]=78;
    
    searchScore(ss,"李四");
    searchScore(ss,"赵六");
    ss["赵六"]=99;
    cout << endl;
    searchScore(ss,"赵六");
    cout << "以下是所有同学的信息" << endl;
    for(const auto &sb : ss)
    {
        cout << sb.first << "=" << sb.second << " ";

    }
    ss["张三"]=90;
    searchScore(ss,"张三");
    ss.erase("李四");

}



// ========== 任务 3：string + algorithm 单词处理 ==========
// 要求：
// 1. 给定字符串 string sentence = "hello world cpp programming is fun"
// 2. 把这个字符串按空格拆分成多个单词，存入 vector<string> 中
//    （提示：用 string 的 find 和 substr，或者 sscanf，自己选择方法）
// 3. 实现以下功能：
//    - 输出单词总数
//    - 找出并输出最长的单词
//    - 用 sort 对所有单词按字典序排序，输出排序后的单词列表
//    - 用 find 查找单词 "cpp" 是否存在
// 4. 再给定一个字符串 string s2 = "HELLO WORLD"，把它全部转成小写输出

// 提示：
// - 字符串转小写可以用 transform(s.begin(), s.end(), s.begin(), ::tolower)
// - 拆分时注意空格的位置，最后一个单词后面没有空格

// 请在这里完成任务 3
// ========== 任务 3：string + algorithm 单词处理 ==========

void task3() {
    // 1. 给定字符串
    string sentence = "hello world cpp programming is fun";
    vector<string> words;
    
    // 2. 按空格拆分成单词
  
    size_t start = 0;
    size_t end = sentence.find(' ');
    
    while (end != string::npos) {          
        words.push_back(sentence.substr(start, end - start));  
        start = end + 1;                     
        end = sentence.find(' ', start);     
    }
    
    words.push_back(sentence.substr(start));
    
    // 3. 输出单词总数
    cout << "\n--- 任务3：string + algorithm ---\n" << endl;
    cout << "单词总数: " << words.size() << endl;
    
    // 4. 找出最长的单词
   
    auto longest = max_element(words.begin(), words.end(),
        [](const string& a, const string& b) {
            return a.length() < b.length();
        });
    cout << "最长的单词: " << *longest << " (长度: " << longest->length() << ")" << endl;
    
    // 5. 用 sort 按字典序排序
    sort(words.begin(), words.end());
    cout << "字典序排序后: ";
    for (const auto& w : words) {
        cout << w << " ";
    }
    cout << endl;
    
    // 6. 用 find 查找 "cpp"
   
    auto it = find(words.begin(), words.end(), "cpp");
    if (it != words.end()) {
        cout << "找到单词 'cpp'，位置: " << (it - words.begin()) << endl;
    } else {
        cout << "未找到单词 'cpp'" << endl;
    }
    
    // 7. 字符串转小写
    string s2 = "HELLO WORLD";
  
    transform(s2.begin(), s2.end(), s2.begin(), ::tolower);
    cout << "转成小写: " << s2 << endl;
}




int main() {
    cout << "===== 第五阶段：STL 标准库入门 =====\n" << endl;
    
    // 任务1的测试代码写在这里
    task1();
    
    
    // 任务2的测试代码写在这里
    task2();
    
    
    
    // 任务3的测试代码写在这里
    
    
    
    return 0;
}
