#include "classes.h"

// Static members are defined exactly once, in one .cpp file.
double ElectricalDevice::tarrif = 0.0;
int ElectricalDevice::deviceCount = 0;

// Fixed simulation times for the results file (one hour each).
const char* BASELINE_TIME  = "2026-12-07T09:00";
const char* OPTIMIZED_TIME = "2026-12-07T10:00";

// ---------------------------------------------------------------------------
// Input helpers. Everything is read as a whole line, so a stray letter can
// never break cin. Junk throws invalid_argument.
// ---------------------------------------------------------------------------
string askLine (const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s))
        throw runtime_error("Input ended");
    return s;
}

int askInt (const string& prompt) {
    return DataLogger::toInt(askLine(prompt));
}

double askNumber (const string& prompt) {
    return DataLogger::toNumber(askLine(prompt));
}

bool askYes (const string& prompt) {
    string s = askLine(prompt + " (y/n): ");
    return s == "y" || s == "Y";
}

// Every action except load / enter needs a building.
Building& need (Building* building) {
    if (building == nullptr)
        throw runtime_error("No building yet. Use option 1 or 2 first.");
    return *building;
}

void showMenu () {
    cout << "\n========== SMART BUILDING ENERGY OPTIMIZER ==========\n";
    cout << "  1. Load building from files\n";
    cout << "  2. Enter a new building by hand\n";
    cout << "  3. Show building\n";
    cout << "  4. Add a room\n";
    cout << "  5. Add a device\n";
    cout << "  6. Remove a device\n";
    cout << "  7. Remove a room\n";
    cout << "  8. Switch a device on/off\n";
    cout << "  9. Set a room's temperature\n";
    cout << " 10. Run optimization and compare\n";
    cout << " 11. Save to files\n";
    cout << "  0. Exit\n";
    cout << "=====================================================\n";
}

// ---------------------------------------------------------------------------
// Menu actions
// ---------------------------------------------------------------------------

// Loads into a NEW building first, so a failed load never destroys the old one.
void loadFromFiles (DataLogger& logger, Building*& building, bool& optimized) {
    Building* fresh = logger.loadBuilding();
    logger.printSummary("building.txt");
    try {
        logger.loadDevices(*fresh);
    } catch (...) {
        delete fresh;
        throw;
    }
    logger.printSummary("devices.txt");
    logger.verifyConsistency(*fresh);

    delete building;
    building = fresh;
    optimized = false;
}

void enterByHand (DataLogger& logger, Building*& building, bool& optimized) {
    Building* fresh = logger.inputBuilding();
    try {
        for (int i = 1; i <= fresh->getCapacity(); i++) {
            cout << "\n--- Room " << i << " of " << fresh->getCapacity() << " ---" << endl;
            logger.addRoomFromUser(*fresh);

            Room* room = fresh->getRoom(fresh->getNumRooms() - 1);
            for (int j = 1; j <= room->getCapacity(); j++) {
                cout << "\n--- Device " << j << " of " << room->getCapacity()
                     << " (enter room ID " << room->getRoomID() << ") ---" << endl;
                logger.addDeviceFromUser(*fresh);
            }
        }
    } catch (...) {
        delete fresh;
        throw;
    }
    delete building;
    building = fresh;
    optimized = false;
}

void showBuilding (Building& b) {
    b.display();
    cout << "\nTotal draw right now: " << b.calculateTotalPowerConsumtion() << " W" << endl;
    cout << "Rooms in comfort range: " << b.countComfortableRooms()
         << " of " << b.getNumRooms() << endl;
}

void addRoom (DataLogger& logger, Building& b) {
    if (b.getNumRooms() >= b.getCapacity()) {
        cout << "The building is full (" << b.getCapacity() << " rooms)." << endl;
        return;
    }
    logger.addRoomFromUser(b);
    cout << "Room added. Use option 5 to add its devices." << endl;
}

void addDevice (DataLogger& logger, Building& b) {
    bool space = false;
    for (int i = 0; i < b.getNumRooms(); i++)
        if (b.getRoom(i)->getNumDevices() < b.getRoom(i)->getCapacity())
            space = true;
    if (!space) {
        cout << "Every room is full. Add a room or remove a device first." << endl;
        return;
    }
    logger.addDeviceFromUser(b);
    cout << "Device added." << endl;
}

void removeDevice (Building& b) {
    int id = askInt("Device ID to remove: ");
    ElectricalDevice* d = b.findDevice(id);
    if (d == nullptr)
        throw invalid_argument("no device with that ID");
    b.findRoom(d->getroomID())->removeDevice(id);
    cout << "Device removed." << endl;
}

void removeRoom (Building& b) {
    int id = askInt("Room ID to remove: ");
    if (!askYes("This also deletes all its devices. Continue?"))
        return;
    b.removeRoom(id);
    cout << "Room removed." << endl;
}

