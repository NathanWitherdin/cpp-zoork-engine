//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_PASSAGEDEFAULTENTERCOMMAND_H
#define ZOORK_PASSAGEDEFAULTENTERCOMMAND_H

#include "Command.h"

// Default command for entering a passage.
// Checks for locks and moves the player to the connected room.
class PassageDefaultEnterCommand : public Command {
public:
    // Constructor associates this command with a specific game object (a passage)
    explicit PassageDefaultEnterCommand(GameObject* g) : Command(g) {}

    // Executes the passage-entering logic
    void execute() override;
};

#endif // ZOORK_PASSAGEDEFAULTENTERCOMMAND_H
