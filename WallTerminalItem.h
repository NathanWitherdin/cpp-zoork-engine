#ifndef WALLTERMINALITEM_H
#define WALLTERMINALITEM_H

#include "InteractableItem.h"
#include <iostream>

// Represents a wall terminal that the player can interact with
class WallTerminalItem : public InteractableItem {
public:
    // Constructor to initialize the terminal's name and description
    WallTerminalItem(const std::string& name, const std::string& description);

    // Displays information when the terminal is interacted with
    void interact() override;
};

#endif // WALLTERMINALITEM_H
