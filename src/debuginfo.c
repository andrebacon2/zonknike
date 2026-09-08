/*
 * debuginfo.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */
 

#include <stdio.h>
#include <stdint.h>
#include <raylib.h>
#include "headers/exec.h"
#include "headers/game.h"
#include "headers/saved.h"

void displayVersionInformation(const Settings *settings) {
	if (settings->displayVersionInformation) {
		char buffer[64];
		snprintf(buffer, sizeof(buffer), "Konike v%s", "3.0.0");
		DrawText(buffer, 4, 4+(settings->displayFps*20), 20, WHITE);
	}	
}

void displayDebugInformation(const GameWorld *world, const SavedFile *savedFile, const InputData *input, const Settings *settings) {
	
	(void)world; // Suppress unused variable warning
	(void)input; // Suppress unused variable warning
	(void)settings; // Suppress unused variable warning
	
	if (!settings->displayDebugInformation) return;
	
	int32_t lineHeight = 20;
	int32_t currentY = 4+(settings->displayVersionInformation*lineHeight)+(settings->displayFps*lineHeight);
	
	char buffer[64];
	
	snprintf(buffer, sizeof(buffer), "Level: %s", world->level.name);
	DrawText(buffer, 4, currentY, 20, WHITE);
	currentY += lineHeight;
	
	snprintf(buffer, sizeof(buffer), "Camera pos: (%.2f, %.2f)", world->camera.target.x, world->camera.target.y);
	DrawText(buffer, 4, currentY, 20, WHITE);
	currentY += lineHeight+2;
	
	snprintf(buffer, sizeof(buffer), "uiScale: %d | Camera zoom: %d", settings->uiScale, (int32_t)world->camera.zoom);
	DrawText(buffer, 4, currentY, 20, WHITE);
	currentY += lineHeight;
	
	snprintf(buffer, sizeof(buffer), "File #: %d | Playtime: %Lf", savedFile->saveFileNumber, savedFile->playtimeSeconds);
	DrawText(buffer, 4, currentY, 20, WHITE);
	currentY += lineHeight;

}

void drawFilmGrain(const Settings *settings) {
	
	if (!settings->showFilmGrain) return;
	
	int32_t grainWidth = settings->windowProperties.width/5;
	int32_t grainHeight = settings->windowProperties.height/5;
	
	static const Color filmGrainColor = { 255, 255, 255, 16 };
	for (int32_t i = 0; i < grainWidth; ++i) {
		for (int32_t j = 0; j < grainHeight; ++j) {
			if (GetRandomValue(0, 100) < 1) { // 1% chance to draw a pixel
				DrawRectangle(i*5, j*5, 5, 5, filmGrainColor);
			}
		}
	}
	
}
