/*
 * tile.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */
 
 #include "headers/exec.h"
#include "headers/game.h"
 #include "headers/infobox.h"
 
 // ------------------------------------------------------------------------------------
 // Tile drawing functions
 // ------------------------------------------------------------------------------------

void drawWallTallTile(const Level *level, const Palette *palette, const int x, const int y) {
	
	// Determine the wall texture based on neighboring tiles
	int32_t wallIndex = 0;
	if (y > 0 && isTileWall(lvl_arr(level, x, y - 1).type)) wallIndex |= 1; // Up
	if (x < level->width - 1 && isTileWall(lvl_arr(level, x + 1, y).type)) wallIndex |= 2; // Right
	if (y < level->height - 1 && isTileWall(lvl_arr(level, x, y + 1).type)) wallIndex |= 4; // Down
	if (x > 0 && isTileWall(lvl_arr(level, x - 1, y).type)) wallIndex |= 8; // Left
	
	if (wallIndex | 4) {
		DrawTextureRec(palette->atlas, palette->tileRects[lvl_arr(level, x, y).type], (Vector2){ x * level->tileSize, y * level->tileSize }, WHITE);
	}
	DrawTextureRec(palette->atlas, palette->wallRects[wallIndex], (Vector2){ x * level->tileSize, (y-1) * level->tileSize }, WHITE);

}

void drawStandardTile(const Level *level, const Palette *palette, const int x, const int y) {
	DrawTextureRec(palette->atlas, palette->tileRects[lvl_arr(level, x, y).type], (Vector2){ x * level->tileSize, y * level->tileSize }, WHITE);
}

void drawTreeTallTile(const Level *level, const Palette *palette, const int x, const int y) {
	DrawTextureRec(palette->atlas, palette->treeRect, (Vector2){ x * level->tileSize, (y-1) * level->tileSize }, WHITE);
}

void drawTile(const Level *level, const Palette *palette, const int x, const int y) {
	
	assert(isInBounds(level, x, y) && "Tile coordinates are out of bounds");
	
	const Tile *tile = &lvl_arr(level, x, y);
	
	drawStandardTile(level, palette, x, y);
	
	// Prototype for drawPiece function
	void drawPiece(const Piece *piece, const Palette *palette, const uint8_t tileSize);
	
	for (uint8_t i = 0; i < level->numOfPieces; ++i) {
		const Piece *piece = &level->pieces[i];
		if (tile->coords.x == piece->coords.x && tile->coords.y == piece->coords.y) {
			drawPiece(piece, palette, level->tileSize);
		}
	}
	
}

void drawTallWalls(const Level *level, const Palette *palette, const int x, const int y) {
	
	assert(isInBounds(level, x, y) && "Tile coordinates are out of bounds");
	
	const Tile *tile = &lvl_arr(level, x, y);
	
	if (isTileWall(tile->type)) {
		drawWallTallTile(level, palette, x, y);
	}
	
}

void drawTallTrees(const Level *level, const Palette *palette, const int x, const int y) {
	
	assert(isInBounds(level, x, y) && "Tile coordinates are out of bounds");
	
	const Tile *tile = &lvl_arr(level, x, y);
	
	if (tile->type == TILE_TYPE_TREE) {
		drawTreeTallTile(level, palette, x, y);
	}
	
}

void drawTileSelection(const GameWorld *world, const Palette *palette, Vector2 position) {
	
	GridCoords positionOnGrid = vector2ToGridCoords(position, world->level.tileSize);
	
	Rectangle selectionRect;
	if (
		!isInBounds(&world->level, positionOnGrid.x, positionOnGrid.y) ||
		(world->infoBox != NULL && positionOnGrid.x == world->infoBox->coords.x && positionOnGrid.y == world->infoBox->coords.y) ||
		world->level.tiles[positionOnGrid.y*world->level.width+positionOnGrid.x].type == TILE_TYPE_TREE ||
		(positionOnGrid.y < world->level.height && isTileWall(world->level.tiles[(positionOnGrid.y+1)*world->level.width+positionOnGrid.x].type))
	) {
		selectionRect = palette->lightTileSelectionRect;
	} else {
		selectionRect = palette->darkTileSelectionRect;
	}
	DrawTextureRec(palette->atlas, selectionRect, (Vector2){ positionOnGrid.x * world->level.tileSize, positionOnGrid.y * world->level.tileSize }, WHITE);
}

// ------------------------------------------------------------------------------------
// Tile sound type functions
// ------------------------------------------------------------------------------------

TileSoundType getTileSoundType(const TileType type) {
	switch (type) {
		
	case TILE_TYPE_GRASS:
	case TILE_TYPE_IMPASSABLE_GRASS:
	case TILE_TYPE_TREE:
		return TILE_SOUND_TYPE_DIRT;
		
	case TILE_TYPE_COBBLESTONE:
	case TILE_TYPE_REDBRICK:
	case TILE_TYPE_STONE_BRICK:
	case TILE_TYPE_CONCRETE:
		return TILE_SOUND_TYPE_STONE;
		
	case TILE_TYPE_HARDWOOD:
	case TILE_TYPE_WOOD_WALL:
	case TILE_TYPE_WOOD_SIDING:
		return TILE_SOUND_TYPE_WOOD;
		
	case TILE_TYPE_STEEL_WALL:
		return TILE_SOUND_TYPE_METAL;
		
	case TILE_TYPE_RED_LINOLEUM:
	case TILE_TYPE_GREEN_LINOLEUM:
	case TILE_TYPE_BLUE_LINOLEUM:
	case TILE_TYPE_PURPLE_LINOLEUM:
		return TILE_SOUND_TYPE_LINOLEUM;
		
	case TILE_TYPE_VOID:
	case TILE_TYPE_ERROR:
	default:
		return TILE_SOUND_TYPE_VOID;
		
	}
}
