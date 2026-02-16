#ifndef ZOORK_PLAYER_H
#define ZOORK_PLAYER_H

#include "Character.h"
#include "Location.h"
#include "NullRoom.h"
#include "Item.h"
#include <vector>
#include <memory>

class Player : public Character {
public:
    // Singleton instance getter
    static Player* instance() {
        if (!playerInstance) {
            playerInstance = new Player();
        }
        return Player::playerInstance;
    }

    // Room navigation
    void setCurrentRoom(Room*);
    Room* getCurrentRoom() const;

    // Inventory functionality
    void addItem(std::shared_ptr<Item>);
    std::shared_ptr<Item> dropItem(const std::string&);
    std::vector<std::shared_ptr<Item>> getInventory() const;

    // Wearable item functionality
    void wearItem(std::shared_ptr<Item>);
    void removeWornItem(const std::string&);
    bool isWearing(const std::string&) const;
    std::vector<std::shared_ptr<Item>> getWornItems() const;

    // Disable copy constructor and assignment
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

private:
    static Player* playerInstance;
    Room* currentRoom;

    std::vector<std::shared_ptr<Item>> inventory;   // Items player is carrying
    std::vector<std::shared_ptr<Item>> wornItems;   // Items currently worn

    // Private constructor for singleton
    Player()
        : Character("You", "You are a person, alike in dignity to any other, but uniquely you."),
          currentRoom(new NullRoom()) {}
};

#endif // ZOORK_PLAYER_H
