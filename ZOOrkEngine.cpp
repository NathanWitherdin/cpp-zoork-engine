#include "ZOOrkEngine.h"
#include "Container.h"
#include "ReadableItem.h"
#include "WearableItem.h"
#include "InteractableItem.h"
#include "UnlockPassageCommand.h"

#include <utility>
#include <memory>
#include <algorithm>
#include <map>
#include <set>

extern std::map<std::set<std::string>, std::shared_ptr<Item>> combinationResults;

// Initialize the game engine with the starting room
ZOOrkEngine::ZOOrkEngine(std::shared_ptr<Room> start) {
    player = Player::instance();
    player->setCurrentRoom(start.get());
    player->getCurrentRoom()->enter();
}

// Main game loop – waits for user input and processes commands
void ZOOrkEngine::run() {
    while (!gameOver) {
        std::cout << "> ";
        std::string input;
        std::getline(std::cin, input);

        std::vector<std::string> words = tokenizeString(input);
        if (words.empty()) continue;

        std::string command = words[0];
        std::vector<std::string> arguments(words.begin() + 1, words.end());

        // Command dispatch
        if (command == "go") handleGoCommand(arguments);
        else if (command == "look" || command == "inspect") handleLookCommand(arguments);
        else if (command == "take" || command == "get") handleTakeCommand(arguments);
        else if (command == "drop") handleDropCommand(arguments);
        else if (command == "inventory" || command == "i") handleInventoryCommand(arguments);
        else if (command == "use") handleUseCommand(arguments);
        else if (command == "read") handleReadCommand(arguments);
        else if (command == "open") handleOpenCommand(arguments);
        else if (command == "wear") handleWearCommand(arguments);
        else if (command == "remove") handleRemoveCommand(arguments);
        else if (command == "combine") handleCombineCommand(arguments);
        else if (command == "put") handlePutCommand(arguments);
        else if (command == "quit") handleQuitCommand(arguments);
        else std::cout << "I don't understand that command.\n";
    }
}

// Moves player in a direction if passage is valid and unlocked
void ZOOrkEngine::handleGoCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Go where?\n";
        return;
    }

    std::string direction = makeLowercase(arguments[0]);
    Room* currentRoom = player->getCurrentRoom();
    auto passage = currentRoom->getPassage(direction);

    if (!passage || !passage->getTo()) {
        std::cout << "You can't go that way.\n";
        return;
    }

    if (passage->isLocked()) {
        std::cout << "The passage is locked. You need the \"" << passage->getRequiredItemName() << "\" to open it.\n";
        return;
    }

    player->setCurrentRoom(passage->getTo());
    passage->enter();
}

// Shows room description, visible items, or contents of a container
void ZOOrkEngine::handleLookCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << player->getCurrentRoom()->getDescription() << std::endl;

        for (const auto& item : player->getCurrentRoom()->getItems()) {
            std::cout << "You see a " << item->getName() << " here." << std::endl;
        }
        return;
    }

    if (arguments.size() >= 2 && arguments[0] == "in") {
        std::string containerName = makeLowercase(arguments[1]);
        auto container = std::dynamic_pointer_cast<Container>(player->getCurrentRoom()->getItem(containerName));
        if (!container) {
            std::cout << "There is no container called \"" << containerName << "\" here.\n";
            return;
        }
        container->listContents();
        return;
    }

    std::string target = makeLowercase(arguments[0]);
    for (const auto& item : player->getCurrentRoom()->getItems()) {
        if (makeLowercase(item->getName()) == target) {
            std::cout << item->getDescription() << std::endl;
            return;
        }
    }
    std::cout << "You don't see that here.\n";
}

