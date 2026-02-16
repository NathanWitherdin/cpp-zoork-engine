#include "Container.h"
#include <iostream>
#include <algorithm>

// Constructor initializes container state and marks it as not takable
Container::Container(const std::string& name, const std::string& description, bool locked)
    : Item(name, description, false), isOpen(false), isLocked(locked) {}

// Attempts to open the container. Only succeeds if it is unlocked.
void Container::open() {
    if (isLocked) {
        std::cout << "The " << getName() << " is locked.\n";
        return;
    }

    isOpen = true;
    std::cout << "You open the " << getName() << ".\n";
}

// Unlocks the container so it can be opened
void Container::unlock() {
    isLocked = false;
}

// Returns true if the container is locked
bool Container::isLockedFunc() const {
    return isLocked;
}

// Returns true if the container has been opened
bool Container::isOpened() const {
    return isOpen;
}

// Adds an item to the container’s internal inventory
void Container::addItem(std::shared_ptr<Item> item) {
    contents.push_back(item);
}

// Removes and returns an item from the container by name
std::shared_ptr<Item> Container::takeItem(const std::string& itemName) {
    auto it = std::find_if(contents.begin(), contents.end(),
        [&](std::shared_ptr<Item> item) {
            return item->getName() == itemName;
        });

    if (it != contents.end()) {
        std::shared_ptr<Item> item = *it;
        contents.erase(it);
        return item;
    }
    return nullptr;
}

// Displays a list of items in the container, if it's open
void Container::listContents() const {
    if (!isOpen) {
        std::cout << "The " << getName() << " is closed.\n";
        return;
    }

    if (contents.empty()) {
        std::cout << "The " << getName() << " is empty.\n";
    } else {
        std::cout << "Inside the " << getName() << " you see:\n";
        for (const auto& item : contents) {
            std::cout << "- " << item->getName() << ": " << item->getDescription() << "\n";
        }
    }
}

// Provides access to the list of items stored in the container
std::vector<std::shared_ptr<Item>>& Container::getContents() {
    return contents;
}
