#ifndef BACKPACK_H
#define BACKPACK_H

#include "Global.h"

const int MAX_BAG_SLOTS = 20;
const int MAX_STACK_SIZE = 10;

// 背包中存储的物品实例
struct BagItem {
    ItemId id;
    int count;
};

class BackPack {
public:
    BackPack();

    // 增加物品到背包
    bool addItem(ItemId itemId, int count = 1);

    // 使用物品
    void useItem(size_t index);

    // 丢弃物品
    void removeItem(size_t index);

    // 获取背包所有物品列表
    const std::vector<BagItem>& getItems() const;

private:
    std::vector<BagItem> items;
};

#endif