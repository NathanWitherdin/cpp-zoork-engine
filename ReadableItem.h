#ifndef ZOORK_READABLEITEM_H
#define ZOORK_READABLEITEM_H

#include "Item.h"
#include <string>

// Represents an item that displays text when used (e.g., logs, notes)
class ReadableItem : public Item {
public:
    // Constructor sets item name, description, and readable content
    ReadableItem(const std::string& name, const std::string& description, const std::string& content);

    // Displays the content when used
    void use() override;

private:
    std::string content;  // The text shown when this item is used
};

#endif //ZOORK_READABLEITEM_H
