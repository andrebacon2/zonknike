/*
 * draggedTiles.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#include <raylib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "headers/exec.h"
#include "headers/game.h"
#include "headers/infobox.h"
#include "headers/utils.h"

static bool isTileEligibleToBeDragged(const GameWorld *world, const GridCoords mouseGridCoords) {
	
	GridCoords lastDraggedCoords = world->movementSelection.draggedTiles[world->movementSelection.draggedTilesCount-1];
	
	if (abs(mouseGridCoords.x - lastDraggedCoords.x) + abs(mouseGridCoords.y - lastDraggedCoords.y) > 1 ) return false; // Only allow dragging to adjacent tiles
	if (world->movementSelection.draggedTilesCount >= 64) return false; // Don't allow dragging more than 64 tiles
	if (!isInBounds(&world->level, mouseGridCoords.x, mouseGridCoords.y)) return false; // Don't allow dragging out of bounds
	
	Tile *tile = &lvl_arr(&world->level, mouseGridCoords.x, mouseGridCoords.y);
	if (tile->impassable) return false; // Don't allow dragging over impassable tiles
	
	return true;
	
}

static bool truncateDraggedTilesArray(GameWorld *world, const GridCoords mouseGridCoords) {
	for (uint16_t i = 0; i < world->movementSelection.draggedTilesCount; ++i) {
		if (world->movementSelection.draggedTiles[i].x == mouseGridCoords.x && world->movementSelection.draggedTiles[i].y == mouseGridCoords.y) {
			world->movementSelection.draggedTilesCount = i + 1; // Truncate the dragged tiles array to the last occurrence of the current tile
			return true;
		}
	}
	return false;
}

static bool isPieceOn(const GridCoords coords, const GameWorld *world) {
	for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
		if (world->level.pieces[i].coords.x == coords.x && world->level.pieces[i].coords.y == coords.y) {
			return true;
		}
	}
	return false;
}

static void movePieceToCoords(GameWorld *world, Piece *piece, const GridCoords newCoords, const Settings *settings, const bool expendMovementPoint) {
	
	// function prototype for placeInfoBoxInWorld, which is defined in infobox.c
	void placeInfoBoxInWorld(GameWorld *world, const GridCoords coords, const Settings *settings, const bool forcePlace);
	
	assert(isInBounds(&world->level, newCoords.x, newCoords.y)); // Don't allow moving out of bounds
	GridCoords oldCoords = piece->coords;
	piece->coords = newCoords;
	if (world->infoBox != NULL) {
		if (GridCoordsEquals(world->infoBox->coords, oldCoords) || GridCoordsEquals(world->infoBox->coords, newCoords)) {
			placeInfoBoxInWorld(world, world->infoBox->coords, settings, true); // Update the info box if it was on the old or new position
		}
	}
	piece->currentMovementPoints -= expendMovementPoint ? 1 : 0;
	
}

void dragPiece(const InputData *input, GameWorld *world, const Settings *settings) {
	
	// function prototype for addWalkToPieceVisuals, which is defined in piecevisuals.c
	void addWalkToPieceVisuals(Piece *piece, const GridCoords *walkPositions, const uint8_t walkPositionCount, const bool startFoot);
	
	GridCoords mouseGridCoords = vector2ToGridCoords(GetScreenToWorld2D(input->mousePosition, world->camera), world->level.tileSize);
	
	if (world->movementSelection.draggedTilesCount == 0) {
		if (input->mouseButtonPressed[MOUSE_BUTTON_LEFT]) {
			if (!isInBounds(&world->level, mouseGridCoords.x, mouseGridCoords.y)) return;
			for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
				if (world->level.pieces[i].coords.x == mouseGridCoords.x && world->level.pieces[i].coords.y == mouseGridCoords.y) {
					world->movementSelection.draggedTilesCount = 1;
					world->movementSelection.draggedTiles[0] = mouseGridCoords;
					world->movementSelection.draggedPiece = &world->level.pieces[i];
					SetMouseCursor(MOUSE_CURSOR_CROSSHAIR);
					return;
				}
			}
		}
	} else {
		if (input->mouseButtonHeld[MOUSE_BUTTON_LEFT]) {
			if (truncateDraggedTilesArray(world, mouseGridCoords)) return; // If the mouse is over a tile that has already been dragged over, truncate the dragged tiles array to that tile
			if (!isTileEligibleToBeDragged(world, mouseGridCoords)) return; // If the mouse is over a tile that is not eligible to be dragged over, do nothing
			world->movementSelection.draggedTiles[world->movementSelection.draggedTilesCount++] = mouseGridCoords;
		} else if (input->mouseButtonReleased[MOUSE_BUTTON_LEFT]) {
			if (
				world->movementSelection.draggedTilesCount > 1 &&
				world->movementSelection.draggedPiece->currentMovementRange >= world->movementSelection.draggedTilesCount-1 &&
				world->movementSelection.draggedPiece->currentMovementPoints >= 1
			) {
				if (isPieceOn(world->movementSelection.draggedTiles[world->movementSelection.draggedTilesCount-1], world)) {
					SetMouseCursor(MOUSE_CURSOR_DEFAULT);
					world->movementSelection.draggedTilesCount = 0;
					world->movementSelection.draggedPiece = NULL;
					return; // Don't allow moving onto a tile occupied by another piece
				}
				addWalkToPieceVisuals(world->movementSelection.draggedPiece, world->movementSelection.draggedTiles, world->movementSelection.draggedTilesCount, true);
				movePieceToCoords(world, world->movementSelection.draggedPiece, world->movementSelection.draggedTiles[world->movementSelection.draggedTilesCount-1], settings, true);
			}
			SetMouseCursor(MOUSE_CURSOR_DEFAULT);
			world->movementSelection.draggedTilesCount = 0;
			world->movementSelection.draggedPiece = NULL;
		}
	} 
	
}

// ------------------------------------------------------------------------------------
// Dragged tiles drawing functions
// ------------------------------------------------------------------------------------

static Color getDraggedTilesColor(const GameWorld *world) {
	if (
		world->movementSelection.draggedTilesCount-1 > world->movementSelection.draggedPiece->currentMovementRange || 
		world->movementSelection.draggedPiece->currentMovementPoints < 1
	) {
		return RED;
	} else {
		for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
			if (&world->level.pieces[i] != world->movementSelection.draggedPiece) {
				if (GridCoordsEquals(world->level.pieces[i].coords, world->movementSelection.draggedTiles[world->movementSelection.draggedTilesCount-1])) {
					return RED;
				}
			}
		}
		return WHITE;
	}
}

void drawDraggedCoordsSelection(const GameWorld *world, const Palette *palette, const Settings *settings) {
	if (world->movementSelection.draggedTilesCount == 0) return;
	
	GridCoords lastDraggedCoords = world->movementSelection.draggedTiles[world->movementSelection.draggedTilesCount-1];
	Vector2 textPosition = (Vector2){ lastDraggedCoords.x * world->level.tileSize + world->level.tileSize + 1, lastDraggedCoords.y * world->level.tileSize + world->level.tileSize + 1 };
	textPosition = GetWorldToScreen2D(textPosition, world->camera);
	Color lineColor = getDraggedTilesColor(world);
	
	char buffer[16];
	snprintf(buffer, sizeof(buffer), "(%d/%d)", world->movementSelection.draggedTilesCount-1, world->movementSelection.draggedPiece->currentMovementRange);
	
	DrawTextEx(palette->font, buffer, textPosition, palette->fontDefaultSize*settings->uiScale, 0, lineColor);
	
}

void drawDraggedCoords(const GameWorld *world, const Palette *palette) {
	
	(void)palette; // Suppress unused variable warning
	
	if (world->movementSelection.draggedTilesCount == 0) return;
	
	Color lineColor = getDraggedTilesColor(world);
	
	if (world->movementSelection.draggedTilesCount >= 2) {
		for (uint8_t i = 1; i < world->movementSelection.draggedTilesCount; ++i) {
			GridCoords startCoords = world->movementSelection.draggedTiles[i-1];
			GridCoords endCoords = world->movementSelection.draggedTiles[i];
			int32_t lineThickness = max(1, world->level.tileSize / 10);
			int32_t halfTileSize = world->level.tileSize/2;
			DrawLineEx(
				(Vector2){ startCoords.x * world->level.tileSize + halfTileSize, startCoords.y * world->level.tileSize + halfTileSize },
				(Vector2){ endCoords.x * world->level.tileSize + halfTileSize, endCoords.y * world->level.tileSize + halfTileSize },
				lineThickness, lineColor);
			if (i != world->movementSelection.draggedTilesCount-1) {
				GridCoords nextCoords = world->movementSelection.draggedTiles[i+1];
				if (startCoords.x != nextCoords.x && startCoords.y != nextCoords.y) {
					
					// startCoords and nextCoords are diagonal from each other, so we draw a pixel at the corner to make the line look continuous
					int32_t cornerPixelXOffset;
					int32_t cornerPixelYOffset;
					if (startCoords.x-1 == endCoords.x) {
						cornerPixelXOffset = (nextCoords.x > endCoords.x) ? -2 : 1;
						cornerPixelYOffset = (nextCoords.y > endCoords.y) ? 1 : -2;
					} else if (startCoords.y-1 == endCoords.y) {
						cornerPixelXOffset = (nextCoords.x > endCoords.x) ? 1 : -2;
						cornerPixelYOffset = (nextCoords.y > endCoords.y) ? -2 : 1;
					} else {
						cornerPixelXOffset = (nextCoords.x > endCoords.x) ? 1 : -2;
						cornerPixelYOffset = (nextCoords.y > endCoords.y) ? 1 : -2;
					}
					
					DrawPixel(endCoords.x * world->level.tileSize + halfTileSize + cornerPixelXOffset, endCoords.y * world->level.tileSize + halfTileSize + cornerPixelYOffset, lineColor); // Draw a pixel at the corner to make the line look continuous
				}
			}
		}
	}
	
	GridCoords lastDraggedCoords = world->movementSelection.draggedTiles[world->movementSelection.draggedTilesCount-1];
	int32_t quarterTileSize = world->level.tileSize/4;
	DrawRectangle(lastDraggedCoords.x*world->level.tileSize+quarterTileSize, lastDraggedCoords.y*world->level.tileSize+quarterTileSize, world->level.tileSize/2, world->level.tileSize/2, lineColor);
	
}
