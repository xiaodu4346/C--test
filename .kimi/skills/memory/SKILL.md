# Memory System Skill

一个为 Kimi CLI 设计的轻量级持久化记忆系统，让你在不同对话间保持连续性。

## 功能特性

- **跨会话记忆**: 自动保存和恢复重要的上下文信息
- **分层架构**: 工作记忆(当前会话) + 长期记忆(持久化存储)
- **实体追踪**: 识别和维护重要实体(人物、项目、偏好)
- **时间感知**: 记录信息的创建和更新时间
- **智能检索**: 支持关键词搜索和语义匹配
- **隐私优先**: 本地文件存储，数据完全由你控制

## 快速开始

### 1. 添加记忆

```python
# 保存用户偏好
memory.remember("用户喜欢使用 C++ 编程，偏好 Modern C++ 风格", category="preference")

# 保存项目信息
memory.remember("项目名称: C++test，使用 VS Code 作为编辑器", category="project")

# 保存重要决策
memory.remember("决定使用 CMake 构建系统而不是 Makefile", category="decision")
```

### 2. 检索记忆

```python
# 搜索相关记忆
results = memory.recall("用户喜欢什么编程语言？")

# 获取特定类别
preferences = memory.recall_by_category("preference")

# 获取最近的记忆
recent = memory.recall_recent(n=5)
```

### 3. 管理记忆

```python
# 更新记忆
memory.update(memory_id="xxx", new_content="更新后的内容")

# 删除记忆
memory.forget(memory_id="xxx")

# 清空所有记忆
memory.clear_all()
```

## 文件结构

```
.kimi/
└── memory/
    ├── memories.jsonl     # 主记忆存储 (JSON Lines 格式)
    ├── index.json         # 索引和元数据
    └── backup/            # 自动备份
```

## 记忆类别

| 类别 | 用途 | 示例 |
|------|------|------|
| `preference` | 用户偏好设置 | 喜欢的主题、编程风格 |
| `project` | 项目相关信息 | 技术栈、架构决策 |
| `decision` | 重要决策记录 | 技术选型、设计方案 |
| `entity` | 重要实体 | 人名、项目名、工具名 |
| `fact` | 事实性知识 | 代码片段、配置参数 |
| `session` | 会话摘要 | 上次讨论的内容 |

## 自动记忆

系统会自动记录以下内容：

1. **会话开始**: 记录工作目录和项目类型
2. **文件操作**: 记录创建/修改的重要文件
3. **用户确认**: 记录用户的明确偏好和选择
4. **错误修复**: 记录解决问题的方案

## 使用建议

### 何时使用记忆

✅ **推荐记录**:
- 用户明确表达的偏好
- 项目的关键配置信息
- 重要的技术决策及原因
- 频繁使用的代码片段
- 反复出现的错误及解决方案

❌ **无需记录**:
- 临时的调试信息
- 一次性的文件内容
- 随时可以推导的信息
- 敏感信息(密码、密钥等)

### 记忆最佳实践

1. **简洁明了**: 记忆内容应简短且信息密度高
2. **分类清晰**: 使用合适的类别便于后续检索
3. **及时更新**: 偏好变化时更新旧记忆
4. **定期整理**: 删除过时或不再相关的记忆

## 示例场景

### 场景 1: 记录用户偏好

```
用户: 我喜欢使用 2 空格缩进

→ 自动记录: preference "用户使用 2 空格缩进而不是 4 空格"
```

### 场景 2: 项目上下文

```
用户: 这是 C++test 项目，使用 CMake 构建

→ 自动记录: project "C++test 项目，构建工具: CMake"
→ 自动记录: entity "C++test" 类型: 项目名称
```

### 场景 3: 错误解决

```
用户: 上次那个链接错误怎么解决的？
→ recall: 找到之前的解决方案

→ 显示: "之前遇到链接错误，解决方法是添加 -lws2_32 库"
```

## 配置选项

在 `.kimi/memory/config.json` 中可配置：

```json
{
  "auto_remember": true,        // 是否启用自动记忆
  "max_memories": 1000,         // 最大记忆数量
  "backup_count": 5,            // 保留的备份数量
  "compression": false,         // 是否压缩旧记忆
  "categories": ["preference", "project", "decision", "entity", "fact", "session"]
}
```

## 故障排除

### 记忆未保存

检查 `.kimi/memory/memories.jsonl` 文件是否存在且有写入权限。

### 检索不准确

- 使用更具体的关键词
- 检查记忆的类别是否正确
- 考虑更新相关记忆的内容

### 文件过大

- 运行记忆整理删除旧记忆
- 启用压缩选项
- 增加 `max_memories` 限制

## 与其他 Skill 的关系

- **context-fundamentals**: 记忆系统为上下文管理提供持久化层
- **multi-agent-patterns**: 多 agent 可共享记忆存储
- **evaluation**: 用于评估记忆质量和检索效果

---

**版本**: 1.0.0  
**更新日期**: 2026-04-12  
**作者**: Kimi CLI Memory System
