/*
 * game.h
 *
 *  Created on: Aug 25, 2026
 *      Author: andre
 */

#ifndef GAME_H_
#define GAME_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include "exec.h"
#include "saved.h"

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

typedef enum InfoBoxIcon {
	INFOBOX_ICON_DRAG,
	INFOBOX_ICON_LOCATION,
	INFOBOX_ICON_GRIDCOORDS,
	INFOBOX_ICON_IMPASSABLE,
	INFOBOX_ICON_LOCKED,
	INFOBOX_ICON_PIECE,
} InfoBoxIcon;

typedef struct GridCoords {
	int16_t x;
	int16_t y;
} GridCoords;

typedef struct Tile {
	GridCoords coords;
	TileType type;
	bool impassable;
} Tile;

typedef enum AnimationState {
	ANIMATION_STATE_IDLE,
	ANIMATION_STATE_STEP_LEFT,
	ANIMATION_STATE_STEP_RIGHT,
	ANIMATION_STATE_HURT
} AnimationState;

typedef enum CardinalDirection {
	NORTH, EAST, SOUTH, WEST
} CardinalDirection;

typedef struct PieceAnimation {
	
	GridCoords *walkPositions;
	AnimationState state;
	float frameTimeRemaining;
	float walkPositionTimeRemaining;
	uint8_t currentFrame;
	
	uint8_t walkPositionCount;
	uint8_t directionFacing; // 0 = north, 1 = east, 2 = south, 3 = west
	bool readyToChangeState;
	
	// do not modify
	float idleFrameDuration;
	float walkFrameDuration;
	float hurtFrameDuration;
	float movementSpeed; // seconds per tile
	uint8_t idleFrameCount;
	uint8_t walkFrameCount;
	uint8_t hurtFrameCount;
	
	// ok you can modify this one
	uint8_t currentWalkPosition; // The starting index of the walk frames in the animation frames array
	
} PieceAnimation;

typedef struct Piece {
	PieceAnimation animation;
	Chara *chara;
	GridCoords coords;
	int16_t currentCharge;
	uint8_t currentMovementPoints;
	uint8_t currentActionPoints;
	uint8_t movementRange;
} Piece;

typedef enum TurnState {
	TURN_STATE_PLAYER_TURN,
	TURN_STATE_GHOST_TURN
} TurnState;

#define INFOBOX_BLOCK_TEXT_MAX_TEXT_LENGTH 64

typedef struct InfoBoxBlockText {
	char text[INFOBOX_BLOCK_TEXT_MAX_TEXT_LENGTH];
} InfoBoxBlockText;

typedef enum InfoBoxBlockType {
	INFOBOX_BLOCK_TEXT
} InfoBoxBlockType;

typedef struct InfoBoxBlock {
	InfoBoxIcon icon;
	union {
		InfoBoxBlockText textBlock;
	};
	InfoBoxBlockType type;
} InfoBoxBlock;

#define MAX_INFOBOX_BLOCKS 8

typedef struct InfoBox {
	InfoBoxBlock blocks[8];
	size_t blockNum;
	GridCoords coords;
} InfoBox;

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

typedef struct GameWorld {
	Level level;
	InfoBox *infoBox;
	Camera2D camera;
	TurnState turnState;
	GridCoords selectedMovementTiles[64];
	uint16_t selectedMovementTileCount;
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

static inline GridCoords vector2ToGridCoords(const Vector2 position, const uint8_t tileSize) {
	return (GridCoords){
		.x = (int16_t)((position.x / tileSize)-(position.x < 0 ? 1 : 0)),
		.y = (int16_t)((position.y / tileSize)-(position.y < 0 ? 1 : 0))
	};
}

void updateGame(GameWorld *world, const InputData *input, Settings *settings);
GameWorld createGameWorld(const char *levelFolder, SavedFile *savedFile);
void destroyGameWorld(GameWorld *world);
void drawGame(const GameWorld *world, const Palette *palette, const InputData *input, const Settings *settings);

#endif /* GAME_H_ */
