/*
 * game.c
 *
 *  Created on: Aug 25, 2026
 *      Author: andre
 */

#include "game.h"
#include "exec.h"
#include "utils.h"
#include <assert.h>
#include <ctype.h>
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <raymath.h>

#define lvl_arr(lvl, x, y) ((lvl)->tiles[(y) * ((lvl)->width) + (x)])

TileType getTileTypeFromColor(Color color) {
	if (color.r == 255 && color.g == 255 && color.b == 255) {
		return TILE_TYPE_GRASS;
	} else if (color.r == 64 && color.g == 64 && color.b == 64) {
		return TILE_TYPE_COBBLESTONE;
	} else if (color.r == 198 && color.g == 43 && color.b == 0) {
		return TILE_TYPE_REDBRICK;
	} else if (color.r == 0 && color.g == 0 && color.b == 255) {
		return TILE_TYPE_CONCRETE;
	} else if (color.r == 255 && color.g == 0 && color.b == 0) {
		return TILE_TYPE_RED_LINOLEUM;
	} else if (color.r == 0 && color.g == 255 && color.b == 0) {
		return TILE_TYPE_GREEN_LINOLEUM;
	} else if (color.r == 0 && color.g == 74 && color.b == 127) {
		return TILE_TYPE_BLUE_LINOLEUM;
	} else if (color.r == 72 && color.g == 0 && color.b == 255) {
		return TILE_TYPE_PURPLE_LINOLEUM;
	} else if (color.r == 255 && color.g == 0 && color.b == 220) {
		return TILE_TYPE_IMPASSABLE_GRASS;
	} else if (color.r == 0 && color.g == 73 && color.b == 7) {
		return TILE_TYPE_TREE;
	} else if (color.r == 0 && color.g == 0 && color.b == 0) {
		return TILE_TYPE_VOID;
	} else if (color.r == 127 && color.g == 51 && color.b == 0) {
		return TILE_TYPE_WOOD_WALL;
	} else if (false/*color.r == 192 && color.g == 192 && color.b == 192*/) {
		return TILE_TYPE_STEEL_WALL; // unimplemented
	} else if (color.r == 255 && color.g == 102 && color.b == 0) {
		return TILE_TYPE_WOOD_SIDING;
	}
	return TILE_TYPE_ERROR; // Default to error type
}

void loadTilesIntoLevel(Level *level, Image *tilesImage) {
	
	assert(level != NULL && "Level pointer cannot be NULL");
	assert(tilesImage != NULL && "Tiles image pointer cannot be NULL");
	assert(tilesImage->width == level->width && "Tiles image width does not match level width");
	assert(tilesImage->height == level->height && "Tiles image height does not match level height");
	
	for (int y = 0; y < tilesImage->height; ++y) {
		for (int x = 0; x < tilesImage->width; ++x) {
			Color pixelColor = GetImageColor(*tilesImage, x, y);
			TileType tileType = getTileTypeFromColor(pixelColor);
			bool impassable = (tileType == TILE_TYPE_IMPASSABLE_GRASS || tileType == TILE_TYPE_TREE || isTileWall(tileType));
			lvl_arr(level, x, y) = (Tile){ .coords = { .x = (int16_t)x, .y = (int16_t)y }, .type = tileType, .impassable = impassable };
		}
	}
	
}

void loadPiecesIntoStartingPositions(Level *level, Chara *charas, const uint8_t charaCount) {
	
	assert(level != NULL && "Level pointer cannot be NULL");
	assert(charas != NULL && "Charas pointer cannot be NULL");
	assert(charaCount > 0 && "Chara count must be greater than 0");
	assert(charaCount <= 4 && "Chara count must be less than or equal to 4");
	
	for (uint8_t i = 0; i < charaCount; ++i) {
		for (uint8_t j = i+1; j < charaCount; ++i) {
			if (level->startingPositions[i].x == level->startingPositions[j].x && level->startingPositions[i].y == level->startingPositions[j].y) {
				fprintf(stderr, "Starting positions for characters %d and %d are the same: (%d, %d)\n", i, j, level->startingPositions[i].x, level->startingPositions[i].y);
				abort();
			}
		}
		GridCoords startPos = level->startingPositions[i];
		if (!isInBounds(level, startPos.x, startPos.y)) {
			fprintf(stderr, "Starting position for character %d is out of bounds: (%d, %d)\n", i, startPos.x, startPos.y);
			abort();
		}
		if (lvl_arr(level, startPos.x, startPos.y).impassable) {
			fprintf(stderr, "Starting position for character %d is on an impassable tile: (%d, %d)\n", i, startPos.x, startPos.y);
			abort();
		}
		level->pieces[i] = (Piece) {
			.animation = {
				.walkPositions = NULL,
				.state = ANIMATION_STATE_IDLE,
				.frameTimeRemaining = 0.0f,
				.walkPositionTimeRemaining = 0.0f,
				.currentFrame = 0,
				.readyToChangeState = true,
				
				.idleFrameDuration = 0.25f,
				.idleFrameCount = 12
			},
			.chara = &charas[i],
			.coords = startPos,
			.currentCharge = charas[i].maxCharge,
			.currentMovementPoints = charas[i].maxMovementPoints,
			.currentActionPoints = charas[i].maxActionPoints,
			.movementRange = charas[i].movementRange
		};
		++level->numOfPieces;
	}
	
}

