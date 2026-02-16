#ifndef PANELITEM_H
#define PANELITEM_H

#include "InteractableItem.h"
#include "Room.h"
#include "Passage.h"
#include <string>
#include <memory>

// Represents the control panel in the elevator allowing players to select destination floors
class PanelItem : public InteractableItem {
public:
    // Constructor that takes elevator floor destinations and a locked passage (e.g., to Life Support)
    PanelItem(const std::string& name, const std::string& description,
              Room* f0, Room* f1, Room* f2, Room* f3, Room* f4,
              std::shared_ptr<Passage> lifePassage);

    // Called when player uses the panel
    void use() override;

    // Triggers the same behavior as use()
    void interact() override;

private:
    // Destination rooms representing floors
    Room* floor0;  // Airlock
    Room* floor1;  // Life Support
    Room* floor2;  // Bridge
    Room* floor3;  // Medical Bay
    Room* floor4;  // Crew Quarters

    // Specific passage that may require unlocking before moving to Life Support
    std::shared_ptr<Passage> passage1;
};

#endif // PANELITEM_H
