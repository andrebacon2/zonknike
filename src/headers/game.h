/*
 * game.h
 *
 *  Created on: Aug 25, 2026
 *      Author: andre
 */

#ifndef GAME_H_
#define GAME_H_

#include <assert.h>
#include <raylib.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <threads.h>

// only allowed cross-include is gridcoords.h, which is used for the GridCoords struct
#include "gridcoords.h"

typedef enum TileType {
	TILE_TYPE_ERROR,
	TILE_TYPE_GRASS,
	TILE_TYPE_COBBLESTONE,
	TILE_TYPE_REDBRICK,
	TILE_TYPE_STONE_BRICK,
	TILE_TYPE_HARDWOOD,
	TILE_TYPE_CONCRETE,
	TILE_TYPE_RED_LINOLEUM,
	TILE_TYPE_GREEN_LINOLEUM,
	TILE_TYPE_BLUE_LINOLEUM,
	TILE_TYPE_PURPLE_LINOLEUM,
	TILE_TYPE_IMPASSABLE_GRASS,
	TILE_TYPE_TREE,
	TILE_TYPE_VOID,
	TILE_TYPE_WOOD_WALL,
	TILE_TYPE_STEEL_WALL,
	TILE_TYPE_WOOD_SIDING
} TileType;

typedef enum TileSoundType {
	TILE_SOUND_TYPE_DIRT,
	TILE_SOUND_TYPE_STONE,
	TILE_SOUND_TYPE_METAL,
	TILE_SOUND_TYPE_LINOLEUM,
	TILE_SOUND_TYPE_WOOD,
	TILE_SOUND_TYPE_VOID
} TileSoundType;

typedef struct TurnPassButton {
	Rectangle rect;
	bool isHovered;
	bool isEnabled;
} TurnPassButton;

typedef struct Tile {
	GridCoords coords;
	TileType type;
	bool impassable;
} Tile;

typedef enum FinderType {
	FINDER_TYPE_CHROMATIC,
	FINDER_TYPE_POLAR,
	FINDER_TYPE_LUCKY,
	FINDER_TYPE_EUCLIDEAN
} FinderType;

typedef enum ChromaticFinderType {
	CHROMATIC_FINDER_TYPE_RED,
	CHROMATIC_FINDER_TYPE_GREEN,
	CHROMATIC_FINDER_TYPE_BLUE,
	CHROMATIC_FINDER_TYPE_PURPLE,
	CHROMATIC_FINDER_TYPE_ANTI_BLACK,
	CHROMATIC_FINDER_TYPE_ANTI_WHITE
} ChromaticFinderType;

static inline bool isChromaticFinderAntiChromatic(const ChromaticFinderType type) {
	return type == CHROMATIC_FINDER_TYPE_ANTI_BLACK || type == CHROMATIC_FINDER_TYPE_ANTI_WHITE;
}

typedef struct ChromaticFinder {
	ChromaticFinderType type;
	uint8_t baseRadii[3];
	uint8_t basePercentages[3];
	uint8_t currentRadii[3];
	uint8_t currentPercentages[3];
} ChromaticFinder;

typedef struct LuckyFinder {
	uint8_t basePercentage;
} LuckyFinder;

typedef struct PolarFinder {
	bool lineIsVertical;
	uint8_t basePercentages[2];
	uint8_t currentPercentages[2];
} PolarFinder;

typedef struct EuclideanFinder {
	struct EuclideanFinder *linkedFinders[2];
	float triangleArea;
	float baseMultiplier;
	uint8_t basePercentage;
} EuclideanFinder;

static inline uint8_t euclidianFinderNumOfLinks(const EuclideanFinder *finder) {
	assert(finder != NULL && "EuclideanFinder pointer cannot be NULL");
	assert(sizeof(finder->linkedFinders) == 2*sizeof(EuclideanFinder*) && "EuclideanFinder linkedFinders array must have exactly 2 elements");
	return (finder->linkedFinders[0] != NULL) + (finder->linkedFinders[1] != NULL);
}