#define DEFAULT_TILE_SIZE 20

Level loadLevel(const char *foldername, Chara *charas, const uint8_t charaCount) {
	
	assert(foldername != NULL && "Folder name cannot be NULL");
	assert(strlen(foldername) < 32 && "Folder name is too long");
	
	char levelFilePath[128];
	
	snprintf(levelFilePath, sizeof(levelFilePath), "levels_/%s/Tiles.bmp", foldername);
	Image levelImage = LoadImage(levelFilePath);
	
	snprintf(levelFilePath, sizeof(levelFilePath), "levels_/%s/StartingPositions.txt", foldername);
	char *startingPositionsFile = LoadFileText(levelFilePath);
	int count = 0;
	char **startingPositionsLines = TextSplit(startingPositionsFile, '\n', &count);
	GridCoords startingPositions[4] = {0};
	for (int i = 0; i < count; ++i) {
		char *line = startingPositionsLines[i];
		if (line[0] == '\0') continue; // Skip empty lines
		int16_t x;
		int16_t y;
		if (sscanf(line, "%hd%hd", &x, &y) == 2) {
			if (i < 4) {
				// Store the starting position in the level struct
				startingPositions[i] = (GridCoords){ .x = x, .y = y };
			}
		}
	}
	
	Level level = {
		.width = (int16_t)levelImage.width,
		.height = (int16_t)levelImage.height,
		.tiles = (Tile*)ugh_malloc(sizeof(Tile) * (size_t)(levelImage.width * levelImage.height)),
		.startingPositions = { startingPositions[0], startingPositions[1], startingPositions[2], startingPositions[3] },
		.tileSize = DEFAULT_TILE_SIZE
	};
	strcpy(level.name, foldername);
	
	loadTilesIntoLevel(&level, &levelImage);
	loadPiecesIntoStartingPositions(&level, (Chara*)charas, charaCount);
	
	UnloadFileText(startingPositionsFile);
	UnloadImage(levelImage);

	return level;
}

GameWorld createGameWorld(const char *levelFolder, SavedFile *savedFile) {
	(void)savedFile; // Suppress unused variable warning
	GameWorld world = {
		.level = loadLevel(levelFolder, savedFile->charas, savedFile->charaCount),
		.camera = (Camera2D){ .offset = { 0, 0 }, .target = { 20, 20 }, .rotation = 0.0f, .zoom = 2.0f },
		.turnState = TURN_STATE_PLAYER_TURN,
		.infoBox = NULL,
		.selectedMovementTileCount = 0,
		.selectedMovementTiles = {{0}}
	};
	return world;
}

void destroyGameWorld(GameWorld *world) {
	assert(world != NULL && "GameWorld pointer cannot be NULL");
	if (world->infoBox != NULL) {
		free(world->infoBox);
		world->infoBox = NULL;
	}
	free(world->level.tiles);
	world = NULL;
}

void processGhostTurn(GameWorld *world, const InputData *input) {
	(void)input; // Suppress unused variable warning
	switch (world->turnState) {
		default:
			assert(false && "Invalid turn state");
			return;
		case TURN_STATE_GHOST_TURN:
			world->turnState = TURN_STATE_PLAYER_TURN;
			return;
	}
}

