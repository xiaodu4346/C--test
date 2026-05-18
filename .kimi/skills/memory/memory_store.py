#!/usr/bin/env python3
"""
轻量级记忆存储系统 - 核心实现
提供跨会话的持久化记忆功能
"""

import json
import os
import time
import hashlib
import re
from datetime import datetime
from pathlib import Path
from typing import List, Dict, Optional, Any
from dataclasses import dataclass, asdict


@dataclass
class Memory:
    """记忆条目数据结构"""
    id: str
    content: str
    category: str
    created_at: str
    updated_at: str
    access_count: int
    last_accessed: Optional[str]
    tags: List[str]
    metadata: Dict[str, Any]
    
    @classmethod
    def create(cls, content: str, category: str = "fact", 
               tags: List[str] = None, metadata: Dict[str, Any] = None) -> "Memory":
        """创建新的记忆条目"""
        now = datetime.now().isoformat()
        memory_id = hashlib.md5(f"{content}{now}".encode()).hexdigest()[:12]
        return cls(
            id=memory_id,
            content=content,
            category=category,
            created_at=now,
            updated_at=now,
            access_count=0,
            last_accessed=None,
            tags=tags or [],
            metadata=metadata or {}
        )
    
    def to_dict(self) -> Dict:
        return asdict(self)
    
    @classmethod
    def from_dict(cls, data: Dict) -> "Memory":
        return cls(**data)


