#ifndef KEYCARDPROGRAMMERITEM_H
#define KEYCARDPROGRAMMERITEM_H

#include "InteractableItem.h"
#include "Player.h"

// Represents a terminal that can program a blank keycard into a programmed keycard
class KeycardProgrammerItem : public InteractableItem {
public:
    // Constructor initializes the terminal with a name and description
    KeycardProgrammerItem(const std::string& name, const std::string& description)
        : InteractableItem(name, description) {}

    // Handles interaction logic (programming the keycard)
    void interact() override;
};

#endif // KEYCARDPROGRAMMERITEM_H
