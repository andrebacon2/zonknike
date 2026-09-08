/*
 * ui.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#include "headers/exec.h"
#include "headers/game.h"
#include "headers/saved.h"
#include <raylib.h>
#include <stdint.h>
#include <stdio.h>

static void drawMovementAndActionPointsUiFrame(const Palette *palette, const Settings *settings, const Piece *piece, const int32_t x, const int32_t y) {
	int32_t prevPointsWidth = 0;
	for (uint8_t j = 0; j < piece->chara->maxMovementPoints; ++j) {
		Rectangle movementPointRect = j < piece->currentMovementPoints ? palette->movementPointRect : palette->movementPointUsedRect;
		DrawTexturePro(palette->atlas, movementPointRect, 
		(Rectangle){
			x + (105*settings->uiScale) + prevPointsWidth,
			y + 56*settings->uiScale,
			8*settings->uiScale,
			12*settings->uiScale
		},
		(Vector2){ 0, 0 }, 0, WHITE);
		prevPointsWidth += 11*settings->uiScale;
	}
	for (uint8_t j = 0; j < piece->chara->maxActionPoints; ++j) {
		Rectangle actionPointRect = j < piece->currentActionPoints ? palette->actionPointRect : palette->actionPointUsedRect;
		DrawTexturePro(palette->atlas, actionPointRect, 
		(Rectangle){
			x + (105*settings->uiScale) + prevPointsWidth,
			y + 56*settings->uiScale,
			8*settings->uiScale,
			12*settings->uiScale
		},
		(Vector2){ 0, 0 }, 0, WHITE);
		prevPointsWidth += 11*settings->uiScale;
	}
}

static void drawHealthBarUiFrame(const Palette *palette, const Settings *settings, const Piece *piece, const int32_t x, const int32_t y) {
	for (uint8_t j = 0; j < piece->chara->maxHealth; ++j) {
		Rectangle healthPointRect = j < piece->currentHealth ? palette->healthPointRect : palette->healthPointEmptyRect;
		DrawTexturePro(palette->atlas, healthPointRect, 
		(Rectangle){
			x + (104*settings->uiScale) + (j*11*settings->uiScale),
			y + 85*settings->uiScale,
			10*settings->uiScale,
			10*settings->uiScale
		},
		(Vector2){ 0, 0 }, 0, WHITE);
	}
}

static void drawChargeCount(const Palette *palette, const Settings *settings, const Piece *piece, const int32_t x, const int32_t y) {
	
	DrawTexturePro(palette->atlas, palette->chargeRect, 
		(Rectangle){
			x + (104*settings->uiScale),
			y + 71*settings->uiScale,
			10*settings->uiScale,
			10*settings->uiScale
		}, 
		(Vector2){ 0, 0 }, 0, WHITE);
	char buffer[8];
	snprintf(buffer, sizeof(buffer), "x%d", piece->currentCharge);
	DrawTextEx(palette->font, buffer,
	(Vector2){ x + (112*settings->uiScale), y + 67*settings->uiScale },
	palette->fontDefaultSize*settings->uiScale, -1*settings->uiScale, BLACK);
	
}

void drawPieceUI(const GameWorld *world, const Palette *palette, const Settings *settings) {
	
	(void)world; // Suppress unused variable warning
	(void)palette; // Suppress unused variable warning
	(void)settings; // Suppress unused variable warning
	
	int32_t uiFrameWidth = palette->pieceUiFrameRect.width*settings->uiScale;
	int32_t uiFrameHeight = palette->pieceUiFrameRect.height*settings->uiScale;
	int32_t gapWidth = (settings->windowProperties.width-(world->level.numOfPieces*uiFrameWidth)) / (world->level.numOfPieces + 1);
	
	for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
		
		int32_t x = gapWidth + i * (uiFrameWidth + gapWidth);
		int32_t y = settings->windowProperties.height - uiFrameHeight - 10;
		
		// draw frame and portrait
		DrawTexturePro(palette->atlas, palette->pieceUiFrameRect, (Rectangle){ x, y, uiFrameWidth, uiFrameHeight }, (Vector2){ 0, 0 }, 0, WHITE);
		DrawTexturePro(palette->atlas, palette->charaPortraitRects[i], (Rectangle){ x, y, 100*settings->uiScale, 100*settings->uiScale }, (Vector2){ 0, 0 }, 0, WHITE);
		
		// draw name and initial
		char buffer[sizeof(world->level.pieces[i].chara->name)+3];
		snprintf(buffer, sizeof(buffer), "%s %c.", world->level.pieces[i].chara->name, world->level.pieces[i].chara->initial);
		int32_t halfTextWidth = MeasureTextEx(palette->font, buffer, palette->fontDefaultSize*settings->uiScale, -1*settings->uiScale).x / 2;
		DrawTextEx(palette->font, buffer,
		(Vector2){ x + (132*settings->uiScale)-halfTextWidth, y + 37*settings->uiScale },
		palette->fontDefaultSize*settings->uiScale, -1*settings->uiScale, BLACK);
		
		// hline under name
		DrawRectangle(x + (103*settings->uiScale), y + 52*settings->uiScale, 56*settings->uiScale, 1*settings->uiScale, (Color){ 64, 64, 64, 255 });
		
		// draw movement and action points
		drawMovementAndActionPointsUiFrame(palette, settings, &world->level.pieces[i], x, y);
		
		drawChargeCount(palette, settings, &world->level.pieces[i], x, y+3);
		
		drawHealthBarUiFrame(palette, settings, &world->level.pieces[i], x, y+2);
		
	}
	
}