typedef struct FinderVisuals {
	float frameTimeRemaining;
	uint8_t currentFrame;
	uint8_t frameCount;
} FinderVisuals;

typedef struct Finder {
	FinderVisuals visuals;
	GridCoords coords;
	FinderType type;
	union {
		ChromaticFinder chromatic;
		PolarFinder polar;
		LuckyFinder lucky;
		EuclideanFinder euclidean;
	};
} Finder;

typedef enum AnimationState {
	ANIMATION_STATE_IDLE,
	ANIMATION_STATE_WALK,
	ANIMATION_STATE_HURT
} AnimationState;

typedef enum CardinalDirection {
	NORTH, EAST, SOUTH, WEST
} CardinalDirection;

typedef struct PieceVisuals {
	
	// animation variables
	AnimationState state;
	float frameTimeRemaining;
	uint8_t currentFrame;
	uint8_t directionFacing; // 0 = north, 1 = east, 2 = south, 3 = west
	
	// movement variables
	GridCoords *walkPositions;
	float walkPositionTimeRemaining;
	uint8_t walkPositionCount;
	uint8_t currentWalkPosition;
	
	struct {
		float frameDurations[3]; // 0 = idle, 1 = walk, 2 = hurt
		uint8_t frameCounts[3]; // 0 = idle, 1 = walk
	} animationFrameData;
	
	struct {
		float movementSpeed; // seconds per tile
	} movementFrameData;
	
} PieceVisuals;

struct Chara;
typedef struct Piece {
	PieceVisuals visuals;
	struct Chara *chara;
	Vector2 *lightingValues;
	GridCoords coords;
	int16_t currentCharge;
	uint8_t currentMovementPoints;
	uint8_t currentActionPoints;
	uint8_t currentLightingRadius;
	uint8_t currentHealth;
	uint8_t currentMovementRange;
	bool lightingDirty; // true if the lighting values need to be recalculated
	struct {
		Vector2 lightingPositionBuffers[2];
		Vector2 *lightingValueBuffers[2];
		atomic_bool currentBufferIndex;
	} lightingData;
} Piece;

typedef enum TurnState {
	TURN_STATE_PLAYER_TURN,
	TURN_STATE_GHOST_TURN
} TurnState;

#define lvl_arr(lvl, x, y) ((lvl)->tiles[(y) * ((lvl)->width) + (x)])

#define LEVEL_NAME_MAX_LENGTH 32
#define LEVEL_MAX_WIDTH 32767
#define LEVEL_MAX_HEIGHT 32767
typedef struct Level {
	Piece pieces[4];
	Tile *tiles;
	int16_t width;
	int16_t height;
	char name[LEVEL_NAME_MAX_LENGTH];
	GridCoords startingPositions[4];
	uint8_t tileSize;
	uint8_t numOfPieces;
} Level;

struct InfoBox;
typedef struct GameWorld {
	Level level;
	RenderTexture2D lightingTexture;
	RenderTexture2D individualTexture;
	struct InfoBox *infoBox;
	Camera2D camera;
	TurnState turnState;
	struct {
		GridCoords draggedTiles[64];
		uint16_t draggedTilesCount;
		Piece *draggedPiece;
	} movementSelection;
	int32_t turnNumber;
} GameWorld;

static inline bool isPlayerTurn(const TurnState turnState) {
	return turnState == TURN_STATE_PLAYER_TURN;
}

static inline bool isTileWall(const TileType type) {
	return type == TILE_TYPE_WOOD_WALL || type == TILE_TYPE_STEEL_WALL || type == TILE_TYPE_WOOD_SIDING;
}

static inline bool isInBounds(const Level *level, const int x, const int y) {
	return x >= 0 && x < level->width && y >= 0 && y < level->height;
}

#endif /* GAME_H_ */
