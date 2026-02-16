#ifndef ZOORK_PASSAGE_H
#define ZOORK_PASSAGE_H

#include "NullRoom.h"
#include "Room.h"
#include <iostream>
#include <memory>

// A Passage connects two Rooms and may be locked or unlocked.
// It acts as a directional link the player can move through.
class Passage : public Location {
public:
    // Creates a one-way or two-way Passage between two rooms
    static std::shared_ptr<Passage> createBasicPassage(Room* from, Room* to, const std::string& direction, bool bidirectional);

    // Constructor: sets up a passage with default enter command
    Passage(const std::string& name, const std::string& description, Room* from, Room* to);

    // Constructor: sets up a passage with a custom enter command
    Passage(const std::string& name, const std::string& description, std::shared_ptr<Command> command, Room* from, Room* to);

    // Set and get the origin room
    void setFrom(Room* r);
    Room* getFrom() const;

    // Set and get the destination room
    void setTo(Room* r);

    // Allows override for special behavior in subclasses like NullPassage
    virtual Room* getTo() const;

    // Locking mechanism
    void lock(const std::string& itemName);   // Lock the passage with a required item
    void unlock();                            // Unlock the passage
    bool isLocked() const;                    // Check if it's locked
    std::string getRequiredItemName() const;  // Get item needed to unlock

protected:
    // Helper to compute reverse direction string (e.g., north ↔ south)
    static std::string oppositeDirection(const std::string&);

    Room* fromRoom;  // The room this passage leads *from*
    Room* toRoom;    // The room this passage leads *to*

private:
    bool locked = false;             // Is the passage currently locked?
    std::string requiredItemName;   // Name of item required to unlock it
};

#endif //ZOORK_PASSAGE_H
