/*
 * saved.c
 *
 *  Created on: Aug 28, 2026
 *      Author: andre
 */

#include "headers/saved.h"
#include "headers/utils.h"
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SAVED_FILE_MAGIC_NUMBER_SIZE 4

SavedFileWriteError saveSavedFile(const char *savedFileDir, SavedFile *savedFile, const bool createIfMissing) {
	
	char saveFilePath[128];
	snprintf(saveFilePath, sizeof(saveFilePath), "%s/save_%hhu.dat", savedFileDir, savedFile->saveFileNumber);
	
	if (!FileExists(saveFilePath) && !createIfMissing) return SAVED_FILE_WRITE_ERROR_FILE_NOT_FOUND;
	
	unsigned char *savedBuffer = ugh_malloc(sizeof(SavedFile)+sizeof(unsigned int)+SAVED_FILE_MAGIC_NUMBER_SIZE); // +unsigned int for checksum, +4 for magic number
	unsigned char *bufferPtr = savedBuffer;
	
	// Magic number for file identification
	*(bufferPtr++) = (char)'A'; *(bufferPtr++) = (char)'B'; *(bufferPtr++) = (char)'5'; *(bufferPtr++) = (char)'k';
	
	// Checksum of saved data for integrity verification
	unsigned int checksum = ComputeCRC32((unsigned char*)savedFile, sizeof(SavedFile));
	memcpy(bufferPtr, &checksum, sizeof(unsigned int));
	bufferPtr += sizeof(unsigned int);
	
	// Copy the saved file data into the buffer
	memcpy(bufferPtr, savedFile, sizeof(SavedFile));
	
	if (SaveFileData(saveFilePath, (void*)savedBuffer, sizeof(SavedFile))) return SAVED_FILE_WRITE_ERROR_WRITE_FAILED;
	
	free(savedBuffer);
	
	return SAVED_FILE_WRITE_ERROR_NONE;
	
}

SavedFileReadError loadSavedFile2(const char *savedFileDir, const uint8_t saveFileNumber, SavedFile *savedFileBuffer) {
	
	SavedFileReadError currentError = SAVED_FILE_READ_ERROR_NONE;
	
	char saveFilePath[128];
	snprintf(saveFilePath, sizeof(saveFilePath), "%s/save_%hhu.dat", savedFileDir, saveFileNumber);
	
	if (!FileExists(saveFilePath)) return SAVED_FILE_READ_ERROR_FILE_NOT_FOUND;
	
	int fileSize;
	unsigned char *savedFileBytes = LoadFileData(saveFilePath, &fileSize);
	
	if (fileSize <= 0) {
		currentError = SAVED_FILE_READ_ERROR_READ_FAILED; // +unsigned int for checksum, +4 for magic number
		goto end;
	}
	
	if (fileSize < (int)(sizeof(SavedFile)+sizeof(unsigned int)+SAVED_FILE_MAGIC_NUMBER_SIZE)) {
		currentError = SAVED_FILE_READ_ERROR_FILE_WRONG_SIZE; // +unsigned int for checksum, +4 for magic number
		goto end;
	}
	
	if (savedFileBytes[0] != 'A' || savedFileBytes[1] != 'B' || savedFileBytes[2] != '5' || savedFileBytes[3] != 'k') {
		currentError = SAVED_FILE_READ_ERROR_INVALID_MAGIC_NUMBER;
		goto end;
	}
	
	memcpy(savedFileBuffer, savedFileBytes + SAVED_FILE_MAGIC_NUMBER_SIZE + sizeof(unsigned int), sizeof(SavedFile));
	
	unsigned int storedChecksum; memcpy(&storedChecksum, savedFileBytes + SAVED_FILE_MAGIC_NUMBER_SIZE, sizeof(unsigned int));
	unsigned int computedChecksum = ComputeCRC32((unsigned char*)savedFileBuffer, sizeof(SavedFile));
	
	if (computedChecksum != storedChecksum) {
		currentError = SAVED_FILE_READ_ERROR_INVALID_CHECKSUM;
		goto end;
	}
	
	end:
	UnloadFileData(savedFileBytes);
	return currentError;
	
}

SavedFile *loadSavedFile(const char *savedFileDir, const uint8_t saveFileNumber) {
	
	(void)savedFileDir; // Suppress unused variable warning for now
	
	SavedFile *savedFile = (SavedFile*)ugh_malloc(sizeof(SavedFile));
	
	*savedFile = (SavedFile) {
		.playtimeSeconds = 0.0l,
		.charas = {
			[PIECE_TYPE_DANIEL] = {
				.type = PIECE_TYPE_DANIEL,
				.name = "Daniel", .initial = 'B',
				.maxCharge = 50,
				.maxMovementPoints = 3, .maxActionPoints = 2,
				.movementRange = 7,
				.maxLightingRadius = 10,
				.maxHealth = 5,
			},
			[PIECE_TYPE_ARLO] = {
				.type = PIECE_TYPE_ARLO,
				.name = "Arlo", .initial = 'M',
				.maxCharge = 50,
				.maxMovementPoints = 2, .maxActionPoints = 3,
				.movementRange = 7,
				.maxLightingRadius = 10,
				.maxHealth = 5,
			},
			[PIECE_TYPE_TAYLOR] = {
				.type = PIECE_TYPE_TAYLOR,
				.name = "Taylor", .initial = 'W',
				.maxCharge = 50,
				.maxMovementPoints = 4, .maxActionPoints = 1,
				.movementRange = 7,
				.maxLightingRadius = 10,
				.maxHealth = 5,
			},
			[PIECE_TYPE_OPHELIA] = {
				.type = PIECE_TYPE_OPHELIA,
				.name = "Ophelia", .initial = 'R',
				.maxCharge = 50,
				.maxMovementPoints = 1, .maxActionPoints = 4,
				.movementRange = 7,
				.maxLightingRadius = 10,
				.maxHealth = 5,
			},
		},
		.charaCount = 4,
		.saveFileNumber = saveFileNumber
	};
	
	return savedFile;
	
}
