import sys
sys.path.insert(0, '.kimi/skills/memory')
from memory_tool import remember

remember('【会话总结 2026-04-24】用户深入学习了文件持久化实现（saveData/loadData），掌握了map数据写入/读取文件的完整流程。理解了ios::trunc截断模式避免重复追加。', 'session')
remember('【新知识点】VS Code全局查找替换：当前文件Ctrl+H，整个项目Ctrl+Shift+H。', 'fact')
remember('【新知识点】continue vs return vs break：continue跳过本次循环进入下一次，return结束整个函数，break跳出循环。', 'fact')
remember('【新知识点】string.empty()判断空字符串，等价于name==空串或name.size()==0。', 'fact')
remember('【新知识点】vector没有.find()成员函数，必须用std::find；map和set自带.find()。', 'fact')
remember('【新知识点】map.erase(it)直接删迭代器O(1)，map.erase(name)按key删会再查找一次O(log n)。既然已经find了就用erase(it)。', 'fact')
remember('【OOP理解突破】用户理解了构造函数的本质：解决出生时就必须知道什么，addPerson解决出生后补充什么。编译器会自动生成默认构造，但自定义构造后不再自动生成。', 'fact')
remember('【OOP设计探索】用户思考了引入Student类后Manager的改动方向：从map<string,double>升级为管理Student对象，涉及构造函数、Setter、继承多态、智能指针。', 'decision')
remember('【测试8扩展计划】在test_answer_08.cpp中标注了20个知识点扩展注释，覆盖函数重载、const引用、异常处理、继承多态、智能指针、Lambda排序、模板函数、CSV格式、类模板等。', 'project')
remember('【用户学习风格】用户喜欢先理解原理，再拿到完整代码学习，最后独立手写。对底层细节需要明确解释。', 'preference')
remember('【当前项目状态】test_answer_08.cpp已实现增删改查、文件持久化、菜单循环。待修复：modifyStudent的int score应为double。', 'project')

print('记忆已保存')
