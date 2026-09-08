/*
 * ghost.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#include "headers/exec.h"
#include "headers/game.h"

void processGhostTurn(GameWorld *world, const InputData *input) {
	(void)input; // Suppress unused variable warning
	switch (world->turnState) {
		default:
			assert(false && "Invalid turn state");
			return;
		case TURN_STATE_GHOST_TURN:
			world->turnState = TURN_STATE_PLAYER_TURN;
			return;
	}
}
