/*
 * main.h
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#ifndef HEADERS_MAIN_H_
#define HEADERS_MAIN_H_

#include "game.h"
#include "saved.h"
#include "exec.h"

void updateGame(GameWorld *world, const InputData *input, Settings *settings);
GameWorld createGameWorld(const char *levelFolder, SavedFile *savedFile, const uint8_t tileSize);
void destroyGameWorld(GameWorld *world);
void drawGame(const GameWorld *world, const SavedFile *savedFile, const Palette *palette, const InputData *input, const Settings *settings);

InputData getInput();

Palette *loadPalette(
	const char* atlasPath, uint8_t tileSize,
	Vector2 tilesStart, Vector2 wallsStart,
	Vector2 tileSelectionStart, Vector2 tree,
	Vector2 infoBoxIconStart, Vector2 *pieceAnimationsStart,
	Vector2 *finderAnimationsStart,
	Vector2 pieceUiFrame, Vector2 *charaPortraits,
	Vector2 movementPoints, Vector2 actionPoints,
	Vector2 healthPoints, Vector2 chargeRect,
	Vector2 outOfMovementPointsStart, Vector2 outOfActionPointsStart,
	const char* fontPath, int32_t fontDefaultSize
);
void unloadPalette(Palette *palette);

void checkWindowResize(WindowProperties *props);

#endif /* HEADERS_MAIN_H_ */
