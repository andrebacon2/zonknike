/*
 * gridcoords.h
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#ifndef HEADERS_GRIDCOORDS_H_
#define HEADERS_GRIDCOORDS_H_

#include <raylib.h>
#include <stdint.h>

typedef struct GridCoords {
	int16_t x;
	int16_t y;
} GridCoords;

#define GridCoordsEquals(a, b) ((a).x == (b).x && (a).y == (b).y)

static inline GridCoords vector2ToGridCoords(const Vector2 position, const uint8_t tileSize) {
	return (GridCoords){
		.x = (int16_t)((position.x / tileSize)-(position.x < 0 ? 1 : 0)),
		.y = (int16_t)((position.y / tileSize)-(position.y < 0 ? 1 : 0))
	};
}

#endif /* HEADERS_GRIDCOORDS_H_ */
