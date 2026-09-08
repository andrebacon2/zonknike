/*
 * infobox.h
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#ifndef HEADERS_INFOBOX_H_
#define HEADERS_INFOBOX_H_

#include <stddef.h>

// only allowed cross-include is gridcoords.h, which is used for the GridCoords struct
#include "gridcoords.h"

#define INFOBOX_ICON_SIZE 8

typedef enum InfoBoxIcon {
	INFOBOX_ICON_DRAG,
	INFOBOX_ICON_GRIDCOORDS,
	INFOBOX_ICON_IMPASSABLE,
	INFOBOX_ICON_LOCATION,
	INFOBOX_ICON_LOCKED,
	INFOBOX_ICON_PIECE,
} InfoBoxIcon;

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

#endif /* HEADERS_INFOBOX_H_ */
