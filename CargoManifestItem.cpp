#include "CargoManifestItem.h"

// Constructor for CargoManifestItem, passes name and description to the base InteractableItem
CargoManifestItem::CargoManifestItem(const std::string& name, const std::string& description)
    : InteractableItem(name, description) {}

// Defines interaction behavior when the player uses this item
void CargoManifestItem::interact() {
    std::cout << "You access the cargo manifest terminal. The display lists:\n"
              << "- Crate of tools: Docking Bay\n"
              << "- Emergency supplies: Life Support\n"
              << "- Confidential documents: Security\n";
}