class MemoryStore:
    """记忆存储管理器"""
    
    VALID_CATEGORIES = {"preference", "project", "decision", "entity", "fact", "session"}
    
    def __init__(self, base_path: str = None):
        """初始化记忆存储
        
        Args:
            base_path: 记忆文件存储路径，默认为 .kimi/memory/
        """
        if base_path is None:
            base_path = os.path.join(os.getcwd(), ".kimi", "memory")
        
        self.base_path = Path(base_path)
        self.memories_file = self.base_path / "memories.jsonl"
        self.index_file = self.base_path / "index.json"
        self.backup_dir = self.base_path / "backup"
        
        self._ensure_directories()
        self._memories: List[Memory] = []
        self._index: Dict[str, Any] = {}
        self._load()
    
    def _ensure_directories(self):
        """确保必要的目录和文件存在"""
        self.base_path.mkdir(parents=True, exist_ok=True)
        self.backup_dir.mkdir(exist_ok=True)
        
        if not self.memories_file.exists():
            self.memories_file.touch()
        
        if not self.index_file.exists():
            self._save_index({
                "version": "1.0",
                "created_at": datetime.now().isoformat(),
                "memory_count": 0,
                "categories": {},
                "last_backup": None
            })
    
    def _load(self):
        """从文件加载所有记忆"""
        self._memories = []
        
        if self.memories_file.exists():
            with open(self.memories_file, 'r', encoding='utf-8') as f:
                for line in f:
                    line = line.strip()
                    if line:
                        try:
                            data = json.loads(line)
                            self._memories.append(Memory.from_dict(data))
                        except json.JSONDecodeError:
                            continue
        
        if self.index_file.exists():
            with open(self.index_file, 'r', encoding='utf-8') as f:
                self._index = json.load(f)
    
    def _save(self):
        """保存所有记忆到文件"""
        # 保存记忆数据
        with open(self.memories_file, 'w', encoding='utf-8') as f:
            for memory in self._memories:
                f.write(json.dumps(memory.to_dict(), ensure_ascii=False) + '\n')
        
        # 更新索引
        self._update_index()
        self._save_index(self._index)
    
    def _save_index(self, index: Dict):
        """保存索引文件"""
        with open(self.index_file, 'w', encoding='utf-8') as f:
            json.dump(index, f, ensure_ascii=False, indent=2)
    
    def _update_index(self):
        """更新索引统计"""
        categories = {}
        for m in self._memories:
            categories[m.category] = categories.get(m.category, 0) + 1
        
        self._index.update({
            "memory_count": len(self._memories),
            "categories": categories,
            "last_updated": datetime.now().isoformat()
        })
    
    def _create_backup(self):
        """创建备份"""
        if not self.memories_file.exists() or self.memories_file.stat().st_size == 0:
            return
        
        timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
        backup_file = self.backup_dir / f"memories_{timestamp}.jsonl"
        
        import shutil
        shutil.copy2(self.memories_file, backup_file)
        
        # 清理旧备份（保留最近 5 个）
        backups = sorted(self.backup_dir.glob("memories_*.jsonl"))
        for old_backup in backups[:-5]:
            old_backup.unlink()
        
        self._index["last_backup"] = timestamp
        self._save_index(self._index)
    
    def remember(self, content: str, category: str = "fact", 
                 tags: List[str] = None, metadata: Dict[str, Any] = None) -> str:
        """添加新记忆
        
        Args:
            content: 记忆内容
            category: 类别 (preference/project/decision/entity/fact/session)
            tags: 标签列表
            metadata: 额外元数据
            
        Returns:
            记忆 ID
        """
        if category not in self.VALID_CATEGORIES:
            category = "fact"
        
        # 检查是否已存在相似记忆
        similar = self._find_similar(content)
        if similar and similar[0][1] > 0.85:  # 相似度阈值
            # 更新现有记忆
            existing = similar[0][0]
            existing.content = content
            existing.updated_at = datetime.now().isoformat()
            existing.tags = list(set(existing.tags + (tags or [])))
            existing.metadata.update(metadata or {})
            self._save()
            return existing.id
        
        # 创建新记忆
        memory = Memory.create(content, category, tags, metadata)
        self._memories.append(memory)
        self._save()
        
        # 自动备份（每 10 条记忆）
        if len(self._memories) % 10 == 0:
            self._create_backup()
        
        return memory.id
    
    def _extract_keywords(self, text: str) -> List[str]:
        """提取关键词，支持中英文"""
        # 中文按字符切分，英文按单词切分
        keywords = []
        
        # 提取中文单字和连续字符
        i = 0
        while i < len(text):
            char = text[i]
            # 中文字符
            if '\u4e00' <= char <= '\u9fff':
                keywords.append(char)
                i += 1
            # 英文单词
            elif char.isalpha():
                word = char
                i += 1
                while i < len(text) and text[i].isalpha():
                    word += text[i]
                    i += 1
                keywords.append(word.lower())
            else:
                i += 1
        
        return keywords
    
    def recall(self, query: str, category: str = None, limit: int = 5) -> List[Memory]:
        """检索记忆
        
        Args:
            query: 搜索关键词或问题
            category: 限定类别（可选）
            limit: 返回结果数量
            
        Returns:
            匹配的记忆列表
        """
        if not self._memories:
            return []
        
        candidates = self._memories
        if category:
            candidates = [m for m in candidates if m.category == category]
        
        # 简单相关性评分
        scored = []
        query_lower = query.lower()
        query_keywords = self._extract_keywords(query_lower)
        
        for memory in candidates:
            score = 0
            content_lower = memory.content.lower()
            content_keywords = self._extract_keywords(content_lower)
            
            # 完全匹配加分
            if query_lower in content_lower:
                score += 15
            
            # 关键词匹配（中文单字匹配）
            for qkw in query_keywords:
                for ckw in content_keywords:
                    if qkw == ckw:
                        score += 2
                    elif qkw in ckw or ckw in qkw:  # 部分匹配
                        score += 1
            
            # 类别匹配（如果查询中包含类别相关词）
            category_keywords = {
                'preference': ['喜欢', '偏好', '习惯', '爱', 'preference', 'like'],
                'project': ['项目', '工程', 'project', 'workspace'],
                'decision': ['决定', '决策', 'decision', 'choose'],
                'entity': ['实体', '名字', 'entity', 'name'],
                'fact': ['事实', '知识', 'fact', 'knowledge'],
                'session': ['会话', '对话', 'session', 'conversation']
            }
            for cat, words in category_keywords.items():
                if any(w in query_lower for w in words):
                    if memory.category == cat:
                        score += 5
            
            # 标签匹配
            for tag in memory.tags:
                tag_lower = tag.lower()
                if tag_lower in query_lower:
                    score += 3
                for qkw in query_keywords:
                    if qkw in tag_lower or tag_lower in qkw:
                        score += 1
            
            # 访问频率加权（常用记忆优先）
            score += memory.access_count * 0.1
            
            # 时间衰减（新记忆优先）
            try:
                created = datetime.fromisoformat(memory.created_at)
                days_old = (datetime.now() - created).days
                score -= days_old * 0.01  # 每天衰减 0.01
            except:
                pass
            
            if score > 0:
                scored.append((memory, score))
        
        # 排序并返回
        scored.sort(key=lambda x: x[1], reverse=True)
        results = [m for m, _ in scored[:limit]]
        
        # 更新访问统计
        for memory in results:
            memory.access_count += 1
            memory.last_accessed = datetime.now().isoformat()
        
        if results:
            self._save()
        
        return results
    
    def recall_by_category(self, category: str) -> List[Memory]:
        """按类别获取记忆"""
        return [m for m in self._memories if m.category == category]
    
    def recall_recent(self, n: int = 5) -> List[Memory]:
        """获取最近添加的记忆"""
        sorted_memories = sorted(
            self._memories,
            key=lambda m: m.created_at,
            reverse=True
        )
        return sorted_memories[:n]
    
    def recall_by_tag(self, tag: str) -> List[Memory]:
        """按标签获取记忆"""
        return [m for m in self._memories if tag in m.tags]
    
    def get(self, memory_id: str) -> Optional[Memory]:
        """通过 ID 获取记忆"""
        for memory in self._memories:
            if memory.id == memory_id:
                memory.access_count += 1
                memory.last_accessed = datetime.now().isoformat()
                self._save()
                return memory
        return None
    
    def update(self, memory_id: str, content: str = None, 
               category: str = None, tags: List[str] = None) -> bool:
        """更新记忆
        
        Args:
            memory_id: 记忆 ID
            content: 新内容（可选）
            category: 新类别（可选）
            tags: 新标签（可选）
            
        Returns:
            是否成功更新
        """
        memory = self.get(memory_id)
        if not memory:
            return False
        
        if content is not None:
            memory.content = content
        if category is not None and category in self.VALID_CATEGORIES:
            memory.category = category
        if tags is not None:
            memory.tags = tags
        
        memory.updated_at = datetime.now().isoformat()
        self._save()
        return True
    
    def forget(self, memory_id: str) -> bool:
        """删除记忆"""
        for i, memory in enumerate(self._memories):
            if memory.id == memory_id:
                del self._memories[i]
                self._save()
                return True
        return False
    
    def clear_all(self, backup: bool = True):
        """清空所有记忆
        
        Args:
            backup: 是否先创建备份
        """
        if backup:
            self._create_backup()
        
        self._memories = []
        self._save()
    
    def _find_similar(self, content: str) -> List[tuple]:
        """查找相似的记忆（简单实现）"""
        results = []
        content_lower = content.lower()
        
        for memory in self._memories:
            # 简单的 Jaccard 相似度
            words1 = set(content_lower.split())
            words2 = set(memory.content.lower().split())
            
            if not words1 or not words2:
                continue
            
            intersection = len(words1 & words2)
            union = len(words1 | words2)
            similarity = intersection / union if union > 0 else 0
            
            if similarity > 0.5:  # 最低相似度
                results.append((memory, similarity))
        
        results.sort(key=lambda x: x[1], reverse=True)
        return results
    
    def get_stats(self) -> Dict:
        """获取记忆统计信息"""
        return {
            "total_memories": len(self._memories),
            "categories": self._index.get("categories", {}),
            "last_updated": self._index.get("last_updated"),
            "last_backup": self._index.get("last_backup")
        }
    
    def consolidate(self, max_age_days: int = 90):
        """整理记忆，删除过时的条目
        
        Args:
            max_age_days: 超过此天数的未访问记忆将被删除
        """
        now = datetime.now()
        to_keep = []
        
        for memory in self._memories:
            # 保留高访问量的记忆
            if memory.access_count >= 3:
                to_keep.append(memory)
                continue
            
            # 检查最后访问时间
            if memory.last_accessed:
                try:
                    last_access = datetime.fromisoformat(memory.last_accessed)
                    days_since_access = (now - last_access).days
                    if days_since_access < max_age_days:
                        to_keep.append(memory)
                except:
                    to_keep.append(memory)
            else:
                # 从未访问过的，检查创建时间
                try:
                    created = datetime.fromisoformat(memory.created_at)
                    days_since_create = (now - created).days
                    if days_since_create < max_age_days // 2:
                        to_keep.append(memory)
                except:
                    to_keep.append(memory)
        
        removed_count = len(self._memories) - len(to_keep)
        if removed_count > 0:
            self._create_backup()
            self._memories = to_keep
            self._save()
        
        return removed_count