void moveCamera(Camera2D* camera, const InputData *input) {
	
	if (input->mouseButtonHeld[MOUSE_BUTTON_MIDDLE]) {
		camera->target = Vector2Add(camera->target, Vector2Scale(input->mouseDelta, -1.0f / camera->zoom));
	}
	
	size_t i = 0;
	while (input->keyboardPressedBuffer[i] != KEY_NULL) {
		if (input->keyboardPressedBuffer[i] == KEY_EQUAL || input->keyboardPressedBuffer[i] == KEY_KP_ADD) {
			if (camera->zoom < 10.0f) ++camera->zoom; // Zoom in
		}
		if (input->keyboardPressedBuffer[i] == KEY_MINUS || input->keyboardPressedBuffer[i] == KEY_KP_SUBTRACT) {
			if (camera->zoom >= 2.0f) --camera->zoom; // Zoom out
		}
		++i;
	}
	
	if (!FloatEquals(input->mouseWheelDelta, 0.0f)) {
		if (input->mouseWheelDelta < 0.0f) {
			if (camera->zoom >= 2.0f) {
				Vector2 oldPos = GetScreenToWorld2D(input->mousePosition, *camera);
				--camera->zoom; // Zoom in
				Vector2 newPos = GetScreenToWorld2D(input->mousePosition, *camera);
				camera->target = Vector2Add(camera->target, Vector2Subtract(oldPos, newPos));
			}	
		} else {
			if (camera->zoom < 10.0f) {
				Vector2 oldPos = GetScreenToWorld2D(input->mousePosition, *camera);
				++camera->zoom; // Zoom in
				Vector2 newPos = GetScreenToWorld2D(input->mousePosition, *camera);
				camera->target = Vector2Add(camera->target, Vector2Subtract(oldPos, newPos));
			}
		}
	}
	
	float defaultMoveSpeed = 400.0f/camera->zoom; // Adjust this value to change the movement speed
	float moveSpeed = defaultMoveSpeed;
	
	i = 0;
	while (input->keyboardHeldBuffer[i] != KEY_NULL) {
		if (input->keyboardHeldBuffer[i] == KEY_LEFT_SHIFT || input->keyboardHeldBuffer[i] == KEY_RIGHT_SHIFT) {
			moveSpeed = defaultMoveSpeed*2.0f; // Double the speed when Shift is held
			break;
		} else if (input->keyboardHeldBuffer[i] == KEY_LEFT_CONTROL || input->keyboardHeldBuffer[i] == KEY_RIGHT_CONTROL) {
			moveSpeed = defaultMoveSpeed*0.5f; // Halve the speed when Control is held
			break;
		}
		++i;
	}
	
	moveSpeed *= (float)input->deltaTime;
	
	i = 0;
	while (input->keyboardHeldBuffer[i] != KEY_NULL) {
		if (input->keyboardHeldBuffer[i] == KEY_W || input->keyboardHeldBuffer[i] == KEY_UP) {
			camera->target.y -= moveSpeed;
		}
		if (input->keyboardHeldBuffer[i] == KEY_A || input->keyboardHeldBuffer[i] == KEY_LEFT) {
			camera->target.x -= moveSpeed;
		}
		if (input->keyboardHeldBuffer[i] == KEY_S || input->keyboardHeldBuffer[i] == KEY_DOWN) {
			camera->target.y += moveSpeed;
		}
		if (input->keyboardHeldBuffer[i] == KEY_D || input->keyboardHeldBuffer[i] == KEY_RIGHT) {
			camera->target.x += moveSpeed;
		}
		++i;
	}
	
}

void constrainCamera(Camera2D* camera, const int32_t minX, const int32_t minY, const int32_t maxX, const int32_t maxY) {
	
	camera->zoom = roundf(camera->zoom);
	
	if (camera->target.x < (float)minX) camera->target.x = (float)minX;
	if (camera->target.x > (float)maxX) camera->target.x = (float)maxX;
	if (camera->target.y < (float)minY) camera->target.y = (float)minY;
	if (camera->target.y > (float)maxY) camera->target.y = (float)maxY;
	
}

#define INFOBOX_ICON_SIZE 8

