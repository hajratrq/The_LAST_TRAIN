#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
using namespace std;
// Modular simulation loop using primitive variables
// run simulation
void runSimulation(int& playerFloor, int& playerRoom,
	               int& energy, int& time, int& score,
	               char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
	               bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
	               char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
	               char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                	int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
	int choice = 0, targetFloor = 0, targetRoom = 0;
	char itemSymbol = ENT_NONE;
	char code[MAX_LINE_LEN];
	bool Actionsuccess = false;
	if (playerFloor<1 || playerFloor>NUM_FLOORS || playerRoom<1 || playerRoom>ROOMS_PER_FLOOR) {
		cout << "Invalid player location\n";
		return;
	}
	while (!checkEndConditions(energy, time, objectives)) {
		Actionsuccess = false;
		clearScreen();
		renderAsciiBuilding(playerFloor, playerRoom);
		renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
		renderRoomDetails(playerFloor, playerRoom, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]);
		renderObjectivesChecklist(objectives);
		cout << "1.Move\n"
			<< "2.Inspect Room\n"
			<< "3.Collect Item\n"
			<< "4.USE Item\n"
			<< "5.Unlock Cabinet\n"
			<< "6.Save Game\n"
			<< "7.Save and Exit\n"
			<< "Enter your choice\n";
		cin >> choice;
		if (cin.eof()) {
			return;
		}
		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "Invalid input.Enter a number.\n";
			cout << "Press enter to continue.\n";
			cin.get();
			continue;
		}
		switch (choice) {
		case 1:
			cout << "Enter the target floor:";
			cin >> targetFloor;
			if (cin.eof()) {
				return;
			}
			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input.Enter a number.\n";
				cout << "Press enter to continue.\n";
				cin.get();
				continue;
			}
			cout << "Enter the target room:";
			cin >> targetRoom;
			if (cin.eof()) {
				return;
			}
			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input.Enter a number.\n";
				cout << "Press enter to continue.\n";
				cin.get();
				continue;
			}
			Actionsuccess = handleMoveCommand(targetFloor, targetRoom, playerFloor, playerRoom, energy, time,
				horizontalConn, inventory, inventoryCount, emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);
			break;
		case 2:
			Actionsuccess = handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities
				           , entityCounts[playerFloor - 1][playerRoom - 1], objectives, score);
				       break;
		case 3:
			cout << "Enter the item sybmol\n";
			cin >> itemSymbol;
			if (cin.eof()) {
				return;
			}
			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input.Try again.\n";
				cout << "Press enter to continue.\n";
				cin.get();
				continue;
			}
			Actionsuccess = handleCollectCommand(itemSymbol, playerFloor, playerRoom
				          , energy, time, score, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]
				          , inventory, inventoryCount, objectives);
			if(Actionsuccess && itemSymbol == ENT_EMERGENCY_CARD) {
				emergencyTripsLeft = 3;
			}
			break;
		case 4:
			cout << "Enter item symbol:\n";
			cin >> itemSymbol;
			if (cin.eof()) {
				return;
			}
			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input.Try again.\n";
				cout << "Press enter to continue.\n";
				cin.get();
				continue;
			}
			Actionsuccess=handleUseCommand(itemSymbol, playerFloor, playerRoom
				          ,energy, time, score ,inventory, inventoryCount, objectives);
			if(Actionsuccess){
			char RemoveEntity = ENT_NONE;
			if (itemSymbol == ENT_MEDICAL_KIT) {
				 RemoveEntity= ENT_PASSENGER ;
			}
			else if(itemSymbol == ENT_CAT_CARRIER){
				 RemoveEntity =ENT_CAT ;
			}
			if (RemoveEntity != ENT_NONE) {
				int floorIndex = playerFloor - 1;
				int roomIndex = playerRoom - 1;
				for (int i = 0;i < entityCounts[floorIndex][roomIndex]; i++) {
					if (roomEntities[floorIndex][roomIndex][i] == RemoveEntity) {
						for (int j = i;j < entityCounts[floorIndex][roomIndex] - 1;j++) {
							roomEntities[floorIndex][roomIndex][j] = roomEntities[floorIndex][roomIndex][j + 1];
						}
						roomEntities[floorIndex][roomIndex][entityCounts[floorIndex][roomIndex] - 1] = ENT_NONE;
						entityCounts[floorIndex][roomIndex]--;
						break;
					}
				}
				}
			}
			break;
		case 5:
			cout << "Enter cabinet code:\n";
			cin >> code;
			if (cin.eof()) {
				return;
			}
			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input.Try again\n";
				cout << "Press enter to continue.\n";
				cin.get();
				continue;
			}
			Actionsuccess = handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score, roomEntities,
				entityCounts[playerFloor - 1][playerRoom - 1]);
			if (Actionsuccess) {
				applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
			}
			break;
		case 6:
			Actionsuccess = saveGameStateToFile("out/savegame.txt", playerFloor, playerRoom
				, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft
				, roomEntities, entityCounts);
			break;
		case 7:
			Actionsuccess= saveGameStateToFile("out/savegame.txt", playerFloor, playerRoom
				, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft
				, roomEntities, entityCounts);
			if (Actionsuccess) {
				cout << "Game saved successfully\n";
				return;
			}
			break;
		default:
			cout << "Invalid choice.Try again\n";
			break;

		}
		if (Actionsuccess) {
			cout << "Action completed successfully!\n";
		}
		else {
			cout << "Action failed!\n";
		}
		if (energy <= 0 || time <= 0) {
			objectives[OBJ_MISSION_FAILED] = true;
		}
		else if (objectives[OBJ_TRAIN_PREPARED]) {
			objectives[OBJ_MISSION_WON] = true;
			applyScoreDelta(score, SCORE_MISSION_VICTORY);
		}
		cout << "Press enter to continue.\n";
		cin.ignore(10000, '\n');
		cin.get();
	}
	if (!objectives[OBJ_MISSION_WON]) {
		objectives[OBJ_MISSION_FAILED] = true;
	}
	writeGameSummaryReport("out/game_summary.txt", score, energy, time, objectives, objectives[OBJ_MISSION_WON]);
		if (objectives[OBJ_MISSION_WON]) {
			cout << "CONGRATS!Mission completed successfully!\n";
		}
		else {
			cout << "Mission failed .Game over!\n";
		}
		cout << "Final score=" << score;
}
// unlock cabinet
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
	                           bool objectives[NUM_OBJECTIVES], int& score,
	                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
	                           int& entityCount) {
	if (currentFloor != 5 || currentRoom != 1) {
		return false;
	}
	if (objectives[OBJ_CABINET_UNLOCKED]) {
		return false;
	}
	if (!verifyCabinetCode(code, objectives)) {
		return false;
	}
	if (entityCount <= 0 || entityCount > MAX_ENTITIES_PER_ROOM) {
		return false;
	}
	int floorIndex = currentFloor - 1;
	int roomIndex = currentRoom - 1;
	bool cabinetFound = false;
	for (int i = 0;i < entityCount;i++) {
		if (roomEntities[floorIndex][roomIndex][i] == ENT_CABINET_TRAIN_KEY) {
			cabinetFound = true;
			break;
		}
	}
	if (!cabinetFound) {
		return false;
	}
	objectives[OBJ_CABINET_UNLOCKED] = true;
	applyScoreDelta(score, SCORE_CABINET_UNLOCK);
	return true;
}
// handle use 
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
	                  int& energy, int& time, int& score,
	                  char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
	                  bool objectives[NUM_OBJECTIVES]) {
	if (currentFloor<1 || currentFloor >NUM_FLOORS || currentRoom <1 ||
		currentRoom >ROOMS_PER_FLOOR) {
		return false;
	}
	if (inventoryCount<=0 || inventoryCount >MAX_INVENTORY_CAPACITY) {
		return false;
	}
	if (!hasItem(inventory, inventoryCount, itemSymbol)) {
		return false;
	}
	if (itemSymbol == ENT_FUSE) {
		if (currentFloor != 3 || currentRoom != 4) {
			return false;
		}
	if (!installFuseControlPanel(inventory, inventoryCount, objectives, score)) {
		return false;
	}
	if (objectives[OBJ_LIFT_PASS]) {
		objectives[OBJ_LIFT2_ACTIVE] = true;
	}
	applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
	return true;
}
	//Medical kit
	else if (itemSymbol == ENT_MEDICAL_KIT) {
		if (currentFloor != 4 || currentRoom != 1) {
			return false;
		}
		if (objectives[OBJ_PASSENGER_RESCUED]) {
			return false;
		}
		if (!removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT)) {
			return false;
		}
		objectives[OBJ_PASSENGER_RESCUED] = true;
		applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
		applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
		return true;
	}
