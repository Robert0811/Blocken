#include "Inventory.h"

Inventory::Inventory() : selectedSlot(0)
{
    slots.resize(MAX_SLOTS);
}

bool Inventory::addItem(TileType type, int count)
{
    if (type == TileType::AIR || count <= 0)
        return false;

    // Try to add to existing stack
    for (auto &slot : slots)
    {
        if (slot.type == type)
        {
            slot.count += count;
            return true;
        }
    }

    // Find empty slot
    for (auto &slot : slots)
    {
        if (slot.type == TileType::AIR || slot.count == 0)
        {
            slot.type = type;
            slot.count = count;
            return true;
        }
    }

    return false; // Inventory full
}

bool Inventory::removeItem(TileType type, int count)
{
    if (type == TileType::AIR || count <= 0)
        return false;

    for (auto &slot : slots)
    {
        if (slot.type == type && slot.count >= count)
        {
            slot.count -= count;
            if (slot.count == 0)
            {
                slot.type = TileType::AIR;
            }
            return true;
        }
    }

    return false;
}

bool Inventory::hasItem(TileType type, int count) const
{
    if (type == TileType::AIR)
        return false;

    for (const auto &slot : slots)
    {
        if (slot.type == type && slot.count >= count)
        {
            return true;
        }
    }

    return false;
}

void Inventory::selectSlot(int slot)
{
    if (slot >= 0 && slot < MAX_SLOTS)
    {
        selectedSlot = slot;
    }
}

void Inventory::nextSlot()
{
    selectedSlot = (selectedSlot + 1) % MAX_SLOTS;
}

void Inventory::prevSlot()
{
    selectedSlot = (selectedSlot - 1 + MAX_SLOTS) % MAX_SLOTS;
}

const ItemStack &Inventory::getSlot(int index) const
{
    static ItemStack empty;
    if (index < 0 || index >= MAX_SLOTS)
        return empty;
    return slots[index];
}

ItemStack &Inventory::getSlot(int index)
{
    static ItemStack empty;
    if (index < 0 || index >= MAX_SLOTS)
        return empty;
    return slots[index];
}

TileType Inventory::getSelectedType() const
{
    return slots[selectedSlot].type;
}

void Inventory::clear()
{
    for (auto &slot : slots)
    {
        slot.type = TileType::AIR;
        slot.count = 0;
    }
}

bool Inventory::isEmpty() const
{
    for (const auto &slot : slots)
    {
        if (slot.count > 0)
            return false;
    }
    return true;
}

int Inventory::getTotalItems() const
{
    int total = 0;
    for (const auto &slot : slots)
    {
        total += slot.count;
    }
    return total;
}