InfoBoxBlock createLocationInfoBoxBlock(const GridCoords coords, const bool useProgrammerNumbers) {
	InfoBoxBlock block = {0};
	block.type = INFOBOX_BLOCK_TEXT;
	block.icon = INFOBOX_ICON_GRIDCOORDS;
	snprintf(block.textBlock.text, sizeof(block.textBlock.text), "Row: %d, Column: %d", coords.x+(useProgrammerNumbers?0:1), coords.y+(useProgrammerNumbers?0:1));
	return block;
}
InfoBoxBlock createImpassableInfoBoxBlock() {
	InfoBoxBlock block = {0};
	block.type = INFOBOX_BLOCK_TEXT;
	block.icon = INFOBOX_ICON_IMPASSABLE;
	strncpy(block.textBlock.text, "Impassable!", sizeof(block.textBlock.text));
	return block;
}
InfoBoxBlock createUnknownInfoBoxBlock(const GridCoords coords) {
	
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
		strncpy(block.textBlock.text, unknownStrings[index], sizeof(block.textBlock.text));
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

InfoBox *createInfoBox(const Level *level, const GridCoords coords, const Settings *settings) {
	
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
	
	assert(infoBox->blockNum <= MAX_INFOBOX_BLOCKS && "InfoBox has too many blocks");
	return infoBox;
	
}

void changeInfoBoxVisibility(GameWorld *world, const InputData *input, const Settings *settings) {
	GridCoords mouseGridCoords = vector2ToGridCoords(GetScreenToWorld2D(input->mousePosition, world->camera), world->level.tileSize);
	if (input->mouseButtonPressed[MOUSE_BUTTON_RIGHT]) {
		if (world->infoBox == NULL) {
			world->infoBox = createInfoBox(&world->level, mouseGridCoords, settings);
		} else {
			GridCoords infoBoxCoords = world->infoBox->coords;
			free(world->infoBox);
			if (mouseGridCoords.x != infoBoxCoords.x || mouseGridCoords.y != infoBoxCoords.y) {
				world->infoBox = createInfoBox(&world->level, mouseGridCoords, settings);
			} else {
				world->infoBox = NULL;
			}
		}
	}
	
}

void changePieceAnimationState(Piece *piece) {
	assert(piece != NULL && "Piece pointer cannot be NULL");
	assert(piece->animation.readyToChangeState && "Piece animation is not ready to change state");
	switch (piece->animation.state) {
		case ANIMATION_STATE_STEP_LEFT:
			piece->animation.state = ANIMATION_STATE_STEP_RIGHT;
			piece->animation.frameTimeRemaining = piece->animation.walkFrameDuration;
			piece->animation.currentFrame = 0;
			piece->animation.readyToChangeState = false;
			break;
		case ANIMATION_STATE_STEP_RIGHT:
			piece->animation.state = ANIMATION_STATE_STEP_LEFT;
			piece->animation.frameTimeRemaining = piece->animation.walkFrameDuration;
			piece->animation.currentFrame = 0;
			piece->animation.readyToChangeState = false;
			break;
		case ANIMATION_STATE_IDLE:
		case ANIMATION_STATE_HURT:
		default:
			piece->animation.state = ANIMATION_STATE_IDLE;
			piece->animation.frameTimeRemaining = piece->animation.idleFrameDuration;
			piece->animation.currentFrame = 0;
			piece->animation.readyToChangeState = false;
			break;
	}
}

void updatePieceAnimations(GameWorld *world, const InputData *input) {
	for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
		
		Piece *piece = &world->level.pieces[i];
		if (piece->animation.readyToChangeState) changePieceAnimationState(piece);
		
		piece->animation.frameTimeRemaining -= input->deltaTime;
		piece->animation.walkPositionTimeRemaining -= input->deltaTime;
		if (piece->animation.frameTimeRemaining <= 0.0f) {
			
			++piece->animation.currentFrame;
			uint8_t frameCount = 0;
			switch (piece->animation.state) {
				case ANIMATION_STATE_IDLE:
					frameCount = piece->animation.idleFrameCount;
					break;
				case ANIMATION_STATE_STEP_LEFT:
				case ANIMATION_STATE_STEP_RIGHT:
					frameCount = piece->animation.walkFrameCount;
					break;
				case ANIMATION_STATE_HURT:
					frameCount = piece->animation.hurtFrameCount;
					break;
				default:
					assert(false && "Unknown animation state");
					break;
			}
			if (piece->animation.currentFrame >= frameCount) {
				piece->animation.currentFrame = 0;
				piece->animation.readyToChangeState = true;
				continue;
			}
			
			switch (piece->animation.state) {
				case ANIMATION_STATE_IDLE:
					piece->animation.frameTimeRemaining += piece->animation.idleFrameDuration;
					break;
				case ANIMATION_STATE_STEP_LEFT:
				case ANIMATION_STATE_STEP_RIGHT:
					piece->animation.frameTimeRemaining += piece->animation.walkFrameDuration;
					break;
				case ANIMATION_STATE_HURT:
					piece->animation.frameTimeRemaining += piece->animation.hurtFrameDuration;
					break;
				default:
					assert(false && "Unknown animation state");
					break;
			}
		
		}
		if (piece->animation.walkPositionTimeRemaining <= 0.0f) {
			if (piece->animation.walkPositions != NULL) {
				if (piece->animation.currentWalkPosition < piece->animation.walkPositionCount) {
					GridCoords nextPosition = piece->animation.walkPositions[piece->animation.currentWalkPosition++];
					piece->coords = piece->animation.walkPositions[piece->animation.currentWalkPosition];
					piece->animation.walkPositionTimeRemaining += piece->animation.movementSpeed;
					if (nextPosition.x < piece->coords.x) {
						piece->animation.directionFacing = WEST;
					} else if (nextPosition.x > piece->coords.x) {
						piece->animation.directionFacing = EAST;
					} else if (nextPosition.y < piece->coords.y) {
						piece->animation.directionFacing = NORTH;
					} else /*if (nextPosition.y > piece->coords.y)*/ {
						piece->animation.directionFacing = SOUTH;
					}
				} else {
					free(piece->animation.walkPositions);
					piece->animation.walkPositions = NULL;
					piece->animation.walkPositionCount = 0;
					piece->animation.currentWalkPosition = 0;
					piece->animation.walkPositionTimeRemaining = 0.0f;
					piece->animation.state = ANIMATION_STATE_IDLE;
					piece->animation.frameTimeRemaining = piece->animation.idleFrameDuration;
					piece->animation.currentFrame = 0;
					piece->animation.readyToChangeState = false;
				}
			}
		}
	}
}