// Takes an item from the room or a container
void ZOOrkEngine::handleTakeCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Take what?\n";
        return;
    }

    if (arguments.size() >= 3 && arguments[1] == "from") {
        std::string itemName = makeLowercase(arguments[0]);
        std::string containerName = makeLowercase(arguments[2]);
        auto container = std::dynamic_pointer_cast<Container>(player->getCurrentRoom()->getItem(containerName));

        if (!container || !container->isOpened()) {
            std::cout << "You can't take from that.\n";
            return;
        }

        auto item = container->takeItem(itemName);
        if (item && item->isTakable()) {
            player->addItem(item);
            std::cout << "You take the " << item->getName() << " from the " << container->getName() << ".\n";
        } else {
            std::cout << "You can't take that.\n";
        }
        return;
    }

    std::string itemName = makeLowercase(arguments[0]);
    auto item = player->getCurrentRoom()->getItem(itemName);

    if (item && item->isTakable()) {
        player->addItem(player->getCurrentRoom()->takeItem(itemName));
        std::cout << "You take the " << item->getName() << ".\n";
    } else {
        std::cout << "You can't take that.\n";
    }
}

// Drops an item from inventory into the current room
void ZOOrkEngine::handleDropCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Drop what?\n";
        return;
    }

    std::string itemName = makeLowercase(arguments[0]);
    auto item = player->dropItem(itemName);
    if (item) {
        player->getCurrentRoom()->addItem(item);
        std::cout << "You dropped the " << item->getName() << ".\n";
    } else {
        std::cout << "You don't have that.\n";
    }
}

// Lists items in the player's inventory
void ZOOrkEngine::handleInventoryCommand(std::vector<std::string>) {
    auto inventory = player->getInventory();
    if (inventory.empty()) {
        std::cout << "Your inventory is empty.\n";
    } else {
        std::cout << "You are carrying:\n";
        for (const auto& item : inventory) {
            std::cout << "- " << item->getName() << ": " << item->getDescription() << "\n";
        }
    }
}

// Uses an item in the room or inventory (context-sensitive)
void ZOOrkEngine::handleUseCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Use what?\n";
        return;
    }

    std::string itemName = makeLowercase(arguments[0]);
    std::shared_ptr<Item> item;

    // Try to find the item in inventory or room
    for (const auto& inv : player->getInventory()) {
        if (makeLowercase(inv->getName()) == itemName) {
            item = inv;
            break;
        }
    }
    if (!item) item = player->getCurrentRoom()->getItem(itemName);

    // Special case: flashlight in Hidden Shaft
    if (itemName == "flashlight" && player->getCurrentRoom()->getName() == "Hidden Shaft") {
        std::cout << "You shine the flashlight and reveal a hidden panel in the shaft.\n";
        auto panel = std::dynamic_pointer_cast<Container>(player->getCurrentRoom()->getItem("hidden panel"));
        if (panel) panel->unlock();
        return;
    }

    // Special case: magnet on hidden panel
    if (itemName == "magnet") {
        auto panel = std::dynamic_pointer_cast<Container>(player->getCurrentRoom()->getItem("hidden panel"));
        if (panel && panel->isOpened()) {
            auto usb = panel->takeItem("usb drive");
            if (usb) {
                player->addItem(usb);
                std::cout << "You retrieve a usb drive using the magnet.\n";
            } else {
                std::cout << "There’s nothing to retrieve.\n";
            }
        } else {
            std::cout << "The hidden panel isn’t open.\n";
        }
        return;
    }

    // Try unlocking passage with this item
    for (const auto& [_, passage] : player->getCurrentRoom()->getAllPassages()) {
        if (passage->isLocked() && makeLowercase(passage->getRequiredItemName()) == itemName) {
            UnlockPassageCommand unlock(passage.get());
            unlock.execute();
            return;
        }
    }

    // Use by item type
    if (auto container = std::dynamic_pointer_cast<Container>(item)) {
        container->open();
        container->listContents();
    } else if (auto readable = std::dynamic_pointer_cast<ReadableItem>(item)) {
        std::cout << "Try using the 'read' command instead.\n";
    } else if (auto interactable = std::dynamic_pointer_cast<InteractableItem>(item)) {
        interactable->interact();
    } else if (item) {
        item->use();
    } else {
        std::cout << "You can't use that.\n";
    }
}

// Reads readable items
void ZOOrkEngine::handleReadCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Read what?\n";
        return;
    }

    std::string itemName = makeLowercase(arguments[0]);
    std::shared_ptr<Item> item;

    for (const auto& inv : player->getInventory()) {
        if (makeLowercase(inv->getName()) == itemName) {
            item = inv;
            break;
        }
    }
    if (!item) item = player->getCurrentRoom()->getItem(itemName);

    auto readable = std::dynamic_pointer_cast<ReadableItem>(item);
    if (readable) readable->use();
    else std::cout << "You can't read that.\n";
}

