#include "BackPack.h"
#include <iostream>

BackPack::BackPack() {
    items.reserve(MAX_BAG_SLOTS);
}

bool BackPack::addItem(ItemId itemId, int count) {
    if (g_itemDatabase.find(itemId) == g_itemDatabase.end()) {
        std::cerr << "错误：物品 ID " << itemId << " 不存在于数据库中。\n";
        return false;
    }

    // 检查是否可以堆叠
    for (auto& item : items) {
        if (item.id == itemId && item.count < MAX_STACK_SIZE) {
            item.count += count;
            return true;
        }
    }

    // 检查背包是否已满
    if (items.size() >= MAX_BAG_SLOTS) {
        std::cout << "背包已满！\n";
        return false;
    }

    // 添加新物品
    items.push_back({itemId, count});
    return true;
}

void BackPack::useItem(size_t index) {
    if (index >= items.size()) {
        std::cout << "无效的物品索引。\n";
        return;
    }

    const auto& bagItem = items[index];
    const auto& itemData = g_itemDatabase.at(bagItem.id);

    // 检查是否可以被使用
    if (g_unusableItems.count(bagItem.id)) {
        std::cout << "无法使用此物品！\n";
        return;
    }

    switch (itemData.type) {
        case CONSUMABLE:
            if (itemData.name == "橄榄") {
                g_player.hp += 5;
                if (g_player.hp > g_player.maxHp) g_player.hp = g_player.maxHp;
                std::cout << "使用橄榄，恢复了 5 点生命。\n";
            } else if (itemData.name == "椰枣") {
                g_player.hp += 10;
                if (g_player.hp > g_player.maxHp) g_player.hp = g_player.maxHp;
                std::cout << "使用椰枣，恢复了 10 点生命。\n";
            } else if (itemData.name == "蝎毒解药") {
                g_player.isPoisoned = false;
                std::cout << "使用蝎毒解药，解除了中毒状态。\n";
            } else if (itemData.name == "投掷石") {
                std::cout << "使用投掷石，战斗中可增加 10 点攻击力。\n";
            }
            items[index].count--;
            if (items[index].count <= 0) {
                items.erase(items.begin() + index);
            }
            break;
        default:
            std::cout << "无法使用此物品。\n";
            break;
    }
}

void BackPack::removeItem(size_t index) {
    if (index >= items.size()) {
        std::cout << "无效的物品索引。\n";
        return;
    }

    const auto& bagItem = items[index];
    
    // 检查是否可以被丢弃
    if (g_undroppableItems.count(bagItem.id)) {
        std::cout << "无法丢弃此物品！\n";
        return;
    }
    
    // 丢弃物品
    std::cout << "已丢弃 " << g_itemDatabase.at(bagItem.id).name << "。\n";
    items.erase(items.begin() + index);
}

const std::vector<BagItem>& BackPack::getItems() const {
    return items;
}