# 🧠 Kimi CLI 记忆系统

为 Kimi Code CLI 设计的轻量级持久化记忆系统。

## ✨ 特性

- 📦 **开箱即用** - 无需额外依赖，纯 Python 实现
- 💾 **本地存储** - 数据保存在本地 JSON 文件，隐私安全
- 🔍 **智能检索** - 支持中英文关键词搜索
- 📂 **分层架构** - 工作记忆 + 长期记忆
- 🏷️ **分类管理** - 6 种预定义类别
- ⏰ **时间感知** - 自动记录时间戳和访问频率
- 🔄 **自动整理** - 定期清理过期记忆

## 🚀 快速开始

### 在 Kimi CLI 中使用

```python
# 方法 1: 直接导入使用
import sys
sys.path.insert(0, '.kimi/skills/memory')
from memory_tool import remember, recall, memory_stats

# 记录记忆
remember("用户喜欢使用 C++17 编程", "preference", "cpp,coding")

# 检索记忆
result = recall("用户喜欢什么编程语言")
print(result)

# 查看统计
print(memory_stats())
```

```python
# 方法 2: 使用工具类
from memory_tool import get_memory_tool

memory = get_memory_tool()

# 记录
memory.remember("项目名称: MyApp", "project")

# 检索
print(memory.recall("项目名称"))

# 按类别
print(memory.recall_by_category("preference"))

# 最近记忆
print(memory.recall_recent(3))
```

### 记忆类别

| 类别 | 用途 | 示例 |
|------|------|------|
| `preference` | 用户偏好 | 喜欢的编程风格、主题 |
| `project` | 项目信息 | 技术栈、架构 |
| `decision` | 重要决策 | 技术选型原因 |
| `entity` | 重要实体 | 人名、项目名 |
| `fact` | 事实知识 | 代码片段、配置 |
| `session` | 会话摘要 | 讨论内容 |

## 📁 文件结构

```
.kimi/skills/memory/
├── SKILL.md           # 详细使用文档
├── README.md          # 本文件
├── __init__.py        # 包初始化
├── memory_store.py    # 核心存储实现
├── memory_tool.py     # 工具接口
└── config.json        # 配置文件
```

存储位置：
```
.kimi/memory/
├── memories.jsonl     # 主记忆存储
├── index.json         # 索引文件
└── backup/            # 自动备份
```

## 🛠️ 高级功能

### 更新记忆

```python
from memory_tool import get_memory_tool

memory = get_memory_tool()

# 通过 ID 更新
memory.update("memory_id_here", content="新内容", category="preference")
```

### 删除记忆

```python
memory.forget("memory_id_here")
```

### 整理记忆

```python
# 删除 90 天未访问的过时记忆
memory.consolidate()
```

### 清空所有记忆

```python
# 谨慎使用！会自动创建备份
memory.clear(confirm=True)
```

## ⚙️ 配置

编辑 `.kimi/skills/memory/config.json`：

```json
{
  "auto_remember": true,        // 自动记录会话信息
  "max_memories": 1000,         // 最大记忆数量
  "backup_count": 5,            // 备份保留数量
  "consolidate_days": 90        // 整理时间阈值
}
```

## 💡 使用建议

### ✅ 推荐记录

- 用户明确表达的偏好
- 项目关键配置信息
- 重要的技术决策及原因
- 频繁使用的代码片段
- 反复出现问题的解决方案

### ❌ 无需记录

- 临时调试信息
- 一次性文件内容
- 可推导的信息
- 敏感信息（密码、密钥）

## 🔧 故障排除

### 记忆未保存

检查 `.kimi/memory/` 目录是否有写入权限。

### 检索不准确

- 使用更具体的关键词
- 检查记忆分类是否正确
- 更新相关记忆内容

### 文件过大

- 运行 `memory.consolidate()` 整理
- 增加 `max_memories` 限制
- 手动删除旧记忆

## 📚 了解更多

详细文档请查看 `SKILL.md`

## 📄 许可证

MIT License
