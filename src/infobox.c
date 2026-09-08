/*
 * infobox.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */



#include "headers/infobox.h"
#include "headers/exec.h"
#include "headers/game.h"
#include "headers/saved.h"
#include "headers/utils.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>

// ------------------------------------------------------------------------------------
// InfoBoxBlock creation functions
// ------------------------------------------------------------------------------------

static InfoBoxBlock createUnknownInfoBoxBlock(const GridCoords coords) {
	
	static const char *unknownStrings[] = {
		"", // Empty string for index 0, is "randomized" by the coords to create a unique string
		"!",
		"The silence eats away at your mind.",
		"Your fate awaits.",
		"You shiver. It's too cold.",
		"You feel your memories fading away...",
		"It is so, so, so, so dark.",
		"You feel a presence, but you cannot see it.",
		"You hunger for what you cannot know.",
		"The light in your mind flickers and dies.",
		"A cacophony of regrets pour forth.",
		"Nothing. Nothing. Nothing.",
		"ERROR: java.lang.NullPointerException",
		"The wind howls.",
		"It's all so fleeting, isn't it?",
		"Our poor daughter...",
		"But nobody came...",
		"It calls out to a name you cannot bear...",
		"You are not alone, but you are alone.",
		"It is not safe to turn off your computer.",
		"It doesn't matter any more. It never did.",
		"Who are you?",
		"The night is long.",
		"Cold to the touch.",
		"You would not be the last to die here."
	};
	static const uint8_t numOfUnknownStrings = 25;
	
	uint32_t coordsInt = (uint32_t)(coords.x << 16);
	coordsInt |= (coords.y & 0xFFFF);
	srand(coordsInt); // Seed the random number generator with the coordinates
	int32_t sum = rand();
	
	InfoBoxBlock block = {0};
	block.type = INFOBOX_BLOCK_TEXT;
	block.icon = INFOBOX_ICON_LOCATION;
	size_t index = (size_t)abs(sum % numOfUnknownStrings);
	if (index != 0) {
		strncpy(block.textBlock.text, unknownStrings[index], sizeof(block.textBlock.text)-1);
		return block;
	} else {
		char str[13] = {0};
		for (size_t i = 0; i < sizeof(str)-1; ++i) {
			do  {
				sum = rand();
			} while (!ispunct((char)(sum % 256)));
			str[i] = (char)(sum % 256);
		}
		strncpy(block.textBlock.text, str, sizeof(block.textBlock.text));
		return block;
	}
	
	
}
static InfoBoxBlock createLocationInfoBoxBlock(const GridCoords coords, const bool useProgrammerNumbers) {
	InfoBoxBlock block = {0};
	block.type = INFOBOX_BLOCK_TEXT;
	block.icon = INFOBOX_ICON_GRIDCOORDS;
	snprintf(block.textBlock.text, sizeof(block.textBlock.text), "Row: %d, Column: %d", coords.x+(useProgrammerNumbers?0:1), coords.y+(useProgrammerNumbers?0:1));
	return block;
}
static InfoBoxBlock createImpassableInfoBoxBlock() {
	InfoBoxBlock block = {0};
	block.type = INFOBOX_BLOCK_TEXT;
	block.icon = INFOBOX_ICON_IMPASSABLE;
	strncpy(block.textBlock.text, "Impassable!", sizeof(block.textBlock.text));
	return block;
}
static InfoBoxBlock createPieceInfoBoxBlock(const Piece *piece) {
	InfoBoxBlock block = {0};
	block.type = INFOBOX_BLOCK_TEXT;
	block.icon = INFOBOX_ICON_PIECE;
	snprintf(block.textBlock.text, sizeof(block.textBlock.text), "%s %c.", piece->chara->name, toupper(piece->chara->initial));
	return block;
}

// ------------------------------------------------------------------------------------
// InfoBox creation and management functions
// ------------------------------------------------------------------------------------

static InfoBox *createInfoBox(const Level *level, const GridCoords coords, const Settings *settings) {
	
	InfoBox *infoBox = (InfoBox*)ugh_malloc(sizeof(InfoBox));
	infoBox->blockNum = 0;
	infoBox->coords = coords;
	
	if (!isInBounds(level, coords.x, coords.y)) {
		infoBox->blocks[infoBox->blockNum++] = createUnknownInfoBoxBlock(coords);
		return infoBox;
	}
	
	Tile *tile = &lvl_arr(level, coords.x, coords.y);
	
	infoBox->blocks[infoBox->blockNum++] = createLocationInfoBoxBlock(coords, settings->useProgrammerNumbersInInfoBox);
	
	if (tile->impassable) {
		infoBox->blocks[infoBox->blockNum++] = createImpassableInfoBoxBlock();
	}
	for (uint8_t i = 0; i < level->numOfPieces; ++i) {
		const Piece *piece = &level->pieces[i];
		if (piece->coords.x == coords.x && piece->coords.y == coords.y) {
			infoBox->blocks[infoBox->blockNum++] = createPieceInfoBoxBlock(piece);
		}
	}
	
	assert(infoBox->blockNum <= MAX_INFOBOX_BLOCKS && "InfoBox has too many blocks");
	return infoBox;
	
}

