#ifndef ZOORK_CONTAINER_H
#define ZOORK_CONTAINER_H

#include "Item.h"
#include <vector>
#include <memory>

// A container item that can hold other items.
// Can be locked/unlocked and opened/closed.
class Container : public Item {
private:
    std::vector<std::shared_ptr<Item>> contents; // Items inside the container
    bool isOpen;     // True if the container is open
    bool isLocked;   // True if the container is locked

public:
    // Constructor: creates a container with a name, description, and lock status
    Container(const std::string& name, const std::string& description, bool locked = false);

    // Opens the container if it is not locked
    void open();

    // Unlocks the container
    void unlock();

    // Returns true if the container is locked
    bool isLockedFunc() const;

    // Returns true if the container is open
    bool isOpened() const;

    // Adds an item to the container
    void addItem(std::shared_ptr<Item> item);

    // Removes and returns an item by name, if found
    std::shared_ptr<Item> takeItem(const std::string& itemName);

    // Lists all contents if the container is open
    void listContents() const;

    // Returns a reference to the contents vector
    std::vector<std::shared_ptr<Item>>& getContents();
};

#endif // ZOORK_CONTAINER_H
