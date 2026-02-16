#ifndef ZOORK_WEARABLEITEM_H
#define ZOORK_WEARABLEITEM_H

#include "Item.h"
#include <string>

// Represents an item that can be worn by the player (e.g., helmet, gloves)
class WearableItem : public Item {
public:
    // Constructor with wear effect (e.g., "vacuum_protection")
    WearableItem(const std::string& name, const std::string& description, const std::string& effect);

    // Override use to instruct the player
    void use() override;

    // Retrieves the item's associated effect
    std::string getWearEffect() const;

private:
    std::string wearEffect;
};

#endif // ZOORK_WEARABLEITEM_H
