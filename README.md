# C++test

这是一个个人 C++ 学习与练习仓库，内容围绕基础语法、面向对象、STL、Modern C++ 和实习准备展开。

## 目录结构

```text
.
├── docs/
│   ├── cpp_internship_roadmap.md   # C++ 实习准备路线图
│   ├── cpp_learning_notes.md       # 阶段学习笔记
│   ├── Interview-question.txt      # 面试题汇总
│   └── level-tests/                # 分阶段测试题（01~09）
├── src/
│   ├── answers/                    # 分阶段测试答案（test_answer_01~09）
│   └── examples/                   # 语法实验与练习小程序（按内容命名）
├── scripts/                        # 会话/记忆相关辅助脚本
├── data/                           # 程序运行用的数据文件
├── bin/                            # 本地编译产物（VS Code 默认输出，不纳入 Git）
├── .kimi/                          # 记忆系统代码与本地记忆数据
└── .vscode/                        # VS Code 编译和调试配置
```

## 编译运行

推荐使用 C++17：

```powershell
g++ -std=c++17 src\answers\test_answer_09.cpp -o bin\test_answer_09.exe
bin\test_answer_09.exe
```

在 VS Code 中也可以直接运行默认构建任务：`Terminal -> Run Build Task`。构建产物会输出到 `bin/`。

## 学习进度

目前练习已经推进到第 9 阶段，主题是 Modern C++ 核心特性，例如：

- `auto` 类型推导
- 范围 `for`
- `nullptr`
- Lambda
- STL 容器与算法的现代写法

## Git 约定

- 源码、笔记、测试题和脚本纳入版本管理。
- `.exe`、`bin/`、`output/`、`.vs/`、Python 缓存和本地记忆数据不纳入版本管理。
- 新增练习建议放到 `src/answers/` 或 `src/examples/`，对应题目放到 `docs/level-tests/`。
