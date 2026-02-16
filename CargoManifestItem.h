#ifndef CARGOMANIFESTITEM_H
#define CARGOMANIFESTITEM_H

#include "InteractableItem.h"
#include <iostream>

// Represents a cargo manifest terminal that can be interacted with
class CargoManifestItem : public InteractableItem {
public:
    // Constructs the item with a name and description
    CargoManifestItem(const std::string& name, const std::string& description);

    // Defines the interaction behavior when the player uses this item
    void interact() override;
};

#endif // CARGOMANIFESTITEM_H
