#include "NullPassage.h"
#include "RoomDefaultEnterCommand.h"

NullPassage::NullPassage(Room* from)
    : Passage("null", "Time is a flat circle.", from, from) {
    setEnterCommand(std::make_shared<RoomDefaultEnterCommand>(from));
}
