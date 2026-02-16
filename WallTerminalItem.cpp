#include "WallTerminalItem.h"

// Constructor initializes the terminal with name and description
WallTerminalItem::WallTerminalItem(const std::string& name, const std::string& description)
    : InteractableItem(name, description) {}

// Displays the locker code when interacted with
void WallTerminalItem::interact() {
    std::cout << "You access the wall terminal. It displays a note: 'Locker code is 0420'.\n";
}
