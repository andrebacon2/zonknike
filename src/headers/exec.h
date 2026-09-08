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
	bool displayVersionInformation;
	bool displayDebugInformation;
	bool displayFps;
	bool showFilmGrain;
	bool windowResizingEnabled;
	
} Settings;

#define NUM_OF_INFOBOX_ICONS 6

typedef struct Palette {
	Texture atlas;
	Rectangle tileRects[NUM_OF_TILE_TYPES];
	Rectangle wallRects[16]; // 16 wall orientations
	Rectangle darkTileSelectionRect;
	Rectangle lightTileSelectionRect;
	Rectangle infoBoxTileSelectionRect;
	Rectangle treeRect;
	Rectangle infoBoxIconRects[NUM_OF_INFOBOX_ICONS];
	Rectangle pieceAnimationRects[4][3][4][13]; // [pieceType][state][direction][frame]
	Rectangle finderAnimationRects[5][16]; // [finderType][frame]
	Rectangle pieceUiFrameRect;
	Rectangle charaPortraitRects[4];
	Rectangle movementPointRect;
	Rectangle actionPointRect;
	Rectangle movementPointUsedRect;
	Rectangle actionPointUsedRect;
	Rectangle healthPointRect;
	Rectangle healthPointEmptyRect;
	Rectangle chargeRect;
	Rectangle outOfMovementPointsRect;
	Rectangle outOfActionPointsRect;
	int32_t fontDefaultSize;
	Font font;
} Palette;

#endif /* EXEC_H_ */
