#include "MenuManager.h"
#include <iostream>

void MenuManager::showBackPack(BackPack& backpack) {
    int choice;
    do {
        system("cls"); // 清屏
        std::cout << "=== 背包 ===\n";
        std::cout << "--------------------------------------------------\n";
        
        const auto& allItems = backpack.getItems();
        if (allItems.empty()) {
            std::cout << "背包里空空如也。\n";
        } else {
            for (size_t i = 0; i < allItems.size(); ++i) {
                const auto& bagItem = allItems[i];
                const auto& itemData = g_itemDatabase.at(bagItem.id);
                std::cout << i + 1 << ". ";
                std::cout << itemData.name;
                if (bagItem.count > 1) {
                    std::cout << " x" << bagItem.count;
                }
                std::cout << " (" << itemData.description << ")\n";
            }
        }

        std::cout << "--------------------------------------------------\n";
        std::cout << "1. 使用  2. 丢弃  3. 返回  4. 查看详情\n";
        std::cout << "请输入选项: ";
        std::cin >> choice;

        if (choice == 1) {
            int itemIndex;
            std::cout << "请输入要使用的物品编号: ";
            std::cin >> itemIndex;
            backpack.useItem(itemIndex - 1); // 调整索引
            std::cout << "按任意键继续...\n";
            std::cin.ignore();
            std::cin.get();
        } else if (choice == 2) {
            int itemIndex;
            std::cout << "请输入要丢弃的物品编号: ";
            std::cin >> itemIndex;
            backpack.removeItem(itemIndex - 1); // 调整索引
            std::cout << "按任意键继续...\n";
            std::cin.ignore();
            std::cin.get();
        } else if (choice == 4) {
             int itemIndex;
            std::cout << "请输入要查看的物品编号: ";
            std::cin >> itemIndex;
            if (itemIndex > 0 && itemIndex <= allItems.size()) {
                displayItemDetails(allItems[itemIndex - 1].id);
            } else {
                std::cout << "无效的物品编号。\n";
            }
            std::cout << "按任意键继续...\n";
            std::cin.ignore();
            std::cin.get();
        }
    } while (choice != 3);
}

void MenuManager::displayItemDetails(ItemId itemId) {
    if (g_itemDatabase.find(itemId) == g_itemDatabase.end()) {
        std::cout << "物品数据不存在。\n";
        return;
    }
    const auto& itemData = g_itemDatabase.at(itemId);
    std::cout << "\n=== 物品详情 ===\n";
    std::cout << "名称: " << itemData.name << "\n";
    std::cout << "类型: ";
    switch (itemData.type) {
        case CONSUMABLE: std::cout << "消耗品"; break;
        case QUEST_ITEM: std::cout << "任务物品"; break;
        case EQUIPMENT:  std::cout << "装备"; break;
        case MATERIAL:   std::cout << "材料"; break;
    }
    std::cout << "\n";
    std::cout << "描述: " << itemData.description << "\n";
}

void MenuManager::showPlayerStats() {
    std::cout << "=== 玩家状态 ===\n";
    std::cout << "生命值: " << g_player.hp << "/" << g_player.maxHp << "\n";
    std::cout << "攻击力: " << g_player.attack << "\n";
    std::cout << "中毒状态: " << (g_player.isPoisoned ? "是" : "否") << "\n";
    std::cout << "---------------------\n";
}