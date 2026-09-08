/*
 * exec.c
 *
 *  Created on: Aug 27, 2026
 *      Author: andre
 */

#include <raylib.h>
#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "headers/exec.h"
#include "headers/safeload.h"
#include "headers/utils.h"

InputData getInput() {
	
	InputData inputData = {0};
	
	// keyboard input
	size_t pressedCount = 0;
	size_t pressedRepeatCount = 0;
	size_t heldCount = 0;
	size_t releasedCount = 0;
	for (int i = 0; i < 348; ++i) { // 348 is max
		if (IsKeyPressed(i)) {
			if (pressedCount < KEYBOARD_INPUT_BUFFER_MAX_SIZE) {
				inputData.keyboardPressedBuffer[pressedCount++] = i;
			}
		}
		if (IsKeyPressedRepeat(i)) {
			if (pressedRepeatCount < KEYBOARD_INPUT_BUFFER_MAX_SIZE) {
				inputData.keyboardPressedRepeatBuffer[pressedRepeatCount++] = i;
			}
		}
		if (IsKeyDown(i)) {
			if (heldCount < KEYBOARD_INPUT_BUFFER_MAX_SIZE) {
				inputData.keyboardHeldBuffer[heldCount++] = i;
			}
		}
		if (IsKeyReleased(i)) {
			if (releasedCount < KEYBOARD_INPUT_BUFFER_MAX_SIZE) {
				inputData.keyboardReleasedBuffer[releasedCount++] = i;
			}
		}
	}
	inputData.keyboardPressedBuffer[pressedCount] = KEY_NULL;
	inputData.keyboardPressedRepeatBuffer[pressedRepeatCount] = KEY_NULL;
	inputData.keyboardHeldBuffer[heldCount] = KEY_NULL;
	inputData.keyboardReleasedBuffer[releasedCount] = KEY_NULL;
	
	// mouse input
	inputData.mouseButtonPressed[MOUSE_BUTTON_LEFT] = (bool)IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
	inputData.mouseButtonPressed[MOUSE_BUTTON_RIGHT] = (bool)IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
	inputData.mouseButtonPressed[MOUSE_BUTTON_MIDDLE] = (bool)IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE);
	inputData.mouseButtonHeld[MOUSE_BUTTON_LEFT] = (bool)IsMouseButtonDown(MOUSE_BUTTON_LEFT);
	inputData.mouseButtonHeld[MOUSE_BUTTON_RIGHT] = (bool)IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
	inputData.mouseButtonHeld[MOUSE_BUTTON_MIDDLE] = (bool)IsMouseButtonDown(MOUSE_BUTTON_MIDDLE);
	inputData.mouseButtonReleased[MOUSE_BUTTON_LEFT] = (bool)IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
	inputData.mouseButtonReleased[MOUSE_BUTTON_RIGHT] = (bool)IsMouseButtonReleased(MOUSE_BUTTON_RIGHT);
	inputData.mouseButtonReleased[MOUSE_BUTTON_MIDDLE] = (bool)IsMouseButtonReleased(MOUSE_BUTTON_MIDDLE);
	
	// miscellaneous input
	inputData.mousePosition = GetMousePosition();
	inputData.mouseDelta = GetMouseDelta();
	inputData.mouseWheelDelta = GetMouseWheelMove();
	inputData.deltaTime = (long double)GetFrameTime();
	
	return inputData;
	
}

