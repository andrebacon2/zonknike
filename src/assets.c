/*
 * assets.c
 *
 *  Created on: Aug 28, 2026
 *      Author: andre
 */

#include <raylib.h>

void updateLevelSongIfNeeded(Music music, const char *levelSongDir) {
	
	if (IsMusicStreamPlaying(music)) return; // Music is already playing, no need to update
	
	(void)levelSongDir; // Suppress unused variable warning for now
	
}
