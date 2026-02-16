#ifndef ZOORK_ITEM_H
#define ZOORK_ITEM_H

#include "GameObject.h"
#include "Command.h"
#include <memory>
#include <string>

// Represents an item in the game world. May or may not be takable, and may have a use action.
class Item : public GameObject {
public:
    // Creates a basic takable item with no custom use command
    Item(const std::string& name, const std::string& description);

    // Creates a takable item with a specific use command
    Item(const std::string& name, const std::string& description, std::shared_ptr<Command> cmd);

    // Creates an item with takability flag and no use command
    Item(const std::string& name, const std::string& description, bool isTakable);

    // Creates an item with both use command and takability setting
    Item(const std::string& name, const std::string& description, std::shared_ptr<Command> cmd, bool isTakable);

    // Executes the use command (can be overridden by derived classes)
    virtual void use();

    // Sets or updates the item's use command
    void setUseCommand(std::shared_ptr<Command>);

    // Returns true if the item is takable by the player
    bool isTakable() const;

protected:
    std::shared_ptr<Command> useCommand; // Command executed when the item is used
    bool takable = true;                 // True if the item can be taken by the player
};

#endif // ZOORK_ITEM_H
