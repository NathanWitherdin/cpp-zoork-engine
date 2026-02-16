#include "ReadableItem.h"
#include <iostream>

// Constructor initializes the item with displayable content
ReadableItem::ReadableItem(const std::string& name, const std::string& description, const std::string& content)
    : Item(name, description), content(content) {}

// Displays the readable content when used
void ReadableItem::use() {
    std::cout << "\n--- " << getName() << " ---\n";
    std::cout << content << "\n";
}