void switchDevice (Building& b) {
    int id = askInt("Device ID: ");
    ElectricalDevice* d = b.findDevice(id);
    if (d == nullptr)
        throw invalid_argument("no device with that ID");
    d->deviceOnOff();
    cout << d->getdeviceName() << " is now " << (d->getStatus() ? "ON" : "OFF") << endl;
}

void setRoomTemperature (Building& b) {
    int id = askInt("Room ID: ");
    Room* room = b.findRoom(id);
    if (room == nullptr)
        throw invalid_argument("no room with that ID");
    room->setRoomTemp(askNumber("New temperature (C): "));
    cout << room->getRoomName() << " is now "
         << (room->isComfortable() ? "inside" : "OUTSIDE") << " its comfort range." << endl;
}

// Baseline -> optimize -> optimized, with both written to the results file.
void runOptimization (DataLogger& logger, Building& b, bool& optimized) {
    if (optimized) {
        cout << "Already optimized. Use option 1 to reload the original data first." << endl;
        return;
    }

    logger.startResultsFile();
    double energyBefore = b.calculateTotalEnergy(1.0);
    double costBefore = b.calculateTotalCost(1.0);
    int comfortBefore = b.countComfortableRooms();
    logger.logResults(b, "BASELINE", BASELINE_TIME, 1.0);

    b.optimize();
    optimized = true;

    double energyAfter = b.calculateTotalEnergy(1.0);
    double costAfter = b.calculateTotalCost(1.0);
    int comfortAfter = b.countComfortableRooms();
    logger.logResults(b, "OPTIMIZED", OPTIMIZED_TIME, 1.0);

    cout << fixed << setprecision(3);
    cout << "\n=========== BASELINE vs OPTIMIZED (1 hour) ===========\n";
    cout << left << setw(16) << "" << right << setw(11) << "Baseline"
         << setw(11) << "Optimized" << setw(11) << "Saved" << "\n";
    cout << left << setw(16) << "Energy (kWh)" << right << setw(11) << energyBefore
         << setw(11) << energyAfter << setw(11) << energyBefore - energyAfter << "\n";
    cout << left << setw(16) << "Cost (PKR)" << right << setw(11) << costBefore
         << setw(11) << costAfter << setw(11) << costBefore - costAfter << "\n";
    cout << "Rooms in comfort range: " << comfortBefore << " -> " << comfortAfter
         << " (of " << b.getNumRooms() << ")\n";
    if (energyBefore > 0)
        cout << setprecision(1) << "Energy saved: "
             << (energyBefore - energyAfter) / energyBefore * 100.0 << " %\n";
    else
        cout << "Nothing was running, so there was nothing to save.\n";
    cout << "======================================================\n";
    cout.unsetf(ios::floatfield);
    cout << setprecision(6);
    cout << "Rows written to simulation_results.txt" << endl;
}

void saveAll (DataLogger& logger, Building& b, bool optimized) {
    if (optimized && !askYes("The building is OPTIMIZED, so saving overwrites devices.txt "
                             "with the reduced settings. Save anyway?")) {
        cout << "Not saved." << endl;
        return;
    }
    logger.saveBuilding(b);
    logger.saveDevices(b);
    cout << "Saved building.txt and devices.txt" << endl;
}

// ---------------------------------------------------------------------------
int main () {
    DataLogger logger;
    Building* building = nullptr;
    bool optimized = false;                  // true once optimize() has been run

    try {
        while (true) {
            showMenu();

            int choice;
            try {
                choice = askInt("Choice: ");
            } catch (const invalid_argument&) {
                cout << "Please type a number from the menu." << endl;
                continue;
            }
            if (choice == 0)
                break;

            try {
                switch (choice) {
                    case 1:  loadFromFiles(logger, building, optimized); break;
                    case 2:  enterByHand(logger, building, optimized);   break;
                    case 3:  showBuilding(need(building));               break;
                    case 4:  addRoom(logger, need(building));            break;
                    case 5:  addDevice(logger, need(building));          break;
                    case 6:  removeDevice(need(building));               break;
                    case 7:  removeRoom(need(building));                 break;
                    case 8:  switchDevice(need(building));               break;
                    case 9:  setRoomTemperature(need(building));         break;
                    case 10: runOptimization(logger, need(building), optimized); break;
                    case 11: saveAll(logger, need(building), optimized); break;
                    default: cout << "Please choose a number from the menu." << endl;
                }
            } catch (const exception& e) {
                cout << "Error: " << e.what() << endl;
            }
        }
    } catch (const exception& e) {
        cerr << "Stopped: " << e.what() << endl;      // for example, input ended
    }

    delete building;
    cout << "Goodbye." << endl;
    return 0;
}
