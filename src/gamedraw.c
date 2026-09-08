/*
 * gamedraw.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#include "headers/game.h"
#include "headers/exec.h"
#include "headers/saved.h"
#include <math.h>
#include <stdio.h>

static void drawLevel(const GameWorld *world, const Palette *palette, const WindowProperties *windowProperties, const Camera2D *camera) {
	
	// function prototypes
	// --------------------------------------------------------------------------------------------
		void drawPiece(const Piece *piece, const Palette *palette, const uint8_t tileSize);
		
		void drawWallTallTile(const Level *level, const Palette *palette, const int x, const int y);
		void drawStandardTile(const Level *level, const Palette *palette, const int x, const int y);
		void drawTreeTallTile(const Level *level, const Palette *palette, const int x, const int y);
		
		void drawTile(const Level *level, const Palette *palette, const int x, const int y);
		void drawTallWalls(const Level *level, const Palette *palette, const int x, const int y);
		void drawTallTrees(const Level *level, const Palette *palette, const int x, const int y);
		
		void drawDraggedCoords(const GameWorld *world, const Palette *palette);
		
		void drawLighting(const GameWorld *world);
	// --------------------------------------------------------------------------------------------
	
	float screenBoundInWorldX = ((float)windowProperties->width / 2 / camera->zoom);
	float screenBoundInWorldY = ((float)windowProperties->height / 2 / camera->zoom);
	
	int32_t startX = (int32_t)fmax((camera->target.x - screenBoundInWorldX) / world->level.tileSize, 0);
	int32_t startY = (int32_t)fmax((camera->target.y - screenBoundInWorldY) / world->level.tileSize, 0);
	int32_t endX = (int32_t)fmin((camera->target.x + screenBoundInWorldX) / world->level.tileSize, world->level.width-2)+2;
	int32_t endY = (int32_t)fmin((camera->target.y + screenBoundInWorldY) / world->level.tileSize, world->level.height-2)+2;
	
	for (int32_t y = startY; y < endY; ++y) {
		for (int32_t x = startX; x < endX; ++x) {
			drawTile(&world->level, palette, x, y);
		}
	}
	
	drawDraggedCoords(world, palette);
	
	for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
		drawPiece(&world->level.pieces[i], palette, world->level.tileSize);
	}
	
	for (int32_t y = startY; y < endY; ++y) {
		for (int32_t x = startX; x < endX; ++x) {
			drawTallTrees(&world->level, palette, x, y);
		}
	}
	
	drawLighting(world);
	
	for (int32_t y = startY; y < endY; ++y) {
		for (int32_t x = startX; x < endX; ++x) {
			drawTallWalls(&world->level, palette, x, y);
		}
	}
	
}

struct InfoBox;

void drawGame(const GameWorld *world, const SavedFile *savedFile, const Palette *palette, const InputData *input, const Settings *settings) {
	
	assert(world != NULL && "GameWorld pointer cannot be NULL");
	assert(savedFile != NULL && "SavedFile pointer cannot be NULL");
	assert(palette != NULL && "Palette pointer cannot be NULL");
	assert(input != NULL && "InputData pointer cannot be NULL");
	assert(settings != NULL && "Settings pointer cannot be NULL");
	
	// function prototypes
	// --------------------------------------------------------------------------------------------
		void drawTileSelection(const GameWorld *world, const Palette *palette, Vector2 position);
		void drawDraggedCoordsSelection(const GameWorld *world, const Palette *palette, const Settings *settings);
		
		void drawInfoBoxSelection(const struct InfoBox *infoBox, const uint8_t tileSize, const Palette *palette);
		void drawInfoBox(const struct InfoBox *infoBox, const uint8_t tileSize, const uint8_t uiScale, const Palette *palette, const Camera2D *camera);
		
		void displayVersionInformation(const Settings *settings);
		void displayDebugInformation(const GameWorld *world, const SavedFile *savedFile, const InputData *input, const Settings *settings);
		void drawFilmGrain(const Settings *settings);
		
		void drawPieceUI(const GameWorld *world, const Palette *palette, const Settings *settings);
	// --------------------------------------------------------------------------------------------
	
	ClearBackground(BLACK);
	
	BeginMode2D(world->camera);
		drawLevel(world, palette, &settings->windowProperties, &world->camera);
		drawInfoBoxSelection(world->infoBox, world->level.tileSize, palette);
		if (world->movementSelection.draggedTilesCount <= 0 && input->mouseButtonHeld[MOUSE_BUTTON_MIDDLE] == false)
			drawTileSelection(world, palette, GetScreenToWorld2D(input->mousePosition, world->camera));
	EndMode2D();
	
	drawFilmGrain(settings);
	
	drawInfoBox(world->infoBox, world->level.tileSize, settings->uiScale, palette, &world->camera);
	drawDraggedCoordsSelection(world, palette, settings);
	
	drawPieceUI(world, palette, settings);
	
	displayVersionInformation(settings);
	displayDebugInformation(world, savedFile, input, settings);
	
}