# 全局实例（单例模式）
_store_instance = None

def get_store() -> MemoryStore:
    """获取全局记忆存储实例"""
    global _store_instance
    if _store_instance is None:
        _store_instance = MemoryStore()
    return _store_instance


def remember(content: str, category: str = "fact", 
             tags: List[str] = None, metadata: Dict[str, Any] = None) -> str:
    """便捷函数：添加记忆"""
    return get_store().remember(content, category, tags, metadata)


def recall(query: str, category: str = None, limit: int = 5) -> List[Memory]:
    """便捷函数：检索记忆"""
    return get_store().recall(query, category, limit)


def recall_by_category(category: str) -> List[Memory]:
    """便捷函数：按类别检索"""
    return get_store().recall_by_category(category)


def recall_recent(n: int = 5) -> List[Memory]:
    """便捷函数：获取最近记忆"""
    return get_store().recall_recent(n)


if __name__ == "__main__":
    # 简单测试
    store = MemoryStore()
    
    # 添加测试记忆
    mid1 = store.remember("用户喜欢使用 C++ 编程", "preference", ["coding", "cpp"])
    mid2 = store.remember("项目名称: C++test", "project", ["project"])
    
    print(f"Added memories: {mid1}, {mid2}")
    
    # 检索测试
    results = store.recall("用户喜欢什么编程语言")
    print(f"Found {len(results)} results:")
    for r in results:
        print(f"  - {r.content} ({r.category})")
    
    # 统计
    print(f"\nStats: {store.get_stats()}")