void dragPiece(const InputData *input, GameWorld *world) {
	
	if (world->selectedMovementTileCount == 0 && input->mouseButtonPressed[MOUSE_BUTTON_LEFT]) {
		GridCoords clickedCoords = vector2ToGridCoords(input->mousePosition, world->level.tileSize);
		if (!isInBounds(&world->level, clickedCoords.x, clickedCoords.y)) return;
		for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
			if (world->level.pieces[i].coords.x == clickedCoords.x && world->level.pieces[i].coords.y == clickedCoords.y) {
				world->selectedMovementTileCount = 1;
				world->selectedMovementTiles[0] = clickedCoords;
				return;
			}
		}
		puts("No piece at clicked position");
	} else if (world->selectedMovementTileCount > 0 && input->mouseButtonHeld[MOUSE_BUTTON_LEFT]) {
		GridCoords draggedCoords = vector2ToGridCoords(input->mousePosition, world->level.tileSize);
		if (!isInBounds(&world->level, draggedCoords.x, draggedCoords.y)) return;
		if (abs(draggedCoords.x - world->selectedMovementTiles[world->selectedMovementTileCount-1].x-1) <= 1 || 
			abs(draggedCoords.y - world->selectedMovementTiles[world->selectedMovementTileCount-1].y-1) <= 1) {
				world->selectedMovementTiles[world->selectedMovementTileCount++] = draggedCoords;
		}
	} else if (world->selectedMovementTileCount > 0 && input->mouseButtonReleased[MOUSE_BUTTON_LEFT]) {
		world->selectedMovementTileCount = 0;
	}
	
}

