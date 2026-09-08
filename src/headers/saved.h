/*
 * saved.h
 *
 *  Created on: Aug 28, 2026
 *      Author: andre
 */

#ifndef SAVED_H_
#define SAVED_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum SavedFileReadError {
	SAVED_FILE_READ_ERROR_NONE,
	SAVED_FILE_READ_ERROR_FILE_NOT_FOUND,
	SAVED_FILE_READ_ERROR_FILE_WRONG_SIZE,
	SAVED_FILE_READ_ERROR_READ_FAILED,
	SAVED_FILE_READ_ERROR_INVALID_MAGIC_NUMBER,
	SAVED_FILE_READ_ERROR_INVALID_CHECKSUM
} SavedFileReadError;

typedef enum SavedFileWriteError {
	SAVED_FILE_WRITE_ERROR_NONE,
	SAVED_FILE_WRITE_ERROR_FILE_NOT_FOUND,
	SAVED_FILE_WRITE_ERROR_WRITE_FAILED
} SavedFileWriteError;

typedef enum PieceType {
	PIECE_TYPE_DANIEL,
	PIECE_TYPE_ARLO,
	PIECE_TYPE_TAYLOR,
	PIECE_TYPE_OPHELIA
} PieceType;

typedef struct Chara {
	PieceType type;
	char name[16]; // custom name for the character
	char initial; // custom initial for the character
	uint8_t maxMovementPoints;
	uint8_t maxActionPoints;
	uint8_t movementRange;
	int16_t maxCharge;
	uint8_t maxLightingRadius;
	uint8_t maxHealth;
} Chara;

// Keep an eye on struct packing, as a long double is 16-bit aligned and can be costly if not accounted for.
typedef struct SavedFile {
	long double playtimeSeconds;
	Chara charas[4];
	uint8_t charaCount;
	uint8_t saveFileNumber;
	char reserved1[126]; // Reserved for future use, padding to make the struct size 256 bytes
} SavedFile;

#endif /* SAVED_H_ */