// Wears a wearable item
void ZOOrkEngine::handleWearCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Wear what?\n";
        return;
    }

    std::string itemName = makeLowercase(arguments[0]);
    for (const auto& item : player->getInventory()) {
        if (makeLowercase(item->getName()) == itemName) {
            player->wearItem(item);
            return;
        }
    }

    std::cout << "You don't have \"" << itemName << "\" in your inventory.\n";
}

// Removes worn item
void ZOOrkEngine::handleRemoveCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Remove what?\n";
        return;
    }

    player->removeWornItem(makeLowercase(arguments[0]));
}

// Combines items if matching combination exists
void ZOOrkEngine::handleCombineCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Usage: combine <item1> [with <item2> ...]\n";
        return;
    }

    std::set<std::string> itemNames;
    for (const auto& word : arguments)
        if (word != "with") itemNames.insert(makeLowercase(word));

    std::vector<std::shared_ptr<Item>> itemsToCombine;
    for (const auto& name : itemNames) {
        bool found = false;
        for (const auto& item : player->getInventory()) {
            if (makeLowercase(item->getName()) == name) {
                itemsToCombine.push_back(item);
                found = true;
                break;
            }
        }
        if (!found) {
            std::cout << "You don't have item: " << name << "\n";
            return;
        }
    }

    auto it = combinationResults.find(itemNames);
    if (it != combinationResults.end()) {
        for (const auto& item : itemsToCombine)
            player->dropItem(item->getName());

        player->addItem(it->second);
        std::cout << "You combine the items to create " << it->second->getName() << ".\n";
    } else {
        std::cout << "These items can't be combined.\n";
    }
}

// Puts item into an opened container
void ZOOrkEngine::handlePutCommand(std::vector<std::string> arguments) {
    if (arguments.size() < 3 || arguments[1] != "in") {
        std::cout << "Usage: put <item> in <container>\n";
        return;
    }

    std::string itemName = makeLowercase(arguments[0]);
    std::string containerName = makeLowercase(arguments[2]);

    auto container = std::dynamic_pointer_cast<Container>(player->getCurrentRoom()->getItem(containerName));
    if (!container || !container->isOpened()) {
        std::cout << "The " << containerName << " is not open or not a container.\n";
        return;
    }

    auto item = player->dropItem(itemName);
    if (item) {
        container->addItem(item);
        std::cout << "You put the " << item->getName() << " in the " << container->getName() << ".\n";
    } else {
        std::cout << "You don't have that item.\n";
    }
}

// Opens a container item
void ZOOrkEngine::handleOpenCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Open what?\n";
        return;
    }

    std::string itemName = makeLowercase(arguments[0]);
    std::shared_ptr<Item> item;

    for (const auto& inv : player->getInventory())
        if (makeLowercase(inv->getName()) == itemName)
            item = inv;

    if (!item) item = player->getCurrentRoom()->getItem(itemName);

    auto container = std::dynamic_pointer_cast<Container>(item);
    if (!container) {
        std::cout << "You can't open that.\n";
        return;
    }

    container->open();
    container->listContents();
}

// Ends the game
void ZOOrkEngine::handleQuitCommand(std::vector<std::string>) {
    std::cout << "Are you sure you want to QUIT?\n> ";
    std::string input;
    std::cin >> input;
    if (makeLowercase(input) == "y" || makeLowercase(input) == "yes")
        gameOver = true;
}

// Tokenizes input string into lowercase words
std::vector<std::string> ZOOrkEngine::tokenizeString(const std::string& input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string token;
    while (std::getline(ss, token, ' '))
        if (!token.empty())
            tokens.push_back(makeLowercase(token));
    return tokens;
}

// Utility: Converts string to lowercase
std::string ZOOrkEngine::makeLowercase(std::string input) {
    std::transform(input.begin(), input.end(), input.begin(), ::tolower);
    return input;
}
