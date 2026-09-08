/*
 * safeload.h
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#ifndef HEADERS_SAFELOAD_H_
#define HEADERS_SAFELOAD_H_

#include <raylib.h>
#include <stdint.h>

Texture2D ugh_loadTexture(const char *filePath);
RenderTexture2D ugh_loadRenderTexture(const int32_t width, const int32_t height);
Image ugh_loadImage(const char *filePath);
Font ugh_loadFont(const char *filePath);

#endif /* HEADERS_SAFELOAD_H_ */
