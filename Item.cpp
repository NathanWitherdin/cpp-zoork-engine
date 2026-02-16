#include "Item.h"
#include <utility>
#include <memory>
#include "NullCommand.h"

// Constructor: creates a takable item with a default null use command
Item::Item(const std::string &n, const std::string &d)
    : GameObject(n, d),
      takable(true),
      useCommand(std::make_shared<NullCommand>()) {}

// Constructor: takable item with a custom use command
Item::Item(const std::string &n, const std::string &d, std::shared_ptr<Command> c)
    : GameObject(n, d),
      takable(true),
      useCommand(std::move(c)) {}

// Constructor: sets whether the item is takable; uses a default null command
Item::Item(const std::string &n, const std::string &d, bool isTakable)
    : GameObject(n, d),
      takable(isTakable),
      useCommand(std::make_shared<NullCommand>()) {}

// Constructor: sets both takability and custom use command
Item::Item(const std::string &n, const std::string &d, std::shared_ptr<Command> c, bool isTakable)
    : GameObject(n, d),
      takable(isTakable),
      useCommand(std::move(c)) {}

// Executes the item's use command
void Item::use() {
    useCommand->execute();
}

// Sets the command that will be executed when the item is used
void Item::setUseCommand(std::shared_ptr<Command> c) {
    useCommand = c;
}

// Returns true if the item is takable by the player
bool Item::isTakable() const {
    return takable;
}
