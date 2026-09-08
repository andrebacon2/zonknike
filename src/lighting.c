/*
 * lighting.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#include "headers/game.h"
#include "headers/utils.h"
#include <math.h>
#include <raylib.h>
#include <raymath.h>
#include <stdlib.h>
#include <rlgl.h>

#define RAYTRACE_SLICES 360
#define TILE_RAYTRACE_DIVISIONS 20

// function prototype for getPieceDrawnPosition, which is defined in piecevisuals.c
Vector2 getPieceDrawnPosition(const Piece *piece, const uint8_t tileSize);

static float sinTable[RAYTRACE_SLICES];
static float cosTable[RAYTRACE_SLICES];

void initializeSinCosTables() {
	for (int32_t i = 0; i < RAYTRACE_SLICES; ++i) {
		sinTable[i] = sinf((float)i * (2.0f * PI / (float)RAYTRACE_SLICES));
		cosTable[i] = cosf((float)i * (2.0f * PI / (float)RAYTRACE_SLICES));
	}
}

__attribute__((optimize("Ofast"))) static void cutOutWalls(const Level *level, const Vector2 lightingCenter, const int32_t lightingRadius, Vector2 *lightingValues) {
	float pixelRadius = lightingRadius * level->tileSize;
	//static Vector2 combinedPoints[RAYTRACE_SLICES*2+2];
	for (int32_t i = 0; i < RAYTRACE_SLICES; ++i) {
		
		lightingValues[i*2] = (Vector2) {
			.x = lightingCenter.x + pixelRadius * cosTable[i],
			.y = lightingCenter.y + pixelRadius * sinTable[i]
		};
		
		lightingValues[i*2+1] = lightingCenter;
		float marchDistance = (float)pixelRadius/(lightingRadius*TILE_RAYTRACE_DIVISIONS);
		for (int32_t j = 0; j < lightingRadius*TILE_RAYTRACE_DIVISIONS; ++j) {
			lightingValues[i*2+1].x += marchDistance * cosTable[i];
			lightingValues[i*2+1].y += marchDistance * sinTable[i];
			GridCoords marchCoords = vector2ToGridCoords(lightingValues[i*2+1], level->tileSize);
			//if (!isInBounds(&world->level, marchCoords.x, marchCoords.y)) break;
			if (isTileWall(lvl_arr(level, marchCoords.x, marchCoords.y).type)) break;
		}
		lightingValues[RAYTRACE_SLICES*2] = lightingValues[0];
		lightingValues[RAYTRACE_SLICES*2+1] = lightingValues[1];
	}
	//DrawTriangleStrip(lightingValues, RAYTRACE_SLICES*2+2, BLACK);
}

void updateLighting(GameWorld *world) {
	for (int32_t i = 0; i < world->level.numOfPieces; ++i) {
		if (world->level.pieces[i].lightingValues == NULL) {
			world->level.pieces[i].lightingValues = (Vector2*)ugh_malloc(sizeof(Vector2) * (RAYTRACE_SLICES*2+2));
			world->level.pieces[i].lightingDirty = true;
		}
		if (world->level.pieces[i].lightingDirty) {
			Vector2 lightingCenter = getPieceDrawnPosition(&world->level.pieces[i], world->level.tileSize);
			lightingCenter = Vector2AddValue(lightingCenter, world->level.tileSize/2.0f);
			cutOutWalls(&world->level, lightingCenter, world->level.pieces[i].currentLightingRadius, world->level.pieces[i].lightingValues);
			world->level.pieces[i].lightingDirty = false;
		}
	}
}

void drawLighting(const GameWorld *world) {
	
	/*
	* Note: The lighting texture is drawn one tile up to cover tall trees on the top row of the level.
	* The lighting texture is then drawn on a black background with additive blending, a la RenderThread in the GHGame build.
	*/
	
	EndMode2D();
		BeginTextureMode(world->lightingTexture);
			ClearBackground(BLACK);
		EndTextureMode();
		for (int32_t i = 0; i < world->level.numOfPieces; ++i) {
			BeginTextureMode(world->individualTexture);
				ClearBackground(BLANK);
				int32_t xCoords;
				int32_t yCoords;
				Vector2 pieceDrawnPosition = getPieceDrawnPosition(&world->level.pieces[i], world->level.tileSize);
				xCoords = (int32_t)pieceDrawnPosition.x + (world->level.tileSize/2);
				yCoords = (int32_t)pieceDrawnPosition.y + world->level.tileSize + (world->level.tileSize/2);
				DrawCircleGradient(xCoords, yCoords-world->level.tileSize, world->level.pieces[i].currentLightingRadius*world->level.tileSize, WHITE, BLANK);
				rlSetBlendFactorsSeparate(RL_SRC_COLOR, RL_ZERO, RL_SRC_COLOR, RL_ZERO, RL_BLEND_SRC_RGB, RL_BLEND_SRC_RGB);
				BeginBlendMode(BLEND_CUSTOM);
					DrawTriangleStrip(world->level.pieces[i].lightingValues, RAYTRACE_SLICES*2+2, BLANK);
					/*for (int32_t j = 0; j < RAYTRACE_SLICES; ++j) {
						DrawRectangle(world->level.pieces[i].lightingValues[j*2].x, world->level.pieces[i].lightingValues[j*2].y, 10, 10, BLUE);
						DrawRectangle(world->level.pieces[i].lightingValues[j*2+1].x, world->level.pieces[i].lightingValues[j*2+1].y, 10, 10, RED);
					}*/
				EndBlendMode();
			EndTextureMode();
			/*if (!FileExists("test.png")) {
				Image a = LoadImageFromTexture(world->individualTexture.texture);
				ExportImage(a, "test.png");
				exit(-1);
			}*/
			BeginTextureMode(world->lightingTexture);
				BeginBlendMode(BLEND_ADDITIVE);
					DrawTexture(world->individualTexture.texture, 0, -world->level.tileSize, WHITE);
				EndBlendMode();
			EndTextureMode();
		}
	BeginMode2D(world->camera);
	
	BeginBlendMode(BLEND_MULTIPLIED);
		DrawTexture(world->lightingTexture.texture, 0, -world->level.tileSize, WHITE);
	EndBlendMode();
}

