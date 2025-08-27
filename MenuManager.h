#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include "BackPack.h"

class MenuManager {
public:
    void showBackPack(BackPack& backpack);
    void showPlayerStats();
private:
    void displayItemDetails(ItemId itemId);
};

#endif