void placeInfoBoxInWorld(GameWorld *world, const GridCoords coords, const Settings *settings, const bool forcePlace) {
	if (world->infoBox == NULL) {
		world->infoBox = createInfoBox(&world->level, coords, settings);
	} else {
		GridCoords infoBoxCoords = world->infoBox->coords;
		free(world->infoBox);
		if (forcePlace || (infoBoxCoords.x != coords.x || infoBoxCoords.y != coords.y)) {
			world->infoBox = createInfoBox(&world->level, coords, settings);
		} else {
			world->infoBox = NULL;
		}
	}
}

void changeInfoBoxVisibility(GameWorld *world, const InputData *input, const Settings *settings) {
	GridCoords mouseGridCoords = vector2ToGridCoords(GetScreenToWorld2D(input->mousePosition, world->camera), world->level.tileSize);
	if (input->mouseButtonPressed[MOUSE_BUTTON_RIGHT]) {
		placeInfoBoxInWorld(world, mouseGridCoords, settings, false);
	}
}

// ------------------------------------------------------------------------------------
// InfoBox drawing functions
// ------------------------------------------------------------------------------------

void drawInfoBoxSelection(const InfoBox *infoBox, const uint8_t tileSize, const Palette *palette) {
	if (infoBox == NULL) return;
	DrawTextureRec(palette->atlas, palette->infoBoxTileSelectionRect, (Vector2){ infoBox->coords.x * tileSize, infoBox->coords.y * tileSize }, WHITE);
}

void drawInfoBox(const InfoBox *infoBox, const uint8_t tileSize, const uint8_t uiScale, const Palette *palette, const Camera2D *camera) {
	
	if (infoBox == NULL) return;
	
	Vector2 infoBoxPosition = (Vector2){ infoBox->coords.x * tileSize + tileSize + 1, infoBox->coords.y * tileSize + tileSize + 1 };
	infoBoxPosition = GetWorldToScreen2D(infoBoxPosition, *camera);
	
	int32_t infoBoxWidth = 0;
	int32_t infoBoxHeight = 2*uiScale; // Start with a small height to account for padding
	int32_t heights[sizeof(infoBox->blocks)];
	for (size_t i = 0; i < infoBox->blockNum; ++i) {
		switch (infoBox->blocks[i].type) {
		case INFOBOX_BLOCK_TEXT: {
				Vector2 textSize = MeasureTextEx(palette->font, infoBox->blocks[i].textBlock.text, palette->fontDefaultSize*uiScale, -1*uiScale);
				textSize.x += (INFOBOX_ICON_SIZE + 7)*uiScale; // Add space for the icon and padding
				if (textSize.x > infoBoxWidth) {
					infoBoxWidth = (int32_t)(textSize.x+0.5f); // Round up to the nearest integer
				}
				heights[i] = ((int32_t)(textSize.y+0.5f))-(3*uiScale); // Round up to the nearest integer
				infoBoxHeight += heights[i];
			} break;
		default:
			assert(false && "Unknown InfoBoxBlockType");
			break;
		}
	}
	
	static const Color infoBoxBackgroundColor = { 96, 96, 96, 255 };
	static const Color infoBoxFadedTextColor = { 128+64, 128+64, 128+64, 255 };
	DrawRectangle(infoBoxPosition.x, infoBoxPosition.y, infoBoxWidth+(4*uiScale), infoBoxHeight+(4*uiScale), WHITE);
	DrawRectangle(infoBoxPosition.x+(2*uiScale), infoBoxPosition.y+(2*uiScale), infoBoxWidth, infoBoxHeight, infoBoxBackgroundColor);
	
	int currentY = infoBoxPosition.y;
	for (size_t i = 0; i < infoBox->blockNum; ++i) {
		switch (infoBox->blocks[i].type) {
		case INFOBOX_BLOCK_TEXT:
			DrawTexturePro(palette->atlas, palette->infoBoxIconRects[infoBox->blocks[i].icon], 
			(Rectangle){ infoBoxPosition.x+(4*uiScale), currentY+(4*uiScale), (INFOBOX_ICON_SIZE*uiScale), (INFOBOX_ICON_SIZE*uiScale) }, 
			(Vector2){ 0, 0 }, 0, WHITE);
			DrawTextEx(palette->font, infoBox->blocks[i].textBlock.text,
				(Vector2){ infoBoxPosition.x + ((INFOBOX_ICON_SIZE+6)*uiScale), currentY },
				palette->fontDefaultSize*uiScale, -1*uiScale, infoBox->blocks[i].icon == INFOBOX_ICON_LOCATION ? infoBoxFadedTextColor : WHITE );
			break;
		default:
			assert(false && "Unknown InfoBoxBlockType");
			break;
		}
		currentY += heights[i];
	}
	
}