void drawLighting2(const GameWorld *world) {

	EndMode2D();
	BeginTextureMode(world->lightingTexture);
		ClearBackground(BLACK);
		BeginBlendMode(BLEND_ADDITIVE);
			for (int32_t i = 0; i < world->level.numOfPieces; ++i) {
				int32_t xCoords;
				int32_t yCoords;
				if (world->level.pieces[i].visuals.walkPositions != NULL) {
					Vector2 pieceDrawnPosition = getPieceDrawnPosition(&world->level.pieces[i], world->level.tileSize);
					xCoords = (int32_t)pieceDrawnPosition.x + (world->level.tileSize/2);
					yCoords = (int32_t)pieceDrawnPosition.y + world->level.tileSize + (world->level.tileSize/2);
				} else {
					xCoords = (world->level.pieces[i].coords.x*world->level.tileSize+(world->level.tileSize/2));
					yCoords = (world->level.pieces[i].coords.y*world->level.tileSize+(world->level.tileSize/2)+world->level.tileSize);
				}
				DrawCircleGradient(xCoords, world->lightingTexture.texture.height-yCoords, 10*world->level.tileSize, WHITE, BLANK);
			}
		EndBlendMode();
	EndTextureMode();
	BeginMode2D(world->camera);
	
	BeginBlendMode(BLEND_MULTIPLIED);
		DrawTexture(world->lightingTexture.texture, 0, -world->level.tileSize, WHITE);
	EndBlendMode();
	
}
