#ifndef ZOORK_UNLOCKPASSAGECOMMAND_H
#define ZOORK_UNLOCKPASSAGECOMMAND_H

#include "Command.h"

// Command that attempts to unlock a Passage if the player has the required item
class UnlockPassageCommand : public Command {
public:
    // Constructor takes the target GameObject, expected to be a Passage
    explicit UnlockPassageCommand(GameObject* g);

    // Executes the unlock logic, checking the player's inventory for required item
    void execute() override;
};

#endif // ZOORK_UNLOCKPASSAGECOMMAND_H
