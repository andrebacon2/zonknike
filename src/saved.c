/*
 * saved.c
 *
 *  Created on: Aug 28, 2026
 *      Author: andre
 */

#include "saved.h"

SavedFile loadSavedFile(const char *savedFileDir, const uint8_t saveFileNumber) {
	
	(void)savedFileDir; // Suppress unused variable warning for now

	return (SavedFile){
		.playtimeSeconds = 0.0l,
		.charas = {
			{ .type = PIECE_TYPE_DANIEL, .maxCharge = 50, .maxMovementPoints = 3, .maxActionPoints = 2 },
			/*{ .type = PIECE_TYPE_ARLO, .maxCharge = 50, .maxMovementPoints = 2, .maxActionPoints = 3 },
			{ .type = PIECE_TYPE_TAYLOR, .maxCharge = 50, .maxMovementPoints = 4, .maxActionPoints = 1 },
			{ .type = PIECE_TYPE_OPHELIA, .maxCharge = 50, .maxMovementPoints = 1, .maxActionPoints = 4 }*/
		},
		.danielName = "Daniel",
		.danielInitial = 'B',
		.charaCount = 1,
		.saveFileNumber = saveFileNumber
	};
	
}
