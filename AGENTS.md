# C++test 项目 - Agent 配置

## 项目概述

这是一个 C++ 测试项目，包含一些简单的 C++ 程序示例。

## 记忆系统

本项目已集成记忆系统，可以跨会话保持重要信息。

### 使用方法

1. **记录记忆**：
   ```python
   # 在 Python 脚本中
   import sys
   sys.path.insert(0, ".kimi/skills/memory")
   from memory_tool import remember, recall
   
   remember("用户喜欢使用 Modern C++", "preference")
   ```

2. **检索记忆**：
   ```python
   result = recall("用户喜欢什么编程风格？")
   print(result)
   ```

3. **查看统计**：
   ```python
   from memory_tool import memory_stats
   print(memory_stats())
   ```

### 自动记忆

系统会自动记录：
- 工作目录信息
- 项目类型检测（C++/Python/Node.js）
- 会话开始时间

### 记忆位置

记忆文件存储在：`.kimi/memory/memories.jsonl`

## 编码偏好

- 语言：C++
- 标准：C++17/C++20
- 编辑器：VS Code

## 构建工具

- 编译器：MSVC/GCC/Clang
- 构建：手动编译或使用 VS Code 任务
