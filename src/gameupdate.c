/*
 * game.c
 *
 *  Created on: Aug 25, 2026
 *      Author: andre
 */

#include "headers/game.h"
#include "headers/exec.h"
#include <assert.h>
#include <float.h>
#include <raylib.h>
#include <raymath.h>

void processGhostTurn(GameWorld *world, const InputData *input);

void moveCamera(Camera2D* camera, const InputData *input);
void constrainCamera(Camera2D* camera, const int32_t minX, const int32_t minY, const int32_t maxX, const int32_t maxY);

void updatePieceVisuals(GameWorld *world, const InputData *input);

void updateLighting(GameWorld *world);

void movePieceToCoords(GameWorld *world, Piece *piece, const GridCoords newCoords, const Settings *settings, const bool expendMovementPoint);
void dragPiece(const InputData *input, GameWorld *world, const Settings *settings);

void placeInfoBoxInWorld(GameWorld *world, const GridCoords coords, const Settings *settings, const bool forcePlace);
void changeInfoBoxVisibility(GameWorld *world, const InputData *input, const Settings *settings);

// Update game logic here
void updateGame(GameWorld *world, const InputData *input, Settings *settings) {
	
	world->camera.offset = (Vector2){ (float)settings->windowProperties.width / 2.0f, (float)settings->windowProperties.height / 2.0f };
	moveCamera(&world->camera, input);
	constrainCamera(&world->camera, 0, 0, world->level.width * world->level.tileSize, world->level.height * world->level.tileSize);
	changeInfoBoxVisibility(world, input, settings);
	
	updatePieceVisuals(world, input);
	updateLighting(world);
	
	if (!isPlayerTurn(world->turnState)) {
		processGhostTurn(world, input);
	} else {
		// all the stuff we don't want to happen during the ghost turn goes here
		dragPiece(input, world, settings);
	}
	
	// TODO: DEBUG: Remove this debug code before release
	if (IsKeyPressed(KEY_ONE)) {
		settings->uiScale = 1;
	} else if (IsKeyPressed(KEY_TWO)) {
		settings->uiScale = 2;
	} else if (IsKeyPressed(KEY_THREE)) {
		settings->uiScale = 3;
	}
	
	if (IsKeyPressed(KEY_FOUR)) {
		world->level.pieces[0].visuals.directionFacing = NORTH;
	} else if (IsKeyPressed(KEY_FIVE)) {
		world->level.pieces[0].visuals.directionFacing = EAST;
	} else if (IsKeyPressed(KEY_SIX)) {
		world->level.pieces[0].visuals.directionFacing = SOUTH;
	} else if (IsKeyPressed(KEY_SEVEN)) {
		world->level.pieces[0].visuals.directionFacing = WEST;
	}
	/*else if (IsKeyPressed(KEY_EIGHT)) {
		settings->uiScale = 8;
	} else if (IsKeyPressed(KEY_NINE)) {
		settings->uiScale = 9;
	}*/
	
}
