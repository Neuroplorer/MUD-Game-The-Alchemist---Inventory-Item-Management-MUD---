#ifndef GLOBAL_H
#define GLOBAL_H

#include <string>
#include <vector>
#include <map>
#include <set>

// 定义物品ID
using ItemId = int;

// 定义物品类型
enum ItemType {
    CONSUMABLE,   // 消耗品
    QUEST_ITEM,   // 任务物品
    EQUIPMENT,    // 装备
    MATERIAL      // 材料
};

// 定义物品的静态属性
struct ItemData {
    std::string name;
    ItemType type;
    std::string description;
};

// 全局物品数据库，键是物品ID，值是物品属性
extern std::map<ItemId, ItemData> g_itemDatabase;

// 全局属性集合，存储具有特定属性的物品ID
extern std::set<ItemId> g_undroppableItems;
extern std::set<ItemId> g_unusableItems;

// 模拟玩家属性（为了演示使用物品的效果）
struct Player {
    int hp;
    int maxHp;
    int attack;
    bool isPoisoned;
};

// 全局玩家对象（在实际项目中可能是一个类实例）
extern Player g_player;

#endif