#include "WearableItem.h"
#include <iostream>

// Constructor for wearable item; initializes with name, description, and wear effect
WearableItem::WearableItem(const std::string& name, const std::string& description, const std::string& effect)
    : Item(name, description, true), wearEffect(effect) {}

// Prompts the user on how to wear the item
void WearableItem::use() {
    std::cout << "To wear this item, type: wear " << getName() << "\n";
}

// Returns the effect associated with wearing the item (e.g., access, protection)
std::string WearableItem::getWearEffect() const {
    return wearEffect;
}
