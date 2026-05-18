#!/usr/bin/env python3
"""
记忆系统工具接口 - 供 Kimi CLI Agent 使用
提供简单易用的记忆操作函数
"""

import os
import sys
from typing import List, Optional, Dict, Any

# 添加当前目录到路径
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from memory_store import (
    MemoryStore, Memory,
    remember as _remember,
    recall as _recall,
    recall_by_category as _recall_by_category,
    recall_recent as _recall_recent,
    get_store
)


class MemoryTool:
    """记忆工具类 - 为 Agent 提供记忆功能"""
    
    def __init__(self):
        self.store = get_store()
    
    def remember(self, content: str, category: str = "fact", 
                 tags: str = None) -> str:
        """
        记住一条信息，保存到长期记忆
        
        Args:
            content: 要记忆的内容（简洁描述）
            category: 记忆类别
                - preference: 用户偏好
                - project: 项目信息
                - decision: 重要决策
                - entity: 重要实体（人名、项目名等）
                - fact: 事实信息
                - session: 会话摘要
            tags: 标签，用逗号分隔（可选）
            
        Returns:
            记忆 ID（可用于后续更新或删除）
            
        Example:
            >>> memory.remember("用户喜欢使用 C++17 标准", "preference", "cpp,coding")
            "a1b2c3d4e5f6"
        """
        tag_list = [t.strip() for t in tags.split(",")] if tags else []
        memory_id = self.store.remember(content, category, tag_list)
        return f"✓ 已记录 [ID: {memory_id}]"
    
    def recall(self, query: str, category: str = None, limit: int = 5) -> str:
        """
        从记忆中检索相关信息
        
        Args:
            query: 搜索关键词或问题
            category: 限定搜索类别（可选）
            limit: 返回结果数量（默认 5）
            
        Returns:
            格式化的记忆列表
            
        Example:
            >>> memory.recall("用户喜欢什么编程语言？")
            "找到 2 条相关记忆：\\n1. [preference] 用户喜欢使用 C++17 标准\\n2. ..."
        """
        results = self.store.recall(query, category, limit)
        
        if not results:
            return "未找到相关记忆。"
        
        lines = [f"找到 {len(results)} 条相关记忆："]
        for i, mem in enumerate(results, 1):
            cat_emoji = {
                "preference": "⭐",
                "project": "📁",
                "decision": "🎯",
                "entity": "👤",
                "fact": "📚",
                "session": "💬"
            }.get(mem.category, "•")
            
            lines.append(f"{i}. {cat_emoji} [{mem.category}] {mem.content}")
            if mem.tags:
                lines.append(f"   标签: {', '.join(mem.tags)}")
        
        return "\n".join(lines)
    
    def recall_by_category(self, category: str) -> str:
        """
        按类别获取所有记忆
        
        Args:
            category: 记忆类别
            
        Returns:
            该类别的所有记忆
        """
        results = self.store.recall_by_category(category)
        
        if not results:
            return f"类别 '{category}' 中没有记忆。"
        
        lines = [f"类别 '{category}' 共有 {len(results)} 条记忆："]
        for i, mem in enumerate(results, 1):
            lines.append(f"{i}. {mem.content}")
        
        return "\n".join(lines)
    
    def recall_recent(self, n: int = 5) -> str:
        """
        获取最近添加的记忆
        
        Args:
            n: 返回数量（默认 5）
            
        Returns:
            最近的记忆列表
        """
        results = self.store.recall_recent(n)
        
        if not results:
            return "没有记忆记录。"
        
        lines = [f"最近的 {len(results)} 条记忆："]
        for i, mem in enumerate(results, 1):
            cat_emoji = {
                "preference": "⭐",
                "project": "📁",
                "decision": "🎯",
                "entity": "👤",
                "fact": "📚",
                "session": "💬"
            }.get(mem.category, "•")
            
            lines.append(f"{i}. {cat_emoji} [{mem.category}] {mem.content}")
        
        return "\n".join(lines)
    
    def update(self, memory_id: str, content: str = None, 
               category: str = None) -> str:
        """
        更新已有记忆
        
        Args:
            memory_id: 记忆 ID
            content: 新内容
            category: 新类别
            
        Returns:
            更新结果
        """
        success = self.store.update(memory_id, content, category)
        if success:
            return f"✓ 记忆 {memory_id} 已更新"
        return f"✗ 未找到记忆 {memory_id}"
    
    def forget(self, memory_id: str) -> str:
        """
        删除指定记忆
        
        Args:
            memory_id: 要删除的记忆 ID
            
        Returns:
            删除结果
        """
        success = self.store.forget(memory_id)
        if success:
            return f"✓ 记忆 {memory_id} 已删除"
        return f"✗ 未找到记忆 {memory_id}"
    
    def stats(self) -> str:
        """
        获取记忆统计信息
        
        Returns:
            统计信息
        """
        stats = self.store.get_stats()
        
        lines = ["📊 记忆统计："]
        lines.append(f"  总记忆数: {stats['total_memories']}")
        lines.append(f"  最后更新: {stats['last_updated'] or 'N/A'}")
        lines.append(f"  最后备份: {stats['last_backup'] or 'N/A'}")
        
        if stats['categories']:
            lines.append("  类别分布:")
            for cat, count in stats['categories'].items():
                lines.append(f"    - {cat}: {count}")
        
        return "\n".join(lines)
    
    def consolidate(self) -> str:
        """
        整理记忆，删除过时条目
        
        Returns:
            整理结果
        """
        removed = self.store.consolidate()
        return f"✓ 已清理 {removed} 条过时记忆"
    
    def clear(self, confirm: bool = False) -> str:
        """
        清空所有记忆（谨慎使用！）
        
        Args:
            confirm: 确认清空
            
        Returns:
            操作结果
        """
        if not confirm:
            return "请设置 confirm=True 确认清空所有记忆"
        
        self.store.clear_all(backup=True)
        return "✓ 所有记忆已清空（已创建备份）"


