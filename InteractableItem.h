#ifndef INTERACTABLEITEM_H
#define INTERACTABLEITEM_H

#include "Item.h"

// Abstract base class for items the player can interact with directly (e.g., terminals, panels)
class InteractableItem : public Item {
public:
    // Constructor: sets item name and description; not takable by default
    InteractableItem(const std::string& name, const std::string& description)
        : Item(name, description, false) {}

    // Pure virtual function that defines custom interaction behavior
    virtual void interact() = 0;
};

#endif // INTERACTABLEITEM_H
