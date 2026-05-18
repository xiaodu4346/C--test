import sys
sys.path.insert(0, '.kimi/skills/memory')
from memory_tool import remember

memories = [
    ('C++ 测试 7 已完成，包含文件操作、异常处理、模板基础三大模块', 'session', 'cpp,test07,completed'),
    ('文件操作：ofstream 默认 trunc 模式会清空旧内容，追加必须用 ios::app；getline 逐行读取不包含换行符', 'fact', 'cpp,file_io,fstream'),
    ('异常处理：throw 抛出后当前函数立即中断，catch 在调用方接收；不要自己 throw 自己 catch', 'fact', 'cpp,exception,throw,catch'),
    ('模板基础：template<typename T> 中 T 是类型占位符，编译器根据实参自动推导并实例化具体函数', 'fact', 'cpp,template,typename'),
    ('用户常见错误：static_cast<double>(a/b) 会先整数除法再转换，正确写法是 static_cast<double>(a)/b', 'fact', 'cpp,static_cast,common_mistake'),
    ('用户常见错误：T arr[] 在函数参数中会退化为指针，范围 for 无法使用，需额外传 size', 'fact', 'cpp,array,decay,common_mistake'),
    ("用户常见错误：字符串字面量类型是 const char*，maxValue 模板中 > 比较的是地址而非字典序；需显式转 string", 'fact', 'cpp,string_literal,template,common_mistake'),
    ('用户理解难点：try-catch 的执行流程、异常对象的 what() 方法、catch 小括号内的类型匹配机制', 'preference', 'cpp,exception,learning_difficulty'),
    ('用户理解难点：ios::app 是位标志（值为1），底层通过 openmode 位掩码控制文件打开模式', 'preference', 'cpp,file_io,learning_difficulty'),
    ('用户理解难点：模板参数可以是任意名字、多个参数、非类型参数（如 int N）、有默认值', 'preference', 'cpp,template,learning_difficulty'),
    ('三目运算符格式：条件 ? 表达式A : 表达式B，注意 A 和 B 类型要兼容', 'fact', 'cpp,ternary_operator'),
    ('双指针反转数组：for 写法适合下标版（初始化短），while 写法适合指针版（初始化长更清晰）', 'fact', 'cpp,two_pointers,array_reverse'),
    ('用户当前 C++ 学习阶段：已掌握基础语法，正在学习文件操作、异常处理、模板，对底层机制和类型系统理解较薄弱', 'project', 'cpp,learning_progress'),
]

for content, category, tags in memories:
    remember(content, category, tags)
    print(f'已记录: [{category}] {content[:40]}...')

print('\n全部记忆保存完成！')
