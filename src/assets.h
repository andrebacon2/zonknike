/*
 * assets.h
 *
 *  Created on: Aug 27, 2026
 *      Author: andre
 */

#include <raylib.h>
#include <stdint.h>

typedef struct AtlasTexture {
	Texture *texture;
	int32_t x;
	int32_t y;
	int32_t width;
	int32_t height;
} AtlasTexture;
