/*
 * title.h
 *
 *  Created on: Aug 27, 2026
 *      Author: andre
 */

#ifndef TITLE_H_
#define TITLE_H_

#include "exec.h"
#include <raylib.h>
#include <stdint.h>

typedef enum FallingObjectType {
	FALLING_OBJECT_RED,
	FALLING_OBJECT_GREEN,
	FALLING_OBJECT_BLUE,
	FALLING_OBJECT_PURPLE,
	FALLING_OBJECT_SPECIAL,
} FallingObjectType;

typedef struct FallingObject {
	FallingObjectType type;
	Vector2 position;
	Vector2 velocity;
	float rotation;
	int8_t rotationDirection; // 1 for clockwise, -1 for counter-clockwise
	bool enabled;
} FallingObject;

typedef struct TitleScreen {
	FallingObject fallingObjects[32];
	Texture logo;
} TitleScreen;

void drawTitleScreen(const TitleScreen *titleScreen, const InputData *input, const Settings *settings);
void updateTitleScreen(TitleScreen *titleScreen, const InputData *input, const Settings *settings);
void destroyTitleScreen(TitleScreen *titleScreen);

#endif /* TITLE_H_ */
