#include "KeycardProgrammerItem.h"
#include <iostream>
#include <memory>
#include "Item.h"

// Defines what happens when the player interacts with the keycard programming terminal
void KeycardProgrammerItem::interact() {
    Player* player = Player::instance();
    auto inventory = player->getInventory();

    // Look for a blank keycard in the player's inventory
    for (const auto& item : inventory) {
        if (item->getName() == "keycard") {
            // Remove blank keycard from inventory
            player->dropItem("keycard");

            // Add a programmed keycard instead
            auto programmed = std::make_shared<Item>(
                "programmed keycard", "Used to open secure doors.");
            player->addItem(programmed);

            std::cout << "You insert the blank keycard into the terminal. It is now programmed.\n";
            return;
        }
    }

    // Inform the player if they don't have a blank keycard
    std::cout << "You need a blank keycard to use this terminal.\n";
}
