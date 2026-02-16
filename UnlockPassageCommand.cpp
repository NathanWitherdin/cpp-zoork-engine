#include "UnlockPassageCommand.h"
#include "Passage.h"
#include "Player.h"
#include <iostream>
#include <algorithm> // For std::transform

// Helper function to convert strings to lowercase for comparison
std::string toLowercase(const std::string& input) {
    std::string output = input;
    std::transform(output.begin(), output.end(), output.begin(), ::tolower);
    return output;
}

UnlockPassageCommand::UnlockPassageCommand(GameObject* g) : Command(g) {}

void UnlockPassageCommand::execute() {
    auto* passage = dynamic_cast<Passage*>(gameObject);
    if (!passage) {
        std::cout << "Error: Invalid passage.\n";
        return;
    }

    // Check if the passage is already unlocked
    if (!passage->isLocked()) {
        std::cout << "The passage is already unlocked.\n";
        return;
    }

    // Retrieve the name of the required item
    const std::string& requiredItem = passage->getRequiredItemName();
    bool hasItem = false;

    // Check if player has the required item (case-insensitive)
    for (const auto& item : Player::instance()->getInventory()) {
        if (toLowercase(item->getName()) == toLowercase(requiredItem)) {
            hasItem = true;
            break;
        }
    }

    // Unlock if player has item, otherwise display error
    if (hasItem) {
        passage->unlock();
        std::cout << "You used the " << requiredItem << " to unlock the passage.\n";
    } else {
        std::cout << "You need the \"" << requiredItem << "\" to unlock this.\n";
    }
}
