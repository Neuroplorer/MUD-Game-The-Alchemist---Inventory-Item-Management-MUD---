#include "Global.h"
#include <iostream>

// 全局玩家对象初始化
Player g_player = {100, 100, 10, false};

// 全局物品数据库
std::map<ItemId, ItemData> g_itemDatabase = {
    {1, {"投掷石", CONSUMABLE, "战斗中使用：攻击 +10"}},
    {2, {"橄榄", CONSUMABLE, "恢复生命 +5"}},
    {3, {"椰枣", CONSUMABLE, "恢复生命 +10"}},
    {4, {"蝎毒解药", CONSUMABLE, "解除毒状态（每回合扣10生命）"}},
    {5, {"沙漠地图", QUEST_ITEM, "解锁沙漠区域"}},
    {6, {"乌凌和图明", QUEST_ITEM, "剧情关键道具，无法使用/丢弃"}},
    {7, {"莱拉的祝福", QUEST_ITEM, "触发主线转折，使用无效"}},
    {8, {"星光罗盘", EQUIPMENT, "解锁沙漠之心路径"}},
    {9, {"沙漠生存法则", MATERIAL, "可用于任务验证"}},
    {10, {"工作收入", MATERIAL, "+60 金钱"}},
};

// 无法丢弃的物品ID集合
std::set<ItemId> g_undroppableItems = {
    6 // 乌凌和图明
};

// 无法使用的物品ID集合
std::set<ItemId> g_unusableItems = {
    6, // 乌凌和图明
    7, // 莱拉的祝福
    8, // 星光罗盘
    9, // 沙漠生存法则
    10 // 工作收入
};