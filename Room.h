//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_ROOM_H
#define ZOORK_ROOM_H

#include "Character.h"
#include "RoomDefaultEnterCommand.h"
#include "Item.h"
#include "Location.h"
#include <map>
#include <memory>

class Passage;

class Room : public Location {
public:
    // Constructors for Room with optional custom enter command
    Room(const std::string& name, const std::string& description);
    Room(const std::string& name, const std::string& description, std::shared_ptr<Command> enterCmd);

    // Item management
    std::vector<std::shared_ptr<Item>> getItems() const;
    void addItem(std::shared_ptr<Item> item);
    std::shared_ptr<Item> getItem(const std::string& itemName);
    std::shared_ptr<Item> takeItem(const std::string& itemName);
    void setItems(const std::vector<std::shared_ptr<Item>>& newItems);

    // Passage management
    void addPassage(const std::string& direction, std::shared_ptr<Passage> passage);
    void removePassage(const std::string& direction);
    std::shared_ptr<Passage> getPassage(const std::string& direction);

    // Returns all passages from this room
    const std::map<std::string, std::shared_ptr<Passage>>& getAllPassages() const;

protected:
    std::vector<std::shared_ptr<Item>> items; // Items present in the room
    std::map<std::string, std::shared_ptr<Passage>> passageMap; // Direction to passage mapping
};

#endif // ZOORK_ROOM_H