# 创建全局实例
_memory_tool = None

def get_memory_tool() -> MemoryTool:
    """获取记忆工具实例"""
    global _memory_tool
    if _memory_tool is None:
        _memory_tool = MemoryTool()
    return _memory_tool


# 便捷函数（直接调用）
def remember(content: str, category: str = "fact", tags: str = None) -> str:
    """记住信息"""
    return get_memory_tool().remember(content, category, tags)


def recall(query: str, category: str = None, limit: int = 5) -> str:
    """检索记忆"""
    return get_memory_tool().recall(query, category, limit)


def memory_stats() -> str:
    """查看统计"""
    return get_memory_tool().stats()


# 初始化时自动记录会话信息
def auto_remember_session():
    """自动记录当前会话上下文"""
    try:
        cwd = os.getcwd()
        store = get_store()
        
        # 记录工作目录
        store.remember(
            f"工作目录: {cwd}",
            category="session",
            tags=["auto", "workspace"],
            metadata={"path": cwd}
        )
        
        # 尝试检测项目类型
        if os.path.exists("package.json"):
            store.remember("项目类型: Node.js 项目", "project", ["auto", "nodejs"])
        elif os.path.exists("requirements.txt") or os.path.exists("pyproject.toml"):
            store.remember("项目类型: Python 项目", "project", ["auto", "python"])
        elif any(f.endswith((".cpp", ".h", ".hpp")) for f in os.listdir(cwd)[:20]):
            store.remember("项目类型: C++ 项目", "project", ["auto", "cpp"])
        
    except Exception as e:
        pass  # 自动记录失败不影响主流程


# 模块加载时执行
auto_remember_session()


if __name__ == "__main__":
    # 命令行测试
    tool = MemoryTool()
    
    print(tool.remember("测试记忆：我喜欢用 Python", "preference", "python,coding"))
    print(tool.remember("项目名称: TestProject", "project", "test"))
    
    print("\n" + tool.recall("喜欢什么编程语言"))
    print("\n" + tool.stats())
