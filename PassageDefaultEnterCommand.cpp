#include "PassageDefaultEnterCommand.h"
#include "Passage.h"
#include "Player.h"
#include <iostream>

// This command is executed when the player attempts to move through a passage
void PassageDefaultEnterCommand::execute() {
    // Attempt to cast the gameObject pointer to a Passage
    auto* passage = dynamic_cast<Passage*>(gameObject);
    if (!passage) {
        std::cout << "Error: Invalid passage.\n";
        return;
    }

    // Check if the passage is locked
    if (passage->isLocked()) {
        std::cout << "The passage is locked. You need the \""
                  << passage->getRequiredItemName() << "\" to open it.\n";
        return;
    }

    // Move the player to the room the passage leads to
    Player::instance()->setCurrentRoom(passage->getTo());

    // Trigger the room's enter behavior (e.g., display description)
    passage->getTo()->enter();
}
