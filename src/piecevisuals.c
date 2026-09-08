/*
 * piecevisuals.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#include "headers/game.h"
#include "headers/saved.h"
#include "headers/utils.h"
#include "headers/exec.h"
#include <stdlib.h>
#include <string.h>
#include <raymath.h>

static void changePieceAnimationState(Piece *piece, AnimationState newState, uint8_t startFrame) {
	if (piece->visuals.state == ANIMATION_STATE_WALK && newState != ANIMATION_STATE_WALK) {
		free(piece->visuals.walkPositions);
		piece->visuals.walkPositions = NULL;
		piece->visuals.currentWalkPosition = 0;
		piece->visuals.walkPositionCount = 0;
	}
	piece->visuals.currentFrame = startFrame;
	piece->visuals.state = newState;
	piece->visuals.frameTimeRemaining = piece->visuals.animationFrameData.frameDurations[newState];
}

static uint8_t getDirectionFacingFromWalk(const GridCoords start, const GridCoords end) {
	if (end.x > start.x) return EAST;
	if (end.x < start.x) return WEST;
	if (end.y > start.y) return SOUTH;
	if (end.y < start.y) return NORTH;
	return SOUTH; // Default to south if there is no movement
}

void addWalkToPieceVisuals(Piece *piece, const GridCoords *walkPositions, const uint8_t walkPositionCount, const bool startFoot) {
	
	assert(piece != NULL && "Piece pointer cannot be NULL");
	assert(walkPositions != NULL && "Walk positions pointer cannot be NULL");
	assert(walkPositionCount > 1 && "Walk position count must be greater than 1");
	
	if (piece->visuals.walkPositions == NULL) {
		piece->visuals.walkPositions = (GridCoords*)ugh_malloc(sizeof(GridCoords) * walkPositionCount);
		memcpy(piece->visuals.walkPositions, walkPositions, sizeof(GridCoords) * walkPositionCount);
		piece->visuals.currentWalkPosition = 0;
		piece->visuals.walkPositionTimeRemaining = piece->visuals.movementFrameData.movementSpeed;
		piece->visuals.directionFacing = getDirectionFacingFromWalk(piece->visuals.walkPositions[piece->visuals.currentWalkPosition], piece->visuals.walkPositions[piece->visuals.currentWalkPosition+1]);
		changePieceAnimationState(piece, ANIMATION_STATE_WALK, startFoot ? 0 : piece->visuals.animationFrameData.frameCounts[piece->visuals.state] / 2);
		piece->visuals.walkPositionCount = walkPositionCount;
	} else {
		piece->visuals.walkPositions = (GridCoords*)ugh_realloc(piece->visuals.walkPositions, sizeof(GridCoords) * (piece->visuals.walkPositionCount + walkPositionCount));
		memcpy(&piece->visuals.walkPositions[piece->visuals.walkPositionCount], &walkPositions[1], sizeof(GridCoords) * walkPositionCount);
		piece->visuals.walkPositionCount += walkPositionCount-1;
	}

}

void updatePieceVisuals(GameWorld *world, const InputData *input) {
	
	for (uint8_t i = 0; i < world->level.numOfPieces; ++i) {
		
		Piece *piece = &world->level.pieces[i];
		
		if (piece->visuals.walkPositions != NULL) world->level.pieces[i].lightingDirty = true;
		
		piece->visuals.frameTimeRemaining -= (float)input->deltaTime;
		if (piece->visuals.frameTimeRemaining <= 0.0f) {
			++piece->visuals.currentFrame;
			piece->visuals.frameTimeRemaining += piece->visuals.animationFrameData.frameDurations[piece->visuals.state];
			if (piece->visuals.currentFrame < piece->visuals.animationFrameData.frameCounts[piece->visuals.state]) continue;
			if (piece->visuals.state == ANIMATION_STATE_WALK) {
				changePieceAnimationState(piece, ANIMATION_STATE_WALK, 0);
			} else {
				changePieceAnimationState(piece, ANIMATION_STATE_IDLE, 0);
			}
		}
		
		if (piece->visuals.state == ANIMATION_STATE_WALK) {
			piece->visuals.walkPositionTimeRemaining -= (float)input->deltaTime;
			if (piece->visuals.walkPositionTimeRemaining <= 0.0f) {
				++piece->visuals.currentWalkPosition;
				piece->visuals.walkPositionTimeRemaining += piece->visuals.movementFrameData.movementSpeed;
				if (piece->visuals.currentWalkPosition >= piece->visuals.walkPositionCount-1) {
					changePieceAnimationState(piece, ANIMATION_STATE_IDLE, 0);
				} else {
					piece->visuals.directionFacing = getDirectionFacingFromWalk(piece->visuals.walkPositions[piece->visuals.currentWalkPosition], piece->visuals.walkPositions[piece->visuals.currentWalkPosition+1]);
				}
			}
		}
		
	}
}

Vector2 getPieceDrawnPosition(const Piece *piece, const uint8_t tileSize) {
	if (piece->visuals.state == ANIMATION_STATE_WALK && piece->visuals.walkPositions != NULL) {
		GridCoords currentWalkPosition = piece->visuals.walkPositions[piece->visuals.currentWalkPosition];
		GridCoords nextWalkPosition = piece->visuals.walkPositions[piece->visuals.currentWalkPosition + 1];
		float t = 1.0f - (piece->visuals.walkPositionTimeRemaining / (float)piece->visuals.movementFrameData.movementSpeed);
		Vector2 currentPos = (Vector2){ currentWalkPosition.x * tileSize, currentWalkPosition.y * tileSize };
		Vector2 nextPos = (Vector2){ nextWalkPosition.x * tileSize, nextWalkPosition.y * tileSize };
		return Vector2Lerp(currentPos, nextPos, t);
	} else {
		return (Vector2){ piece->coords.x * tileSize, piece->coords.y * tileSize };
	}
}

void drawPiece(const Piece *piece, const Palette *palette, const uint8_t tileSize) {
	
	assert(piece != NULL && "Piece pointer cannot be NULL");
	assert(palette != NULL && "Palette pointer cannot be NULL");
	Rectangle frameRect = palette->pieceAnimationRects[piece->chara->type][piece->visuals.state][piece->visuals.directionFacing][piece->visuals.currentFrame];
	Vector2 drawPosition;
	if (piece->visuals.walkPositions != NULL) {
		drawPosition = getPieceDrawnPosition(piece, tileSize);
	} else {
		drawPosition = (Vector2){ piece->coords.x * tileSize, piece->coords.y * tileSize };
	}
	DrawTextureRec(palette->atlas, frameRect, drawPosition, WHITE);
	
	if (piece->currentActionPoints <= 0) {
		DrawTextureRec(palette->atlas, palette->outOfActionPointsRect, (Vector2){ drawPosition.x + tileSize - 7, drawPosition.y }, WHITE);
	}
	if (piece->currentMovementPoints <= 0) {
		DrawTextureRec(palette->atlas, palette->outOfMovementPointsRect, (Vector2){ drawPosition.x + tileSize - 7, drawPosition.y }, WHITE);
	}
	
}