// Update game logic here
void updateGame(GameWorld *world, const InputData *input, Settings *settings) {
	
	if (!isPlayerTurn(world->turnState)) {
		processGhostTurn(world, input);
		return;
	}
	
	world->camera.offset = (Vector2){ (float)settings->windowProperties.width / 2.0f, (float)settings->windowProperties.height / 2.0f };
	moveCamera(&world->camera, input);
	constrainCamera(&world->camera, 0, 0, world->level.width * world->level.tileSize, world->level.height * world->level.tileSize);
	changeInfoBoxVisibility(world, input, settings);
	
	updatePieceAnimations(world, input);
	dragPiece(input, world);
	
	// TODO: DEBUG: Remove this debug code before release
	if (IsKeyPressed(KEY_ONE)) {
		settings->uiScale = 1;
	} else if (IsKeyPressed(KEY_TWO)) {
		settings->uiScale = 2;
	} else if (IsKeyPressed(KEY_THREE)) {
		settings->uiScale = 3;
	} else if (IsKeyPressed(KEY_FOUR)) {
		settings->uiScale = 4;
	} else if (IsKeyPressed(KEY_FIVE)) {
		settings->uiScale = 5;
	} else if (IsKeyPressed(KEY_SIX)) {
		settings->uiScale = 6;
	} else if (IsKeyPressed(KEY_SEVEN)) {
		settings->uiScale = 7;
	} else if (IsKeyPressed(KEY_EIGHT)) {
		settings->uiScale = 8;
	} else if (IsKeyPressed(KEY_NINE)) {
		settings->uiScale = 9;
	}
	
}

void drawWallTile(const Level *level, const Palette *palette, const int x, const int y) {
	
	// Determine the wall texture based on neighboring tiles
	int32_t wallIndex = 0;
	if (y > 0 && isTileWall(lvl_arr(level, x, y - 1).type)) wallIndex |= 1; // Up
	if (x < level->width - 1 && isTileWall(lvl_arr(level, x + 1, y).type)) wallIndex |= 2; // Right
	if (y < level->height - 1 && isTileWall(lvl_arr(level, x, y + 1).type)) wallIndex |= 4; // Down
	if (x > 0 && isTileWall(lvl_arr(level, x - 1, y).type)) wallIndex |= 8; // Left
	
	if (wallIndex | 4) { // If there's a wall below, draw the bottom part of the wall
		DrawTexture(palette->tileTextures[lvl_arr(level, x, y).type], x * level->tileSize, y * level->tileSize, WHITE);
	}
	Texture wallTexture = palette->wallTextures[wallIndex];
	DrawTexture(wallTexture, x * level->tileSize, (y-1) * level->tileSize, WHITE);
	
}

void drawErrorTile(const Level *level, const int x, const int y) {
	DrawRectangle(x * level->tileSize, y * level->tileSize, level->tileSize, level->tileSize, MAGENTA);
	DrawRectangle(x * level->tileSize + level->tileSize / 2, y * level->tileSize, level->tileSize / 2, level->tileSize / 2, BLACK);
	DrawRectangle(x * level->tileSize, y * level->tileSize + level->tileSize / 2, level->tileSize / 2, level->tileSize / 2, BLACK);
}

void drawStandardTile(const Level *level, const Palette *palette, const int x, const int y) {
	Texture texture = palette->tileTextures[lvl_arr(level, x, y).type];
	DrawTexture(texture, x * level->tileSize, y * level->tileSize, WHITE);
}

void drawTreeTile(const Level *level, const Palette *palette, const int x, const int y) {
	drawStandardTile(level, palette, x, y);
	DrawTexture(palette->treeTexture, x * level->tileSize, (y-1) * level->tileSize, WHITE);
}

void drawTiles(const Level *level, const Palette *palette, const WindowProperties *windowProperties, const Camera2D *camera) {
	
	float screenBoundInWorldX = ((float)windowProperties->width / 2 / camera->zoom);
	float screenBoundInWorldY = ((float)windowProperties->height / 2 / camera->zoom);
	
	int startX = (int)fmax((camera->target.x - screenBoundInWorldX) / level->tileSize, 0);
	int startY = (int)fmax((camera->target.y - screenBoundInWorldY) / level->tileSize, 0);
	int endX = (int)fmin((camera->target.x + screenBoundInWorldX) / level->tileSize, level->width-2)+2;
	int endY = (int)fmin((camera->target.y + screenBoundInWorldY) / level->tileSize, level->height-2)+2;
	
	for (int y = startY; y < endY; ++y) {
		for (int x = startX; x < endX; ++x) {
			TileType tileType = lvl_arr(level, x, y).type;
			if (tileType == TILE_TYPE_ERROR) {
				drawErrorTile(level, x, y);
			} else if (isTileWall(tileType)) {
				drawWallTile(level, palette, x, y);
			} else if (tileType == TILE_TYPE_TREE) {
				drawTreeTile(level, palette, x, y);
			} else {
				drawStandardTile(level, palette, x, y);
			}
		}
	}
	
}

