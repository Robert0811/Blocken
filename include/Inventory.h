#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include "Tile.h"

struct ItemStack
{
    TileType type;
    int count;

    ItemStack(TileType t = TileType::AIR, int c = 0)
        : type(t), count(c) {}
};

class Inventory
{
private:
    static const int MAX_SLOTS = 10;
    std::vector<ItemStack> slots;
    int selectedSlot;

public:
    Inventory();

    // Slot management
    bool addItem(TileType type, int count = 1);
    bool removeItem(TileType type, int count = 1);
    bool hasItem(TileType type, int count = 1) const;

    // Selection
    void selectSlot(int slot);
    void nextSlot();
    void prevSlot();
    int getSelectedSlot() const { return selectedSlot; }

    // Getters
    const ItemStack &getSlot(int index) const;
    ItemStack &getSlot(int index);
    TileType getSelectedType() const;
    int getSlotCount() const { return MAX_SLOTS; }

    // Utility
    void clear();
    bool isEmpty() const;
    int getTotalItems() const;
};

#endif
