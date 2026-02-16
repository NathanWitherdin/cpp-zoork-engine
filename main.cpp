#include <memory>
#include <map>
#include <set>

// Include core game components and custom items
#include "Room.h"
#include "Passage.h"
#include "ZOOrkEngine.h"
#include "PanelItem.h"
#include "ReadableItem.h"
#include "WearableItem.h"
#include "Container.h"
#include "KeycardProgrammerItem.h"
#include "WallTerminalItem.h"
#include "CargoManifestItem.h"


// Global map to define item combinations and their resulting crafted items
std::map<std::set<std::string>, std::shared_ptr<Item>> combinationResults;

int main() {
    // === Room Setup ===
    // Define all rooms in the station with detailed descriptions
    std::shared_ptr<Room> dockingBay = std::make_shared<Room>("dockingBay", R"(You are in the Docking Bay.
Crates of sealed equipment are stacked neatly, awaiting inspection.
A flickering manifest terminal hums quietly beside emergency suits and tethered nets.
This is the entry point for your investigation into the station's silence.)");

    std::shared_ptr<Room> airLock = std::make_shared<Room>("airLock", R"(You are in the Air Lock.
Yellow lights pulse gently in standby mode.
A fogged helmet rests on a rack beside a faintly glowing flashlight.
The floor is marked by heavy bootprints, both entering and exiting the bay.)");

    std::shared_ptr<Room> lifeSupport = std::make_shared<Room>("lifeSupport", R"(You are in the Life Support room.
Oxygen regulation units thrum steadily along the walls.
A toolkit sits beneath a display panel flashing low-pressure anomalies.
Wires spill from an open hatch like mechanical veins.)");

    std::shared_ptr<Room> reactorRoom = std::make_shared<Room>("reactorRoom", R"(You are in the Reactor Room and Garbage Furnace.
The heat is stifling; the furnace dormant, but the reactor core pulses with low power.
Scorch marks surround a burnt console, and a pair of gloves lie forgotten nearby.
Two access hatches are ajar on the northern wall.)");

    std::shared_ptr<Room> bridge = std::make_shared<Room>("bridge", R"(You are on the Bridge.
The captain’s chair lies toppled amidst a mess of hanging wires.
A cracked display replays a garbled message: "...evacuation...interrupted..."
Navigation charts are scattered across the deck.)");

    std::shared_ptr<Room> security = std::make_shared<Room>("security", R"(You are in the Security and Surveillance room.
Only static plays on the remaining operational monitor.
A keycard glows inside a terminal slot.
Drawers and cabinets have been hastily rifled through.)");

    std::shared_ptr<Room> medicalBay = std::make_shared<Room>("medicalBay", R"(You are in the Medical Bay.
The operating cot is stained and lit by a sputtering ceiling light.
Surgical tools and medkits sit scattered around a waiting biometric scanner.
It feels like someone left in the middle of treatment.)");

    std::shared_ptr<Room> laboratory = std::make_shared<Room>("laboratory", R"(You are in the Laboratory.
Glass beakers are shattered, and thick residue coats the counters.
A microscope lies broken beside a half-loaded data tablet.
An acrid chemical smell lingers ominously.)");

    std::shared_ptr<Room> hydroponics = std::make_shared<Room>("hydroponics", R"(You are in the Hydroponics Lab.
Overgrown plants strangle the hydroponic systems.
A broken light flickers overhead while the irrigation tanks sputter.
A moldy journal sits atop a rust-stained stool.)");

    std::shared_ptr<Room> crewQuarters = std::make_shared<Room>("crewQuarters", R"(You are in the Crew Quarters.
Bunks are disheveled and personal belongings untouched.
The wall terminal reads: "2 crew logged in. 0 logged out."
A locker door creaks open, half-packed uniforms inside.)");

    std::shared_ptr<Room> messHall = std::make_shared<Room>("messHall", R"(You are in the Mess Hall and Recreation area.
Abandoned meal trays and tipped-over mugs litter the tables.
A deck of cards is scattered beneath a flickering overhead lamp.
Something made the crew leave in a hurry.)");

    std::shared_ptr<Room> elevator = std::make_shared<Room>("elevator", R"(You are inside the central Elevator shaft.
The console flickers, awaiting destination input.
Safety rails are intact, but a ceiling panel dangles open.
Faint movement can be heard behind the wall.)");

    std::shared_ptr<Room> hiddenShaft = std::make_shared<Room>("hiddenShaft", R"(You are in a Hidden Maintenance Shaft.
It is pitch black—without a light source, you can't see a thing.
The air feels tight, and every movement echoes oddly around you.
A sense of unease hangs in the cramped silence.)");

    std::shared_ptr<Room> trashChute = std::make_shared<Room>("trashChute", R"(You are in the Trash Chute.
Metal walls echo each sound tenfold.
A foul chemical odor clings to the air.
A service panel has been recently forced open and disturbed cloth scraps swirl.)");




    // === Passage Setup ===
    // Create passages between rooms with optional locking or one-way configurations

std::shared_ptr<Passage> p_airlock_north = Passage::createBasicPassage(airLock.get(), elevator.get(), "north", true);
std::shared_ptr<Passage> p_airlock_south = Passage::createBasicPassage(airLock.get(), dockingBay.get(), "south", false);
std::shared_ptr<Passage> p_docking_north = Passage::createBasicPassage(dockingBay.get(), airLock.get(), "north", false);

std::shared_ptr<Passage> p_elevator_life = Passage::createBasicPassage(elevator.get(), lifeSupport.get(), "east", true);
std::shared_ptr<Passage> p_life_reactor = Passage::createBasicPassage(lifeSupport.get(), reactorRoom.get(), "east", true);
std::shared_ptr<Passage> p_reactor_shaft = Passage::createBasicPassage(reactorRoom.get(), hiddenShaft.get(), "north", true);
std::shared_ptr<Passage> p_reactor_trash = Passage::createBasicPassage(reactorRoom.get(), trashChute.get(), "north", true);

std::shared_ptr<Passage> p_elevator_bridge = Passage::createBasicPassage(elevator.get(), bridge.get(), "east", true);
std::shared_ptr<Passage> p_bridge_security = Passage::createBasicPassage(bridge.get(), security.get(), "east", false);
std::shared_ptr<Passage> p_security_bridge = Passage::createBasicPassage(security.get(), bridge.get(), "north", false);
std::shared_ptr<Passage> p_security_shaft = Passage::createBasicPassage(security.get(), hiddenShaft.get(), "east", true);

std::shared_ptr<Passage> p_elevator_medical = Passage::createBasicPassage(elevator.get(), medicalBay.get(), "east", true);
std::shared_ptr<Passage> p_medical_lab = Passage::createBasicPassage(medicalBay.get(), laboratory.get(), "north", true);
std::shared_ptr<Passage> p_lab_hydroponics = Passage::createBasicPassage(laboratory.get(), hydroponics.get(), "east", true);
std::shared_ptr<Passage> p_hydroponics_shaft = Passage::createBasicPassage(hydroponics.get(), hiddenShaft.get(), "east", true);
std::shared_ptr<Passage> p_hydroponics_trash = Passage::createBasicPassage(hydroponics.get(), trashChute.get(), "north", true);

std::shared_ptr<Passage> p_elevator_quarters = Passage::createBasicPassage(elevator.get(), crewQuarters.get(), "east", true);
std::shared_ptr<Passage> p_quarters_mess = Passage::createBasicPassage(crewQuarters.get(), messHall.get(), "east", false);
std::shared_ptr<Passage> p_mess_quarters = Passage::createBasicPassage(messHall.get(), crewQuarters.get(), "north", false);
std::shared_ptr<Passage> p_mess_trash = Passage::createBasicPassage(messHall.get(), trashChute.get(), "east", true);

    // === Passage Locks ===
    // Lock specific passages requiring items or conditions to unlock
p_airlock_south->lock("space access kit");
p_elevator_life->lock("special keycard");
p_reactor_shaft->lock("crowbar");
p_security_shaft->lock("screwdriver");
p_hydroponics_shaft->lock("screwdriver");
p_hydroponics_trash->lock("passcode");
p_mess_trash->lock("pry bar");

    // === Standard Items ===
    // Add takable, functional items to the game world
std::shared_ptr<Item> flashlight = std::make_shared<Item>(
    "flashlight",
    "Used to illuminate dark areas like the hidden maintenance shaft."
);



std::shared_ptr<Item> toolkit = std::make_shared<Item>(
    "diagnostic toolkit",
    "Used to repair or diagnose life support systems."
);

std::shared_ptr<Item> keycard = std::make_shared<Item>(
    "keycard",
    "Used to unlock secure doors."
);

    std::shared_ptr<Item> blankKeycard = std::make_shared<Item>(
        "blank keycard",
        "An unprogrammed keycard. Needs to be used at a terminal."
    );

    std::shared_ptr<Item> battery = std::make_shared<Item>(
        "battery",
        "A small power cell used to fix devices like flashlights."
    );

    std::shared_ptr<Item> brokenFlashlight = std::make_shared<Item>(
        "broken flashlight",
        "A damaged flashlight. Needs repair before it can be used."
    );

    std::shared_ptr<Item> screwdriver = std::make_shared<Item>(
        "screwdriver",
        "Can open access panels and unscrew components."
    );



std::shared_ptr<Item> medkit = std::make_shared<Item>(
    "medkit",
    "Used to heal the player."
);

std::shared_ptr<Item> tablet = std::make_shared<Item>(
    "data tablet",
    "Contains experimental logs and data."
);

std::shared_ptr<Item> cards = std::make_shared<Item>(
    "deck of cards",
    "Flavor item; could hide a code or clue."
);

std::shared_ptr<Item> prybar = std::make_shared<Item>(
    "pry bar",
    "Used to force open panels or stuck doors."
);

std::shared_ptr<Item> charts = std::make_shared<Item>(
    "navigation charts",
    "May contain escape coordinates or passcodes."
);

std::shared_ptr<Item> wrench = std::make_shared<Item>(
    "wrench",
    "Used to open stuck hatches or repair machinery."
);

std::shared_ptr<Item> magnet = std::make_shared<Item>(
    "magnet",
    "Used to retrieve metallic objects (e.g., USB drive in hidden shaft)."
);

std::shared_ptr<Item> usbDrive = std::make_shared<Item>(
    "usb drive",
    "Contains critical data."
);

    // === Assign Items to Rooms ===
    // Populate rooms with items
airLock->addItem(flashlight);
    security->addItem(blankKeycard);
lifeSupport->addItem(toolkit);
security->addItem(keycard);
    laboratory->addItem(battery);
    messHall->addItem(brokenFlashlight);
    security->addItem(screwdriver);
medicalBay->addItem(medkit);
laboratory->addItem(tablet);
messHall->addItem(cards);
trashChute->addItem(prybar);
bridge->addItem(charts);

crewQuarters->addItem(magnet);


    // === Wearable Items ===
    // Items that provide special abilities or protection when worn
    std::shared_ptr<WearableItem> uniform = std::make_shared<WearableItem>(
        "uniform",
        "May grant access or be required for story events.",
        "access"
    );

    std::shared_ptr<WearableItem> pressureSuit = std::make_shared<WearableItem>(
        "pressure suit",
        "Required for vacuum or toxic areas.",
        "vacuum_protection"
    );

    std::shared_ptr<WearableItem> heatGloves = std::make_shared<WearableItem>(
        "heat-resistant gloves",
        "Protects from extreme heat.",
        "heat_protection"
    );

    std::shared_ptr<WearableItem> surgicalGloves = std::make_shared<WearableItem>(
        "surgical gloves",
        "Used with biometric scanner.",
        "biometric_access"
    );

    std::shared_ptr<WearableItem> helmetItem = std::make_shared<WearableItem>(
        "helmet",
        "Part of the pressure suit.",
        "vacuum_protection"
    );

    std::shared_ptr<WearableItem> oxygenTank = std::make_shared<WearableItem>(
        "oxygen tank",
        "Part of the pressure suit.",
        "breathing"
    );

    // === Assign Wearable Items ===

    crewQuarters->addItem(uniform);
    dockingBay->addItem(pressureSuit);
    reactorRoom->addItem(heatGloves);
    medicalBay->addItem(surgicalGloves);
    airLock->addItem(helmetItem);
    dockingBay->addItem(oxygenTank);

    // === Readable Items ===
    // Items that can be read to convey story or clues
    std::shared_ptr<ReadableItem> cargoManifest = std::make_shared<ReadableItem>(
        "cargo manifest",
        "Lists cargo contents.",
        "Docking Bay Terminal"
    );

    std::shared_ptr<ReadableItem> journal = std::make_shared<ReadableItem>(
        "journal",
        "Contains backstory and access hints.",
        "Hydroponics"
    );

    std::shared_ptr<ReadableItem> dataLog = std::make_shared<ReadableItem>(
        "data log",
        "Includes experimental notes.",
        "Laboratory Tablet"
    );

    std::shared_ptr<ReadableItem> crewMessage = std::make_shared<ReadableItem>(
        "crew message",
        "Gives locker access code.",
        "Crew Quarters Terminal"
    );

    std::shared_ptr<ReadableItem> maintenanceLog = std::make_shared<ReadableItem>(
        "maintenance log",
        "Hints at a hidden panel.",
        "Hidden Shaft Wall"
    );

    // === Assign Readable Items ===

    dockingBay->addItem(cargoManifest);
    hydroponics->addItem(journal);
    laboratory->addItem(dataLog);
    crewQuarters->addItem(crewMessage);
    hiddenShaft->addItem(maintenanceLog);

    // === Crafted Items ===
    // Items that result from combining specific components
    std::shared_ptr<Item> spaceKit = std::make_shared<Item>(
        "space access kit",
        "Allows access to vacuum zones."
    );

    std::shared_ptr<Item> repairedFlashlight = std::make_shared<Item>(
        "repaired flashlight",
        "Required to explore hidden shaft."
    );

    std::shared_ptr<Item> programmedKeycard = std::make_shared<Item>(
        "programmed keycard",
        "Used to open secure doors."
    );

    std::shared_ptr<Item> hackedAccess = std::make_shared<Item>(
        "hacked panel access",
        "Bypasses locked panel."
    );

    // === Define Valid Combinations ===
    // Map item combinations to resulting crafted items
    combinationResults[{ "pressure suit", "helmet", "oxygen tank" }] = spaceKit;
    combinationResults[{ "broken flashlight", "battery" }] = repairedFlashlight;
    combinationResults[{ "blank keycard", "security terminal" }] = programmedKeycard;
    combinationResults[{ "screwdriver", "panel" }] = hackedAccess;

    // === Containers ===
    // Storage objects that can hold other items
    std::shared_ptr<Container> crate = std::make_shared<Container>(
        "crate",
        "Open container with tools.",
        false
    );

    std::shared_ptr<Container> toolbox = std::make_shared<Container>(
        "toolbox",
        "Open container with repair tools.",
        false
    );

    std::shared_ptr<Container> filingDrawer = std::make_shared<Container>(
        "filing drawer",
        "Locked drawer with documents and key items.",
        true
    );

    std::shared_ptr<Container> locker = std::make_shared<Container>(
        "locker",
        "Password-locked; holds uniform and key items.",
        true
    );

    std::shared_ptr<Container> cabinet = std::make_shared<Container>(
        "cabinet",
        "Locked with biometric scanner.",
        true
    );

    std::shared_ptr<Container> hiddenPanel = std::make_shared<Container>(
        "hidden panel",
        "Hidden panel requires flashlight and magnet to retrieve object.",
        true
    );

    // === Place Containers in Rooms ===

    dockingBay->addItem(crate);
    lifeSupport->addItem(toolbox);
    security->addItem(filingDrawer);
    crewQuarters->addItem(locker);
    medicalBay->addItem(cabinet);
    hiddenShaft->addItem(hiddenPanel);

    // === Interactable Items ===
    // Items with custom interaction behavior (e.g., terminals, panels)

    std::shared_ptr<Item> panel = std::make_shared<PanelItem>(
        "panel",
        "A control panel with buttons for each floor.",
        airLock.get(),
        lifeSupport.get(),
        bridge.get(),
        medicalBay.get(),
        crewQuarters.get(),
        p_elevator_life
    );

    std::shared_ptr<Item> keycardTerminal = std::make_shared<KeycardProgrammerItem>(
        "security terminal",
        "Programs keycards."
    );

    std::shared_ptr<Item> wallTerminal = std::make_shared<WallTerminalItem>(
        "wall terminal",
        "Contains locker code."
    );

    std::shared_ptr<Item> cargoManifestTerminal = std::make_shared<CargoManifestItem>(
        "cargo manifest terminal",
        "Displays cargo information."
    );

    // === Assign Interactables to Rooms ===

    elevator->addItem(panel);
    security->addItem(keycardTerminal);
    crewQuarters->addItem(wallTerminal);
    dockingBay->addItem(cargoManifestTerminal);


    // === Launch the Game Engine ===
    ZOOrkEngine zoork(dockingBay);
    zoork.run();

    return 0;
}