void drawInfoBoxSelection(const InfoBox *infoBox, const uint8_t tileSize, const Palette *palette) {
	if (infoBox == NULL) return;
	DrawTexture(palette->infoBoxTileSelectionTexture, infoBox->coords.x * tileSize, infoBox->coords.y * tileSize, WHITE);
}

void drawTileSelection(const GameWorld *world, const Palette *palette, Vector2 position) {
	
	GridCoords positionOnGrid = vector2ToGridCoords(position, world->level.tileSize);
	
	Texture selectionTexture;
	if (
		!isInBounds(&world->level, positionOnGrid.x, positionOnGrid.y) ||
		(world->infoBox != NULL && positionOnGrid.x == world->infoBox->coords.x && positionOnGrid.y == world->infoBox->coords.y) ||
		world->level.tiles[positionOnGrid.y*world->level.width+positionOnGrid.x].type == TILE_TYPE_TREE ||
		(positionOnGrid.y < world->level.height && isTileWall(world->level.tiles[(positionOnGrid.y+1)*world->level.width+positionOnGrid.x].type))
	) {
		selectionTexture = palette->tileSelectionTextures[1];
	} else {
		selectionTexture = palette->tileSelectionTextures[0];
	}
	
	DrawTexture(selectionTexture, positionOnGrid.x * world->level.tileSize, positionOnGrid.y * world->level.tileSize, WHITE);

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
				Vector2 textSize = MeasureTextEx(palette->font, infoBox->blocks[i].textBlock.text, palette->fontDefaultSize*uiScale, 0);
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
		//InfoBoxBlock block = infoBox->blocks[i];
		switch (infoBox->blocks[i].type) {
		case INFOBOX_BLOCK_TEXT:
			DrawTextureEx(palette->infoBoxIconTextures[infoBox->blocks[i].icon],
			(Vector2){ infoBoxPosition.x+(4*uiScale), currentY+(4*uiScale) }, 0, uiScale, WHITE);
			DrawTextEx(palette->font, infoBox->blocks[i].textBlock.text,
				(Vector2){ infoBoxPosition.x + ((INFOBOX_ICON_SIZE+6)*uiScale), currentY },
				palette->fontDefaultSize*uiScale, 0, infoBox->blocks[i].icon == INFOBOX_ICON_LOCATION ? infoBoxFadedTextColor : WHITE );
			break;
		default:
			assert(false && "Unknown InfoBoxBlockType");
			break;
		}
		currentY += heights[i];
	}
	
}

void drawPiece(const Piece *piece, const Palette *palette, const uint8_t tileSize) {
	
	assert(piece != NULL && "Piece pointer cannot be NULL");
	assert(palette != NULL && "Palette pointer cannot be NULL");
	DrawTexture(palette->pieceAnimationTextures[piece->chara->type].idleFrames[piece->animation.directionFacing][piece->animation.currentFrame], piece->coords.x * tileSize, piece->coords.y * tileSize, WHITE);
	
}

void drawDraggedTiles(const GameWorld *world, const Palette *palette) {
	(void)palette; // Suppress unused variable warning
	for (uint8_t i = 0; i < world->selectedMovementTileCount; ++i) {
		GridCoords coords = world->selectedMovementTiles[i];
		if (!isInBounds(&world->level, coords.x, coords.y)) continue;
		DrawRectangle(coords.x * world->level.tileSize, coords.y * world->level.tileSize, 10, 10, WHITE);
	}
}

void drawGame(const GameWorld *world, const Palette *palette, const InputData *input, const Settings *settings) {
	
	assert(world != NULL && "GameWorld pointer cannot be NULL");
	assert(palette != NULL && "Palette pointer cannot be NULL");
	assert(input != NULL && "InputData pointer cannot be NULL");
	assert(settings != NULL && "Settings pointer cannot be NULL");
	
	ClearBackground(BLACK);
	
	BeginMode2D(world->camera);
		drawTiles(&world->level, palette, &settings->windowProperties, &world->camera);
		drawInfoBoxSelection(world->infoBox, world->level.tileSize, palette);
		drawTileSelection(world, palette, GetScreenToWorld2D(input->mousePosition, world->camera));
		for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
			drawPiece(&world->level.pieces[i], palette, world->level.tileSize);
		}
		drawDraggedTiles(world, palette);
	EndMode2D();
	
	drawInfoBox(world->infoBox, world->level.tileSize, settings->uiScale, palette, &world->camera);
	
}
