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
#include "exec.h"
#include "game.h"
#include "utils.h"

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

Palette loadPalette(const char** tileLocations, const char* wallLocation, 
	const char** tileSelectionLocations, const char* treeLocation,
	const char** infoBoxIconLocations, const char* infoBoxTileSelectionLocation,
	 const char* fontLocation, int32_t fontDefaultSize,
	 const char** pieceAnimationLocations) {
	// Load textures for each tile type
	Palette palette = {
		.tileTextures = {
			[TILE_TYPE_GRASS] = LoadTexture(tileLocations[TILE_TYPE_GRASS]),
			[TILE_TYPE_COBBLESTONE] = LoadTexture(tileLocations[TILE_TYPE_COBBLESTONE]),
			[TILE_TYPE_REDBRICK] = LoadTexture(tileLocations[TILE_TYPE_REDBRICK]),
			[TILE_TYPE_STONE_BRICK] = LoadTexture(tileLocations[TILE_TYPE_STONE_BRICK]),
			[TILE_TYPE_HARDWOOD] = LoadTexture(tileLocations[TILE_TYPE_HARDWOOD]),
			[TILE_TYPE_CONCRETE] = LoadTexture(tileLocations[TILE_TYPE_CONCRETE]),
			[TILE_TYPE_RED_LINOLEUM] = LoadTexture(tileLocations[TILE_TYPE_RED_LINOLEUM]),
			[TILE_TYPE_GREEN_LINOLEUM] = LoadTexture(tileLocations[TILE_TYPE_GREEN_LINOLEUM]),
			[TILE_TYPE_BLUE_LINOLEUM] = LoadTexture(tileLocations[TILE_TYPE_BLUE_LINOLEUM]),
			[TILE_TYPE_PURPLE_LINOLEUM] = LoadTexture(tileLocations[TILE_TYPE_PURPLE_LINOLEUM]),
			[TILE_TYPE_IMPASSABLE_GRASS] = LoadTexture(tileLocations[TILE_TYPE_IMPASSABLE_GRASS]),
			[TILE_TYPE_TREE] = LoadTexture(tileLocations[TILE_TYPE_TREE]),
			[TILE_TYPE_VOID] = LoadTexture(tileLocations[TILE_TYPE_VOID]),
			[TILE_TYPE_WOOD_WALL] = LoadTexture(tileLocations[TILE_TYPE_WOOD_WALL]),
			[TILE_TYPE_STEEL_WALL] = LoadTexture(tileLocations[TILE_TYPE_STEEL_WALL]),
			[TILE_TYPE_WOOD_SIDING] = LoadTexture(tileLocations[TILE_TYPE_WOOD_SIDING])
		},
		.tileSelectionTextures = {
			[0] = LoadTexture(tileSelectionLocations[0]),
			[1] = LoadTexture(tileSelectionLocations[1])
		},
		.treeTexture = LoadTexture(treeLocation),
		.infoBoxTileSelectionTexture = LoadTexture(infoBoxTileSelectionLocation),
		.infoBoxIconTextures = {
			[INFOBOX_ICON_DRAG] = LoadTexture(infoBoxIconLocations[INFOBOX_ICON_DRAG]),
			[INFOBOX_ICON_LOCATION] = LoadTexture(infoBoxIconLocations[INFOBOX_ICON_LOCATION]),
			[INFOBOX_ICON_GRIDCOORDS] = LoadTexture(infoBoxIconLocations[INFOBOX_ICON_GRIDCOORDS]),
			[INFOBOX_ICON_IMPASSABLE] = LoadTexture(infoBoxIconLocations[INFOBOX_ICON_IMPASSABLE]),
			[INFOBOX_ICON_LOCKED] = LoadTexture(infoBoxIconLocations[INFOBOX_ICON_LOCKED]),
			[INFOBOX_ICON_PIECE] = LoadTexture(infoBoxIconLocations[INFOBOX_ICON_PIECE])
		},
		.font = LoadFont(fontLocation),
		.fontDefaultSize = fontDefaultSize
	};
	
	char wallLocationPath[64];
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/0000.png", wallLocation);
	palette.wallTextures[0] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/0001.png", wallLocation);
	palette.wallTextures[1] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/0010.png", wallLocation);
	palette.wallTextures[2] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/0011.png", wallLocation);
	palette.wallTextures[3] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/0100.png", wallLocation);
	palette.wallTextures[4] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/0101.png", wallLocation);
	palette.wallTextures[5] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/0110.png", wallLocation);
	palette.wallTextures[6] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/0111.png", wallLocation);
	palette.wallTextures[7] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/1000.png", wallLocation);
	palette.wallTextures[8] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/1001.png", wallLocation);
	palette.wallTextures[9] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/1010.png", wallLocation);
	palette.wallTextures[10] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/1011.png", wallLocation);
	palette.wallTextures[11] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/1100.png", wallLocation);
	palette.wallTextures[12] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/1101.png", wallLocation);
	palette.wallTextures[13] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/1110.png", wallLocation);
	palette.wallTextures[14] = LoadTexture(wallLocationPath);
	snprintf(wallLocationPath, sizeof(wallLocationPath), "%s/1111.png", wallLocation);
	palette.wallTextures[15] = LoadTexture(wallLocationPath);
	
	for (int i = 0; i < 4; ++i) {
		char pieceAnimationPath[64];
		for (int j = 0; j < 4; ++j) {
			char cardinal[6];
			switch (j) {
				case 0:
					strcpy(cardinal, "North");
					break;
				case 1:
					strcpy(cardinal, "East");
					break;
				case 2:
					strcpy(cardinal, "South");
					break;
				case 3:
				default:
					strcpy(cardinal, "West");
					break;
			}
			palette.pieceAnimationTextures[i].idleFrames[j] = (Texture*)ugh_malloc(sizeof(Texture)*12);
			for (int k = 0; k < 12; ++k) {
				snprintf(pieceAnimationPath, sizeof(pieceAnimationPath), "%s/Idle/%s/%d.png", pieceAnimationLocations[i], cardinal, k);
				palette.pieceAnimationTextures[i].idleFrames[j][k] = LoadTexture(pieceAnimationPath);
			}
			palette.pieceAnimationTextures[i].hurtFrames[j] = (Texture*)ugh_malloc(sizeof(Texture)*12);
			for (int k = 0; k < 12; ++k) {
				snprintf(pieceAnimationPath, sizeof(pieceAnimationPath), "%s/Hurt/%s/%d.png", pieceAnimationLocations[i], cardinal, k);
				palette.pieceAnimationTextures[i].hurtFrames[j][k] = LoadTexture(pieceAnimationPath);
			}
		}
	}
	return palette;
}

