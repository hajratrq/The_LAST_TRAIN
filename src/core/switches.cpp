#include "switches.h"
#include "physics.h"
#include "util.h"

// Door lock mechanics, lifts, and cabinet verification without structures
bool canUseLift1(int fromFloor, int toFloor) {
	if ((fromFloor == 1 && toFloor == 2) || (fromFloor == 2 && toFloor == 1)) {
		return true;
	}
	else {
		return false;
	}
}
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft) {
	if ((fromFloor == 2 && toFloor == 4) || (fromFloor == 4 && toFloor == 2) ||
		(fromFloor == 2 && toFloor == 5) || (fromFloor == 5 && toFloor == 2) ||
		(fromFloor == 4 && toFloor == 5) || (fromFloor == 5 && toFloor == 4)) {
		if (lift2Operational || emergencyTripsLeft > 0) {
			return true;
		}
	}
	return false;
}
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount) {
	if (inventoryCount <= 0 || inventoryCount > MAX_INVENTORY_CAPACITY) {
		return false;
	}
	else {
		return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
	}
}
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
	bool objectives[NUM_OBJECTIVES], int& score) {
	if (inventoryCount <= 0 || inventoryCount > MAX_INVENTORY_CAPACITY) {
		return false;
	}
	else if (objectives[OBJ_FUSE_INSTALLED]) {
		return false;
	}
	else {
		if (hasItem(inventory, inventoryCount, ENT_FUSE)) {
			if (removeItem(inventory, inventoryCount, ENT_FUSE)) {
				objectives[OBJ_FUSE_INSTALLED] = true;
				applyScoreDelta(score, SCORE_INSTALL_FUSE);
				return true;
			}
			else {
				return false;
			}
		}
		else {
			return false;
		}
	}
}
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]) {
	if (objectives[OBJ_CLUE_4] && objectives[OBJ_CLUE_2] && objectives[OBJ_CLUE_7]) {
		if (stringEquals(enteredCode, "427")) {
			return true;
		}
	}
	return false;
}