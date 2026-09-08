/*
 * title.c
 *
 *  Created on: Aug 27, 2026
 *      Author: andre
 */

#include "headers/title.h"
#include "headers/safeload.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

TitleScreen createTitleScreen(const char *logoPath, const uint32_t fallingObjectSeed) {
	
	TitleScreen titleScreen = {0};
	
	titleScreen.logo = ugh_loadTexture(logoPath);
	
	srand(fallingObjectSeed); // Seed the random number generator for falling objects
	
	// likely redundant, but just to be safe, initialize all falling objects to disabled
	for (size_t i = 0; i < sizeof(titleScreen.fallingObjects)/sizeof(titleScreen.fallingObjects[0]); ++i) {
		titleScreen.fallingObjects[i].enabled = false;
	}
	
	return titleScreen;
	
}

void drawTitleScreen(const TitleScreen *titleScreen, const InputData *input, const Settings *settings) {
	
	assert(titleScreen != NULL && "TitleScreen pointer cannot be NULL");
	assert(settings != NULL && "WindowProperties pointer cannot be NULL");
	
	ClearBackground(KONIKE_COLOR);
	
	(void)titleScreen;
	(void)input;
	(void)settings;
	
	return; // TODO: implement title screen drawing
	
}

void updateTitleScreen(TitleScreen *titleScreen, const InputData *input, const Settings *settings) {
	
	assert(titleScreen != NULL && "TitleScreen pointer cannot be NULL");
	assert(input != NULL && "InputData pointer cannot be NULL");
	assert(settings != NULL && "Settings pointer cannot be NULL");
	
	(void)titleScreen;
	(void)input;
	(void)settings;
	
	return; // TODO: implement title screen update logic
	
}

void destroyTitleScreen(TitleScreen *titleScreen) {
	
	assert(titleScreen != NULL && "TitleScreen pointer cannot be NULL");
	
	(void)titleScreen;
	
	return; // TODO: implement title screen destruction logic
	
}