void unloadPalette(Palette *palette) {
	assert(palette != NULL && "Palette pointer cannot be NULL");
	for (int i = 0; i < NUM_OF_TILE_TYPES; ++i) {
		UnloadTexture(palette->tileTextures[i]);
	}
	for (int i = 0; i < 16; ++i) {
		UnloadTexture(palette->wallTextures[i]);
	}
	for (int i = 0; i < 2; ++i) {
		UnloadTexture(palette->tileSelectionTextures[i]);
	}
	for (int i = 0; i < NUM_OF_INFOBOX_ICONS; ++i) {
		UnloadTexture(palette->infoBoxIconTextures[i]);
	}
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			for (int k = 0; k < 12; ++k) {
				UnloadTexture(palette->pieceAnimationTextures[i].idleFrames[j][k]);
				UnloadTexture(palette->pieceAnimationTextures[i].hurtFrames[j][k]);
			}
			free(palette->pieceAnimationTextures[i].idleFrames[j]);
			free(palette->pieceAnimationTextures[i].hurtFrames[j]);
		}
	}
	UnloadTexture(palette->treeTexture);
	UnloadFont(palette->font);
}

void checkWindowResize(WindowProperties *props) {
	assert(props != NULL && "WindowProperties pointer cannot be NULL");
	if (IsWindowResized()) {
		int32_t newWidth = GetScreenWidth();
		int32_t newHeight = GetScreenHeight();
		updateWindowPropertiesDimensions(props, newWidth, newHeight);
	}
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
