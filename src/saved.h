/*
 * saved.h
 *
 *  Created on: Aug 28, 2026
 *      Author: andre
 */

#ifndef SAVED_H_
#define SAVED_H_

#include <stdint.h>

typedef enum PieceType {
	PIECE_TYPE_DANIEL,
	PIECE_TYPE_ARLO,
	PIECE_TYPE_TAYLOR,
	PIECE_TYPE_OPHELIA
} PieceType;

typedef struct Chara {
	PieceType type;
	int16_t maxCharge;
	uint8_t maxMovementPoints;
	uint8_t maxActionPoints;
	uint8_t movementRange;
} Chara;

#define DANIEL_NAME_MAX_LENGTH 16

// Keep an eye on struct packing, as a long double is 16-bit aligned and can be costly if not accounted for.
typedef struct SavedFile {
	Chara charas[4];
	long double playtimeSeconds;
	char danielName[DANIEL_NAME_MAX_LENGTH];
	char danielInitial;
	uint8_t charaCount;
	uint8_t saveFileNumber;
} SavedFile;

SavedFile loadSavedFile(const char *savedFileDir, const uint8_t saveFileNumber);

#endif /* SAVED_H_ */
