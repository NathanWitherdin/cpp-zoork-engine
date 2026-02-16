#include "Passage.h"
#include "PassageDefaultEnterCommand.h"
#include <utility>
#include <memory>

// Returns the opposite direction for a given cardinal or relative direction
std::string Passage::oppositeDirection(const std::string &s) {
    if (s == "north") return "south";
    else if (s == "south") return "north";
    else if (s == "east") return "west";
    else if (s == "west") return "east";
    else if (s == "up") return "down";
    else if (s == "down") return "up";
    else if (s == "in") return "out";
    else if (s == "out") return "in";
    else return "unknown_direction";
}

// Creates a basic passage between two rooms and optionally creates a reverse connection
std::shared_ptr<Passage> Passage::createBasicPassage(Room* from, Room* to,
                                                     const std::string &direction, bool bidirectional) {
    std::string passageName = from->getName() + "_to_" + to->getName();
    auto temp1 = std::make_shared<Passage>(passageName, "A totally normal passageway.", from, to);
    temp1->setEnterCommand(std::make_shared<PassageDefaultEnterCommand>(temp1.get()));
    from->addPassage(direction, temp1);

    if (bidirectional) {
        std::string passageName2 = to->getName() + "_to_" + from->getName();
        auto temp2 = std::make_shared<Passage>(passageName2, "A totally normal passageway.", to, from);
        temp2->setEnterCommand(std::make_shared<PassageDefaultEnterCommand>(temp2.get()));
        to->addPassage(oppositeDirection(direction), temp2);
    }

    return temp1;
}

// Constructor with default enter command
Passage::Passage(const std::string &n, const std::string &d, Room* from, Room* to)
        : Location(n, d), fromRoom(from), toRoom(to) {
    setEnterCommand(std::make_shared<PassageDefaultEnterCommand>(this));
}

// Constructor with a custom enter command
Passage::Passage(const std::string &n, const std::string &d, std::shared_ptr<Command> c, Room* from, Room* to)
        : Location(n, d, std::move(c)), fromRoom(from), toRoom(to) {}

// Set the origin room for this passage
void Passage::setFrom(Room* r) {
    fromRoom = r;
}

// Get the origin room
Room* Passage::getFrom() const {
    return fromRoom;
}

// Set the destination room
void Passage::setTo(Room* r) {
    toRoom = r;
}

// Get the destination room
Room* Passage::getTo() const {
    return toRoom;
}

// Locks the passage with a required item to unlock it
void Passage::lock(const std::string& itemName) {
    locked = true;
    requiredItemName = itemName;
}

// Unlocks the passage
void Passage::unlock() {
    locked = false;
    requiredItemName.clear();
}

// Returns whether the passage is currently locked
bool Passage::isLocked() const {
    return locked;
}

// Returns the name of the item required to unlock the passage
std::string Passage::getRequiredItemName() const {
    return requiredItemName;
}
