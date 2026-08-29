/*
 * exec.h
 *
 *  Created on: Aug 27, 2026
 *      Author: andre
 */

#ifndef EXEC_H_
#define EXEC_H_

#include <raylib.h>
#include <stdint.h>

#define KEYBOARD_INPUT_BUFFER_MAX_SIZE 8
#define NUM_OF_MOUSE_BUTTONS 3

#define NUM_OF_TILE_TYPES 17

#define KONIKE_COLOR ((Color){ 22, 22, 22, 255 })

typedef struct InputData {
	KeyboardKey keyboardPressedBuffer[KEYBOARD_INPUT_BUFFER_MAX_SIZE];
	KeyboardKey keyboardPressedRepeatBuffer[KEYBOARD_INPUT_BUFFER_MAX_SIZE];
	KeyboardKey keyboardHeldBuffer[KEYBOARD_INPUT_BUFFER_MAX_SIZE];
	KeyboardKey keyboardReleasedBuffer[KEYBOARD_INPUT_BUFFER_MAX_SIZE];
	long double deltaTime;
	Vector2 mousePosition;
	Vector2 mouseDelta;
	bool mouseButtonPressed[NUM_OF_MOUSE_BUTTONS];
	bool mouseButtonHeld[NUM_OF_MOUSE_BUTTONS];
	bool mouseButtonReleased[NUM_OF_MOUSE_BUTTONS];
	float mouseWheelDelta;
} InputData;

typedef struct WindowProperties {
	int32_t width;
	int32_t height;
	int32_t targetFps;
	char title[128];
} WindowProperties;

typedef struct Settings {
	
	WindowProperties windowProperties;
	int32_t logLevel;
	uint8_t uiScale;
	
	bool moonwalkingModeEnabled;
	bool useProgrammerNumbersInInfoBox;
	
} Settings;

#define NUM_OF_INFOBOX_ICONS 6

typedef struct PieceAnimationTextures {
	Texture *idleFrames[4]; // 0 = north, 1 = east, 2 = south, 3 = west
	Texture *walkFrames[2][4]; // [frame][direction]
	Texture *hurtFrames[4]; // 0 = north, 1 = east, 2 = south, 3 = west
} PieceAnimationTextures;

typedef struct Palette {
	Texture tileTextures[NUM_OF_TILE_TYPES];
	Texture wallTextures[16]; // 16 wall orientations
	Texture tileSelectionTextures[2];
	Texture infoBoxIconTextures[NUM_OF_INFOBOX_ICONS];
	Texture treeTexture;
	Texture infoBoxTileSelectionTexture;
	PieceAnimationTextures pieceAnimationTextures[4];
	Font font;
	int32_t fontDefaultSize;
} Palette;

InputData getInput();

Palette loadPalette(const char** tileLocations, const char* wallLocation, 
	const char** tileSelectionLocations, const char* treeLocation,
	const char** infoBoxIconLocations, const char* infoBoxTileSelectionLocation,
	 const char* fontLocation, int32_t fontDefaultSize,
	 const char** pieceAnimationLocations);
void unloadPalette(Palette *palette);

void checkWindowResize(WindowProperties *props);
void updateWindowPropertiesWidth(WindowProperties *props, int32_t newWidth);
void updateWindowPropertiesHeight(WindowProperties *props, int32_t newHeight);
void updateWindowPropertiesDimensions(WindowProperties *props, int32_t newWidth, int32_t newHeight);
void updateWindowPropertiesTargetFps(WindowProperties *props, int32_t newTargetFps);
void updateWindowPropertiesTitle(WindowProperties *props, const char *newWindowTitle);

#endif /* EXEC_H_ */
