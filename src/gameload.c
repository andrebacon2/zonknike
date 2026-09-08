/*
 * gameload.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#include "headers/game.h"
#include "headers/safeload.h"
#include "headers/saved.h"
#include "headers/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <raylib.h>
#include <string.h>

// ------------------------------------------------------------------------------------
// Tilemap loading functions
// ------------------------------------------------------------------------------------

static TileType getTileTypeFromColor(const Color color) {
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

static void loadTilesIntoLevel(Level *level, Image *tilesImage) {
	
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

// ------------------------------------------------------------------------------------
// Piece loading functions
// ------------------------------------------------------------------------------------

static float getAnimationFrameDuration(const PieceType type,  const AnimationState state) {
	switch (type) {
		case PIECE_TYPE_DANIEL:
			switch (state) {
			case ANIMATION_STATE_IDLE:
				return 0.25f; // Idle animation frame duration
			case ANIMATION_STATE_WALK:
				return 0.1f; // Walk animation frame duration
			case ANIMATION_STATE_HURT:
				return 0.15f; // Hurt animation frame duration
			default:
				assert(false && "Unknown animation state");
				return 0.0f;
			}
		case PIECE_TYPE_ARLO:
			switch (state) {
			case ANIMATION_STATE_IDLE:
				return 0.3f; // Idle animation frame duration
			case ANIMATION_STATE_WALK:
				return 0.11666666667f; // Walk animation frame duration
			case ANIMATION_STATE_HURT:
				return 0.16666666667f; // Hurt animation frame duration
			default:
				assert(false && "Unknown animation state");
				return 0.0f;
			}
		case PIECE_TYPE_TAYLOR:
			switch (state) {
			case ANIMATION_STATE_IDLE:
				return 0.2f; // Idle animation frame duration
			case ANIMATION_STATE_WALK:
				return 0.08333333333f; // Walk animation frame duration
			case ANIMATION_STATE_HURT:
				return 0.13333333333f; // Hurt animation frame duration
			default:
				assert(false && "Unknown animation state");
				return 0.0f;
			}
		case PIECE_TYPE_OPHELIA:
			switch (state) {
			case ANIMATION_STATE_IDLE:
				return 0.35f; // Idle animation frame duration
			case ANIMATION_STATE_WALK:
				return 0.13333333333f; // Walk animation frame duration
			case ANIMATION_STATE_HURT:
				return 0.16666666667f; // Hurt animation frame duration
			default:
				assert(false && "Unknown animation state");
				return 0.0f;
			}
		default:
			assert(false && "Unknown piece type");
			return 0.0f;
	}
	
}

static uint8_t getAnimationFrameCounts(const PieceType type,  const AnimationState state)  {
	switch (type) {
	case PIECE_TYPE_DANIEL:
		switch (state) {
		case ANIMATION_STATE_IDLE:
			return 12; // Idle animation frame count
		case ANIMATION_STATE_WALK:
			return 6; // Walk animation frame count
		case ANIMATION_STATE_HURT:
			return 12; // Hurt animation frame count
		default:
			assert(false && "Unknown animation state");
			return 0.0f;
		}
	case PIECE_TYPE_ARLO:
		switch (state) {
		case ANIMATION_STATE_IDLE:
			return 6; // Idle animation frame count
		case ANIMATION_STATE_WALK:
			return 6; // Walk animation frame count
		case ANIMATION_STATE_HURT:
			return 12; // Hurt animation frame count
		default:
			assert(false && "Unknown animation state");
			return 0.0f;
		}
	case PIECE_TYPE_TAYLOR:
		switch (state) {
		case ANIMATION_STATE_IDLE:
			return 12; // Idle animation frame count
		case ANIMATION_STATE_WALK:
			return 6; // Walk animation frame count
		case ANIMATION_STATE_HURT:
			return 12; // Hurt animation frame count
		default:
			assert(false && "Unknown animation state");
			return 0.0f;
		}
	case PIECE_TYPE_OPHELIA:
		switch (state) {
		case ANIMATION_STATE_IDLE:
			return 12; // Idle animation frame count
		case ANIMATION_STATE_WALK:
			return 6; // Walk animation frame count
		case ANIMATION_STATE_HURT:
			return 13; // Hurt animation frame count
		default:
			assert(false && "Unknown animation state");
			return 0.0f;
		}
	default:
		assert(false && "Unknown piece type");
		return 0.0f;
	}
}

#define RAYTRACE_SLICES 360

static void loadPiecesIntoLevel(Level *level, Chara *charas, const uint8_t charaCount) {
	
	assert(level != NULL && "Level pointer cannot be NULL");
	assert(charas != NULL && "Charas pointer cannot be NULL");
	assert(charaCount > 0 && "Chara count must be greater than 0");
	assert(charaCount <= 4 && "Chara count must be less than or equal to 4");
	
	for (uint8_t i = 0; i < charaCount; ++i) {
		for (uint8_t j = i+1; j < charaCount; ++j) {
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
			.visuals = {
				.state = ANIMATION_STATE_IDLE,
				.frameTimeRemaining = 0.0f,
				.currentFrame = 0,
				.directionFacing = SOUTH,
				.animationFrameData = {
					.frameDurations = { 
							getAnimationFrameDuration(i, ANIMATION_STATE_IDLE), 
							getAnimationFrameDuration(i, ANIMATION_STATE_WALK), 
							getAnimationFrameDuration(i, ANIMATION_STATE_HURT) 
						}, // idle, walk, hurt
					.frameCounts = {
							getAnimationFrameCounts(i, ANIMATION_STATE_IDLE), 
							getAnimationFrameCounts(i, ANIMATION_STATE_WALK), 
							getAnimationFrameCounts(i, ANIMATION_STATE_HURT)
					}
				},
				.movementFrameData = { 
					.movementSpeed = getAnimationFrameDuration(i, ANIMATION_STATE_WALK)*2.5f // seconds per tile
				}
			},
			.chara = &charas[i],
			//.lightingValues = NULL,
			.coords = startPos,
			.currentCharge = charas[i].maxCharge,
			.currentMovementPoints = charas[i].maxMovementPoints,
			.currentActionPoints = charas[i].maxActionPoints,
			.currentMovementRange = charas[i].movementRange,
			.currentLightingRadius = charas[i].maxLightingRadius,
			.currentHealth = charas[i].maxHealth,
			.lightingData = {
				.lightingPositionBuffers = { { 0, 0 }, { 0, 0 } },
				.lightingValueBuffers = { (Vector2*)ugh_malloc(sizeof(Vector2) * (RAYTRACE_SLICES*2+2)), (Vector2*)ugh_malloc(sizeof(Vector2) * (RAYTRACE_SLICES*2+2)) },
				.currentBufferIndex = false
			}
			//.lightingDirty = true
		};
		++level->numOfPieces;
	}
	
}

// ------------------------------------------------------------------------------------
// KGCF loading functions
// ------------------------------------------------------------------------------------

static void loadStartingPositionsIntoLevel(Level *level, char *startingPositionsFile) {
	assert(level != NULL && "Level pointer cannot be NULL");
	
	int32_t count = 0;
	char **startingPositionsLines = TextSplit(startingPositionsFile, '\n', &count);
	int32_t startingPositionsIndex = 0;
	printf("count: %d\n", count);
	for (int i = 0; i < count; ++i) {
		char *line = startingPositionsLines[i];
		if (line[0] == '\0') continue; // Skip empty lines
		int16_t x;
		int16_t y;
		if (sscanf(line, "%hd%hd", &x, &y) == 2) {
			// Store the starting position in the level struct
			level->startingPositions[startingPositionsIndex] = (GridCoords){ .x = x, .y = y };
			++startingPositionsIndex;
			printf("Loaded starting position: (%d, %d)\n", x, y);
		}
		if (startingPositionsIndex > 4) {
			fprintf(stderr, "Too many starting positions in StartingPositions.txt. Maximum allowed is 4.\n");
			abort();
		}
	}
	
} 

// ------------------------------------------------------------------------------------
// Level loading functions
// ------------------------------------------------------------------------------------

#define DEFAULT_TILE_SIZE 20

static Level loadLevel(const char *foldername, Chara *charas, const uint8_t charaCount, const uint8_t tileSize) {
	
	assert(foldername != NULL && "Folder name cannot be NULL");
	assert(strlen(foldername) < 32 && "Folder name is too long");
	
	char levelFilePath[128];
	
	snprintf(levelFilePath, sizeof(levelFilePath), "levels_/%s/Tiles.bmp", foldername);
	Image levelImage = ugh_loadImage(levelFilePath);
	
	Level level = {
		.width = (int16_t)levelImage.width,
		.height = (int16_t)levelImage.height,
		.tiles = (Tile*)ugh_malloc(sizeof(Tile) * (size_t)(levelImage.width * levelImage.height)),
		.startingPositions = { {0}, {0}, {0}, {0} },
		.tileSize = tileSize
	};
	strcpy(level.name, foldername);
	
	loadTilesIntoLevel(&level, &levelImage);
	UnloadImage(levelImage);
	
	snprintf(levelFilePath, sizeof(levelFilePath), "levels_/%s/StartingPositions.txt", foldername);
	char *startingPositionsFile = LoadFileText(levelFilePath);
	loadStartingPositionsIntoLevel(&level, startingPositionsFile);
	UnloadFileText(startingPositionsFile);
	
	loadPiecesIntoLevel(&level, (Chara*)charas, charaCount); 
	
	return level;
}

// ------------------------------------------------------------------------------------
// Game world creation and destruction functions
// ------------------------------------------------------------------------------------

int lightingUpdateThread(void *arg);

GameWorld createGameWorld(const char *levelFolder, SavedFile *savedFile, const uint8_t tileSize) {
	GameWorld world = {
		.level = loadLevel(levelFolder, savedFile->charas, savedFile->charaCount, tileSize),
		.lightingTexture = ugh_loadRenderTexture((int32_t)world.level.width * world.level.tileSize, (int32_t)(world.level.height+1) * world.level.tileSize),
		.individualTexture = ugh_loadRenderTexture((int32_t)world.level.width * world.level.tileSize, (int32_t)(world.level.height+1) * world.level.tileSize),
		.infoBox = NULL,
		.camera = (Camera2D){ .offset = { 0, 0 }, .target = { 20, 20 }, .rotation = 0.0f, .zoom = 2.0f },
		.turnState = TURN_STATE_PLAYER_TURN,
		.movementSelection = { .draggedTiles = {{0}}, .draggedTilesCount = 0 },
		.turnNumber = 0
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
	UnloadRenderTexture(world->lightingTexture);
	world = NULL;
}
