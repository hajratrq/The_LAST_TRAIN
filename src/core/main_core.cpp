#include "simulator.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include <iostream>
#include <fstream>
using namespace std;

int main() {
    // Player State Primitives
    int playerFloor = 1;
    int playerRoom = 1;
    int energy = INITIAL_ENERGY;
    int time = INITIAL_TIME;
    int score = INITIAL_SCORE;

    char inventory[MAX_INVENTORY_CAPACITY];
    int inventoryCount = 0;
    int emergencyTripsLeft = 0;

    // Objective State Booleans
    bool objectives[NUM_OBJECTIVES] = { false };

    // Building Connectivity & Entity Parallel Matrices
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = { 0 };

    const char* mapFile = "data/building.txt";
    const char* initStateFile = "data/initial-state.txt";
    const char* saveFile = "out/savegame.txt";
    const char* summaryFile = "out/game_summary.txt";

    if (!loadBuildingMap(mapFile, horizontalConn, roomEntities, entityCounts)) {
        cerr << "Error: Could not load " << mapFile << endl;
        return 1;
    }

    if (!loadInitialState(initStateFile, playerFloor, playerRoom, energy, time, score,
                          inventory, inventoryCount, objectives, emergencyTripsLeft)) {
        cerr << "Error: Could not load " << initStateFile << endl;
        return 1;
    }

    cout << "===========================================" << endl;
    cout << " THE LAST TRAIN - SIMULATION INITIALIZED   " << endl;
    cout << "===========================================" << endl;

    // Resume a saved game if one exists and the player wants it
    bool resumed = false;
    ifstream saved(saveFile);
    if (saved.is_open()) {
        int choice = 0;
        cout << "Saved game found. Enter 1 to continue it, anything else for a new game: ";
        cin >> choice;
        if (!cin) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }
        if (choice == 1) {
            if (loadGameStateFromFile(saveFile, playerFloor, playerRoom, energy, time, score,
                                      inventory, inventoryCount, objectives, emergencyTripsLeft,
                                      roomEntities, entityCounts)) {
                resumed = true;
            } else {
                cout << "Save file is invalid. Starting a new game." << endl;
            }
        }
    }
    saved.close();

    // New game: player chooses the starting room
    if (!resumed) {
        cout << "Enter starting floor and room: ";
        while (true) {
            if (!(cin >> playerFloor >> playerRoom)) {
                if (cin.eof()) {
                    cerr << "No input. Exiting." << endl;
                    return 1;
                }
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Please enter two numbers. Enter floor and room again: ";
                continue;
            }
            if (playerFloor >= 1 && playerFloor <= NUM_FLOORS &&
                playerRoom >= 1 && playerRoom <= ROOMS_PER_FLOOR &&
                validateStartingRoom(playerFloor - 1, playerRoom - 1, horizontalConn)) {
                break;
            }
            cout << "Invalid room. Enter floor and room again: ";
        }
    }

    renderAsciiBuilding(playerFloor, playerRoom);
    renderObjectivesChecklist(objectives);

    runSimulation(playerFloor, playerRoom, energy, time, score,
                  inventory, inventoryCount, objectives, emergencyTripsLeft,
                  horizontalConn, roomEntities, entityCounts);

    // Game finished: write the report. Otherwise the player quit: save the game.
    bool won = objectives[OBJ_MISSION_WON];
    bool lost = objectives[OBJ_MISSION_FAILED] || energy <= 0 || time <= 0;
    if (won || lost) {
        writeGameSummaryReport(summaryFile, score, energy, time, objectives, won);
    } else {
        saveGameStateToFile(saveFile, playerFloor, playerRoom, energy, time, score,
                            inventory, inventoryCount, objectives, emergencyTripsLeft,
                            roomEntities, entityCounts);
    }

    return 0;
}
