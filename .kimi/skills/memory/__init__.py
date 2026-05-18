"""
Memory System Skill for Kimi CLI

提供跨会话的持久化记忆功能。

Usage:
    from .kimi.skills.memory import remember, recall, memory_stats
    
    # 记住信息
    remember("用户喜欢使用 C++17", "preference", "cpp,coding")
    
    # 检索记忆
    result = recall("用户喜欢什么编程语言？")
    print(result)
    
    # 查看统计
    print(memory_stats())
"""

from .memory_tool import (
    remember,
    recall,
    memory_stats,
    get_memory_tool,
    MemoryTool
)

__version__ = "1.0.0"
__all__ = [
    "remember",
    "recall", 
    "memory_stats",
    "get_memory_tool",
    "MemoryTool"
]