//cat carrier
	else if (itemSymbol == ENT_CAT_CARRIER) {
		if (currentFloor != 3 || currentRoom != 3) {
			return false;
		}
		if (objectives[OBJ_CAT_SECURED]) {
			return false;
		}
		if (!removeItem(inventory, inventoryCount, ENT_CAT_CARRIER)) {
			return false;
		}
		objectives[OBJ_CAT_SECURED] = true;
		applyScoreDelta(score, SCORE_SECURE_CAT);
		applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
		return true;
		}
		//Train KEY
else if (itemSymbol == ENT_CABINET_TRAIN_KEY) {
	if (currentFloor !=5 || currentRoom != 2) {
		return false;
	}
	if (objectives[OBJ_TRAIN_PREPARED]) {
		return false;
	}
	if (!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED]
		|| !objectives[OBJ_FUSE_INSTALLED] || !objectives[OBJ_LIFT2_ACTIVE]
		|| !objectives[OBJ_TRAIN_KEY]) {
		return false;
	}
	applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
	objectives[OBJ_TRAIN_PREPARED] = true;
	applyScoreDelta(score, SCORE_PREPARE_TRAIN);
	return true;
		}
		return false;
}
// handle collect 
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
	                      int& energy, int& time, int& score,
	                      char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
	                      int& entityCount,char inventory[MAX_INVENTORY_CAPACITY],
	                      int& inventoryCount,bool objectives[NUM_OBJECTIVES]) {
	if (currentFloor<1 || currentFloor >NUM_FLOORS || currentRoom <1 ||
		currentRoom >ROOMS_PER_FLOOR) {
		return false;
	}
	if (entityCount<0 || entityCount >MAX_ENTITIES_PER_ROOM) {
		return false;
	}
	int floorIndex = currentFloor - 1;
	int roomIndex = currentRoom - 1;
	int itemIndex = -1;
	for (int i = 0;i < entityCount;i++) {
		if (roomEntities[floorIndex][roomIndex][i] == itemSymbol) {
			itemIndex = i;
			break;
		}
	}
	if (itemIndex == -1) {
		return false;
	}
	if (itemSymbol == ENT_NONE || itemSymbol == ENT_CLUE_4 ||
		itemSymbol == ENT_CLUE_2 || itemSymbol == ENT_CLUE_7 ||
		itemSymbol == ENT_CONTROL_PANEL || itemSymbol == ENT_PASSENGER
		|| itemSymbol == ENT_CAT) {
		return false;
	     }
	if (itemSymbol == ENT_CABINET_TRAIN_KEY && !objectives[OBJ_CABINET_UNLOCKED]) {
		return false;
	        }
	if (itemSymbol == ENT_ENERGY_PACK) {
		applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
	}
	else if (itemSymbol == ENT_EMERGENCY_TOOLKIT) {
		applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
	}
	else if (itemSymbol == ENT_OBSERVATION_TOKEN) {
		applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
	}
	else {
		if (!addItem(inventory, inventoryCount, itemSymbol)) {
			return false;
		}
		applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
		if (itemSymbol == ENT_MASTER_KEY) {
			objectives[OBJ_MASTER_KEY] = true;
			applyScoreDelta(score, SCORE_KEY_COLLECT);
		}
		else if (itemSymbol == ENT_FUSE) {
			objectives[OBJ_FUSE_COLLECTED] = true;
		}
		else if (itemSymbol == ENT_LIFT_PASS) {
			objectives[OBJ_LIFT_PASS] = true;
			applyScoreDelta(score, SCORE_LIFT_PASS);
			if (objectives[OBJ_FUSE_INSTALLED]) {
				objectives[OBJ_LIFT2_ACTIVE] = true;
			}
		}
		else if (itemSymbol == ENT_CAT_CARRIER) {
			objectives[OBJ_CAT_CARRIER] = true;
		}
		else if (itemSymbol == ENT_CABINET_TRAIN_KEY) {
			objectives[OBJ_TRAIN_KEY] = true;
			applyScoreDelta(score, SCORE_TRAIN_KEY);
		}
	}
	for (int j = itemIndex;j < entityCount - 1;j++) {
		roomEntities[floorIndex][roomIndex][j ] = roomEntities[floorIndex][roomIndex][j+1];
	}
	roomEntities[floorIndex][roomIndex][entityCount - 1] = ENT_NONE;
	entityCount--;
	return true;
}
//handle inspect
bool handleInspectCommand(int currentFloor, int currentRoom,
	                      int& energy, int& time,
                       	const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                    	int entityCount,bool objectives[NUM_OBJECTIVES], int& score) {
	if (currentFloor<1 || currentFloor >NUM_FLOORS || currentRoom <1 ||
		currentRoom >ROOMS_PER_FLOOR) {
		return false;
	}
	if (entityCount<0 || entityCount >MAX_ENTITIES_PER_ROOM) {
		return false;
	}
	int floorIndex = currentFloor - 1;
	int roomIndex = currentRoom - 1;
	for (int i = 0; i < entityCount;i++) {
		char entity = roomEntities[floorIndex][roomIndex][i];
		cout << getEntityName(entity) << endl;
		if (entity == ENT_CLUE_4 && !objectives[OBJ_CLUE_4]) {
			objectives[OBJ_CLUE_4] = true;
			applyScoreDelta(score, SCORE_CLUE_FOUND);
		}
		else if (entity == ENT_CLUE_2 && !objectives[OBJ_CLUE_2]) {
			objectives[OBJ_CLUE_2] = true;
			applyScoreDelta(score, SCORE_CLUE_FOUND);
		}
		else if (entity == ENT_CLUE_7 && !objectives[OBJ_CLUE_7]) {
			objectives[OBJ_CLUE_7] = true;
			applyScoreDelta(score, SCORE_CLUE_FOUND);
		}
	 }
	applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
	return true;
}
bool handleMoveCommand(int targetFloor, int targetRoom,
                   	int& currentFloor, int& currentRoom,
	                int& energy, int& time,
                	const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
	                const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
	                int& emergencyTripsLeft, bool lift2Operational){
	char connType = CONN_NONE;
	if (isDirectlyConnected(currentFloor, currentRoom, targetFloor, 
		targetRoom, horizontalConn, connType)) {
		if (canTraverse(currentFloor, currentRoom, connType, inventory, inventoryCount, emergencyTripsLeft, lift2Operational)) {
			if (connType == CONN_WINDOW) {
				applyResourceDelta(energy, time, COST_MOVE_WINDOW_ENERGY, COST_MOVE_WINDOW_TIME);
			}
			else if (connType == 'A' || connType == 'B') {
				applyResourceDelta(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME);
			}
			else {
				applyResourceDelta(energy,time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);
			}
			if (connType == 'B' && !lift2Operational) {
				emergencyTripsLeft--;
		            }
			 currentFloor= targetFloor;
			 currentRoom= targetRoom;
			return true;
		      }
      	}
	return false;
}
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]) {
	if (objectives[OBJ_MISSION_WON]) {
		return true;
	}
	if (objectives[OBJ_MISSION_FAILED]) {
		return true;
	}
	if (energy <= 0 || time <= 0) {
		return true;
	}
	return false;
}