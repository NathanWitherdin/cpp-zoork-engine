#include "PanelItem.h"
#include "Player.h"
#include "Room.h"
#include "Passage.h"
#include <iostream>

// Constructor for the elevator control panel item
PanelItem::PanelItem(const std::string& name, const std::string& description,
                     Room* f0, Room* f1, Room* f2, Room* f3, Room* f4,
                     std::shared_ptr<Passage> lifePassage)
    : InteractableItem(name, description),
      floor0(f0), floor1(f1), floor2(f2), floor3(f3), floor4(f4),
      passage1(std::move(lifePassage)) {}

// Called when the player uses the panel
void PanelItem::use() {
    Player* player = Player::instance();

    // Ensure the player is currently in the elevator
    if (player->getCurrentRoom()->getName() != "elevator") {
        std::cout << "You can't use the panel here.\n";
        return;
    }

    // Prompt the player to select a floor
    std::cout << "Which floor? (0 = Airlock, 1 = Life Support, 2 = Bridge, 3 = Medical Bay, 4 = Crew Quarters)\n> ";
    std::string input;
    std::getline(std::cin, input);

    if (input == "0") {
        player->setCurrentRoom(floor0);
        floor0->enter();
    } else if (input == "1") {
        // Check if passage to Life Support is locked
        if (passage1 && passage1->isLocked()) {
            std::cout << "The passage is locked. You need the \""
                      << passage1->getRequiredItemName() << "\" to open it.\n";
            return;
        }
        player->setCurrentRoom(floor1);
        floor1->enter();
    } else if (input == "2") {
        player->setCurrentRoom(floor2);
        floor2->enter();
    } else if (input == "3") {
        player->setCurrentRoom(floor3);
        floor3->enter();
    } else if (input == "4") {
        player->setCurrentRoom(floor4);
        floor4->enter();
    } else {
        std::cout << "Invalid floor.\n";
    }
}

// Triggers the use() logic when the player interacts with the panel
void PanelItem::interact() {
    use();
}
