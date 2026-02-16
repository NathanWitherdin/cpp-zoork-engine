#include "Player.h"

Player* Player::playerInstance = nullptr;

// Set the player's current room
void Player::setCurrentRoom(Room* room) {
    currentRoom = room;
}

// Get the player's current room
Room* Player::getCurrentRoom() const {
    return currentRoom;
}

// Add an item to the player's inventory
void Player::addItem(std::shared_ptr<Item> item) {
    inventory.push_back(item);
}

// Remove and return an item from the inventory by name
std::shared_ptr<Item> Player::dropItem(const std::string& itemName) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if ((*it)->getName() == itemName) {
            std::shared_ptr<Item> item = *it;
            inventory.erase(it);
            return item;
        }
    }
    return nullptr;
}

// Return a copy of the player's inventory
std::vector<std::shared_ptr<Item>> Player::getInventory() const {
    return inventory;
}

// ===== Wearable Item Support =====

// Wear a new item if it's not already worn
void Player::wearItem(std::shared_ptr<Item> item) {
    for (const auto& worn : wornItems) {
        if (worn->getName() == item->getName()) {
            std::cout << "You are already wearing the " << item->getName() << ".\n";
            return;
        }
    }
    wornItems.push_back(item);
    std::cout << "You are now wearing the " << item->getName() << ".\n";
}

// Remove a worn item by name
void Player::removeWornItem(const std::string& itemName) {
    for (auto it = wornItems.begin(); it != wornItems.end(); ++it) {
        if ((*it)->getName() == itemName) {
            wornItems.erase(it);
            std::cout << "You removed the " << itemName << ".\n";
            return;
        }
    }
    std::cout << "You are not wearing a " << itemName << ".\n";
}

// Check if the player is wearing a specific item
bool Player::isWearing(const std::string& itemName) const {
    for (const auto& item : wornItems) {
        if (item->getName() == itemName) {
            return true;
        }
    }
    return false;
}

// Return a copy of worn items
std::vector<std::shared_ptr<Item>> Player::getWornItems() const {
    return wornItems;
}
