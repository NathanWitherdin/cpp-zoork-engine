//
// Created by Richard Skarbez on 5/7/23.
//

#include "NullPassage.h"
#include "Room.h"

#include <utility>
#include <memory>

// Constructor with default enter command setup
Room::Room(const std::string &n, const std::string &d) : Location(n, d) {
    enterCommand = std::make_shared<RoomDefaultEnterCommand>(this);
}

// Constructor that allows a custom enter command
Room::Room(const std::string &n, const std::string &d, std::shared_ptr<Command> c)
    : Location(n, d, std::move(c)) {}

// Adds a directional passage to the room
void Room::addPassage(const std::string &direction, std::shared_ptr<Passage> p) {
    passageMap[direction] = std::move(p);
}

// Removes a passage in the given direction
void Room::removePassage(const std::string &direction) {
    if (passageMap.contains(direction)) {
        passageMap.erase(direction);
    }
}

// Retrieves a passage in a given direction, or notifies if invalid
std::shared_ptr<Passage> Room::getPassage(const std::string &direction) {
    if (passageMap.contains(direction)) {
        return passageMap[direction];
    } else {
        std::cout << "It is impossible to go " << direction << "!\n";
        return nullptr;
    }
}

// Returns a copy of all items currently in the room
std::vector<std::shared_ptr<Item>> Room::getItems() const {
    return items;
}

// Adds an item to the room
void Room::addItem(std::shared_ptr<Item> item) {
    items.push_back(item);
}

// Returns a pointer to the item if it exists in the room
std::shared_ptr<Item> Room::getItem(const std::string &itemName) {
    for (const std::shared_ptr<Item>& item : items) {
        if (item->getName() == itemName) {
            return item;
        }
    }
    return nullptr;
}

// Removes and returns the item from the room by name
std::shared_ptr<Item> Room::takeItem(const std::string &itemName) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if ((*it)->getName() == itemName) {
            std::shared_ptr<Item> foundItem = *it;
            items.erase(it);
            return foundItem;
        }
    }
    return nullptr;
}

// Replaces all items in the room with a new list
void Room::setItems(const std::vector<std::shared_ptr<Item>> &newItems) {
    items = newItems;
}

// Provides access to the map of all passages from the room
const std::map<std::string, std::shared_ptr<Passage>>& Room::getAllPassages() const {
    return passageMap;
}
