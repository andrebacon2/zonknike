/*
 * safeload.c
 *
 *  Created on: Aug 28, 2026
 *      Author: andre
 */

#include "headers/safeload.h"
#include <raylib.h>
#include <stdint.h>
#include <stdlib.h>

// Image data information
#define FALLBACK_WIDTH    2
#define FALLBACK_HEIGHT   2
#define FALLBACK_FORMAT   7          // raylib internal pixel format

static unsigned char FALLBACK_DATA[16] = { 0x0, 0x0, 0x0, 0xff, 0xff, 0x0, 0xff, 0xff, 0xff, 0x0, 0xff, 0xff, 0x0, 0x0, 0x0, 0xff };

#define EXIT_RENDER_TEXTURE_FAILURE 20

static Image fallbackImage = {
	.data = &FALLBACK_DATA,
	.width = FALLBACK_WIDTH,
	.height = FALLBACK_HEIGHT,
	.mipmaps = 1,
	.format = FALLBACK_FORMAT
};

Texture2D ugh_loadTexture(const char *filePath) {
	Texture2D texture = LoadTexture(filePath);
	if (!IsTextureValid(texture)) {
		UnloadTexture(texture);
		TraceLog(LOG_WARNING, "SAFELOAD: Using fallback texture instead of [%s]", filePath);
		return LoadTextureFromImage(fallbackImage);
	}
	return texture;
}

RenderTexture2D ugh_loadRenderTexture(const int32_t width, const int32_t height) {
	RenderTexture2D texture = LoadRenderTexture(width, height);
	if (!IsRenderTextureValid(texture)) {
		UnloadRenderTexture(texture);
		TraceLog(LOG_FATAL, "SAFELOAD: Cannot load RenderTexture2D; No fallback! Exiting!");
		exit(EXIT_RENDER_TEXTURE_FAILURE);
	}
	return texture;
}

Image ugh_loadImage(const char *filePath) {
	Image image = LoadImage(filePath);
	if (!IsImageValid(image)) {
		UnloadImage(image);
		TraceLog(LOG_WARNING, "SAFELOAD: Using fallback image instead of [%s]", filePath);
		return ImageCopy(fallbackImage);
	}
	return image;
}

Font ugh_loadFont(const char *filePath) {
	Font font = LoadFont(filePath);
	if (!IsFontValid(font)) {
		UnloadFont(font);
		TraceLog(LOG_WARNING, "SAFELOAD: Using fallback font instead of [%s]", filePath);
		return GetFontDefault();
	}
	return font;
}