#define INFOBOX_ICON_SIZE 8
#define PORTRAIT_SIZE 100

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
) {
	
	Palette *palette = (Palette*)ugh_malloc(sizeof(Palette));
	
	palette->atlas = ugh_loadTexture(atlasPath);
	LoadTexture(atlasPath);
	// tiles
	for (int i = 0; i < NUM_OF_TILE_TYPES; ++i) {
		palette->tileRects[i] = (Rectangle){
			.x = tilesStart.x + (i*tileSize),
			.y = tilesStart.y,
			.width = tileSize,
			.height = tileSize
		};
	}
	
	// walls
	for (int i = 0; i < 16; ++i) {
		palette->wallRects[i] = (Rectangle){
			.x = wallsStart.x + (i*tileSize),
			.y = wallsStart.y,
			.width = tileSize,
			.height = tileSize*2
		};
	}
	
	// selections
	palette->darkTileSelectionRect = (Rectangle){
		.x = tileSelectionStart.x,
		.y = tileSelectionStart.y,
		.width = tileSize,
		.height = tileSize
	};
	palette->lightTileSelectionRect = (Rectangle){
		.x = tileSelectionStart.x + tileSize,
		.y = tileSelectionStart.y,
		.width = tileSize,
		.height = tileSize
	};
	palette->infoBoxTileSelectionRect = (Rectangle){
		.x = tileSelectionStart.x + (2*tileSize),
		.y = tileSelectionStart.y,
		.width = tileSize,
		.height = tileSize
	};
	
	// tree
	palette->treeRect = (Rectangle){
		.x = tree.x,
		.y = tree.y,
		.width = tileSize,
		.height = tileSize*2
	};
	
	// info box icons
	for (int i = 0; i < NUM_OF_INFOBOX_ICONS; ++i) {
		palette->infoBoxIconRects[i] = (Rectangle){
			.x = infoBoxIconStart.x + (i*INFOBOX_ICON_SIZE),
			.y = infoBoxIconStart.y,
			.width = INFOBOX_ICON_SIZE,
			.height = INFOBOX_ICON_SIZE
		};
	}
	
	// load piece animation rects
	for (int pieceType = 0; pieceType < 4; ++pieceType) {
		for (int state = 0; state < 3; ++state) {
			for (int direction = 0; direction < 4; ++direction) {
				for (int frame = 0; frame < 15; ++frame) {
					palette->pieceAnimationRects[pieceType][state][direction][frame] = (Rectangle){
						.x = pieceAnimationsStart[pieceType].x + (frame*tileSize),
						.y = pieceAnimationsStart[pieceType].y + (state*tileSize*4) + (direction*tileSize),
						.width = tileSize,
						.height = tileSize
					};
				}
			}
		}
	}
	
	//TODO: load finder animation rects
	(void)finderAnimationsStart; // Suppress unused variable warning
	
	// piece UI frame
	palette->pieceUiFrameRect = (Rectangle){
		.x = pieceUiFrame.x,
		.y = pieceUiFrame.y,
		164,
		112
	};
	
	// chara portraits
	for (int i = 0; i < 4; ++i) {
		palette->charaPortraitRects[i] = (Rectangle){
			.x = charaPortraits[i].x,
			.y = charaPortraits[i].y,
			.width = PORTRAIT_SIZE,
			.height = PORTRAIT_SIZE
		};
	}
	
	// movement and action points
	palette->movementPointRect = (Rectangle){
		.x = movementPoints.x,
		.y = movementPoints.y,
		.width = 8,
		.height = 12
	};
	palette->actionPointRect = (Rectangle){
		.x = actionPoints.x,
		.y = actionPoints.y,
		.width = 8,
		.height = 12
	};
	palette->movementPointUsedRect = (Rectangle){
		.x = movementPoints.x,
		.y = movementPoints.y+12,
		.width = 8,
		.height = 12
	};
	palette->actionPointUsedRect = (Rectangle){
		.x = actionPoints.x,
		.y = actionPoints.y+12,
		.width = 8,
		.height = 12
	};
	
	// health points
	palette->healthPointRect = (Rectangle){
		.x = healthPoints.x,
		.y = healthPoints.y,
		.width = 10,
		.height = 10
	};
	palette->healthPointEmptyRect = (Rectangle){
		.x = healthPoints.x+10,
		.y = healthPoints.y,
		.width = 10,
		.height = 10
	};
	
	//charge rect
	palette->chargeRect = (Rectangle){
		.x = chargeRect.x,
		.y = chargeRect.y,
		.width = 10,
		.height = 10
	};
	
	palette->outOfMovementPointsRect = (Rectangle){
		.x = outOfMovementPointsStart.x,
		.y = outOfMovementPointsStart.y,
		.width = 7,
		.height = 8
	};
	
	palette->outOfActionPointsRect = (Rectangle){
		.x = outOfActionPointsStart.x,
		.y = outOfActionPointsStart.y,
		.width = 7,
		.height = 8
	};
		
	// font
	palette->font = ugh_loadFont(fontPath);
	assert(IsFontValid(palette->font) && "Failed to load font!");
	palette->fontDefaultSize = fontDefaultSize;
	
	return palette;
	
}

void unloadPalette(Palette *palette) {
	assert(palette != NULL && "Palette pointer cannot be NULL");
	UnloadTexture(palette->atlas);
	UnloadFont(palette->font);
	free(palette);
}

void updateWindowPropertiesWidth(WindowProperties *props, int32_t newWidth) {
	assert(props != NULL && "WindowProperties pointer cannot be NULL");
	assert(newWidth > 0 && "New width must be greater than 0");
	props->width = newWidth;
}

void updateWindowPropertiesHeight(WindowProperties *props, int32_t newHeight) {
	assert(props != NULL && "WindowProperties pointer cannot be NULL");
	assert(newHeight > 0 && "New height must be greater than 0");
	props->height = newHeight;
}

void updateWindowPropertiesDimensions(WindowProperties *props, int32_t newWidth, int32_t newHeight) {
	assert(props != NULL && "WindowProperties pointer cannot be NULL");
	assert(newWidth > 0 && "New width must be greater than 0");
	assert(newHeight > 0 && "New height must be greater than 0");
	props->width = newWidth;
	props->height = newHeight;
}

void updateWindowPropertiesTargetFps(WindowProperties *props, int32_t newTargetFps) {
	assert(props != NULL && "WindowProperties pointer cannot be NULL");
	props->targetFps = newTargetFps;
	SetTargetFPS(props->targetFps);
}

void updateWindowPropertiesTitle(WindowProperties *props, const char *newWindowTitle) {
	assert(props != NULL && "WindowProperties pointer cannot be NULL");
	assert(newWindowTitle != NULL && "New window title pointer cannot be NULL");
	assert(strlen(newWindowTitle) < sizeof(props->title) && "New window title is too long");
	assert(strlen(newWindowTitle) > 0 && "New window title cannot be empty");
	strncpy(props->title, newWindowTitle, sizeof(props->title));
	SetWindowTitle(props->title);
}

void checkWindowResize(WindowProperties *props) {
	assert(props != NULL && "WindowProperties pointer cannot be NULL");
	if (IsWindowResized()) {
		int32_t newWidth = GetScreenWidth();
		int32_t newHeight = GetScreenHeight();
		updateWindowPropertiesDimensions(props, newWidth, newHeight);
	}
}
