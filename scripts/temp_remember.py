import sys
sys.path.insert(0, '.kimi/skills/memory')
from memory_tool import remember, memory_stats

# 会话总结
remember('【会话总结 2026-04-17】详细讲解了 test_answer_05.cpp 任务3（string + algorithm 单词处理）。涵盖：字符串按空格拆分(find+substr)、string::npos、max_element + lambda自定义比较规则、->运算符含义、transform原地修改字符串。用户基本理解任务3，准备独立手写。', category='session')

# 新掌握知识点
remember('【新知识点-阶段5任务3】字符串拆分：用 find(空格, start) 找空格位置 + substr(start, len) 截取，循环处理最后一个单词单独push_back。string::npos 表示找不到。', category='fact')
remember('【新知识点-lambda】lambda = 匿名函数，语法 [](参数){函数体}，常用于 algorithm 函数自定义规则（如 max_element/compare、sort）。捕获列表[]表示不使用外部变量。', category='fact')
remember('【新知识点-transform】transform(begin, end, dst_begin, func) 对区间内每个元素执行func，结果写入dst_begin。原地修改时 dst_begin = begin。::tolower 是全局命名空间的字符转小写函数。', category='fact')
remember('【新知识点-运算符】-> 是 (*指针).成员 的简写，用于迭代器/指针调用成员函数。如 it->second 等价于 (*it).second。', category='fact')

# 待办
remember('【待办】用户需要独立手写 test_answer_05.cpp 任务3（string + algorithm），不参考代码凭记忆实现：字符串拆分、最长单词(max_element+lambda)、sort字典序、find查找、transform转小写。', category='decision')

# 进度更新
remember('【学习进度-阶段5】任务1 vector动态数组完成、任务2 map学生成绩查询完成、任务3 string+algorithm（已学完原理，待独立手写实现）。', category='project')

# 用户特点（加深）
remember('【学习者特点-加深】用户对运算符优先级、语法细节（如 *ptr.member vs ptr->member）需要明确拆解。理解后掌握牢固。', category='preference')

print('记忆记录完成！')
print(memory_stats())
