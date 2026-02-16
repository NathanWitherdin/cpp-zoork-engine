#ifndef ZOORK_ZOORKENGINE_H
#define ZOORK_ZOORKENGINE_H

#include "Player.h"
#include "Location.h"
#include "Passage.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <set>
#include <map>

// === ZOOrkEngine handles the main game loop and command execution ===
class ZOOrkEngine {
public:
    // Initialize engine with starting room
    explicit ZOOrkEngine(std::shared_ptr<Room> start);

    // Main game loop – reads and processes player input
    void run();

private:
    bool gameOver = false;         // Game loop control
    Player* player;                // Pointer to singleton player instance

    // ===== Command Handlers =====

    // Moves player in a direction
    void handleGoCommand(std::vector<std::string>);
    // Describes room or specific object
    void handleLookCommand(std::vector<std::string>);
    // Takes item from room or container
    void handleTakeCommand(std::vector<std::string>);
    // Drops item into current room
    void handleDropCommand(std::vector<std::string>);
    // Ends the game
    void handleQuitCommand(std::vector<std::string>);
    // Lists inventory contents
    void handleInventoryCommand(std::vector<std::string>);
    // Uses an item (with context-specific logic)
    void handleUseCommand(std::vector<std::string>);
    // Wears wearable item
    void handleWearCommand(std::vector<std::string>);
    // Removes worn item
    void handleRemoveCommand(std::vector<std::string>);
    // Combines items if valid recipe exists
    void handleCombineCommand(std::vector<std::string>);
    // Puts item into an open container
    void handlePutCommand(std::vector<std::string>);
    // Reads readable item
    void handleReadCommand(std::vector<std::string>);
    // Opens containers
    void handleOpenCommand(std::vector<std::string>);

    // ===== Helpers =====

    // Splits user input into lowercase command tokens
    static std::vector<std::string> tokenizeString(const std::string&);
    // Converts string to lowercase
    static std::string makeLowercase(std::string);
};

// === Global item combination results registry ===
extern std::map<std::set<std::string>, std::shared_ptr<Item>> combinationResults;

#endif // ZOORK_ZOORKENGINE_H
