/*
 * camera.c
 *
 *  Created on: Sep 4, 2026
 *      Author: andre
 */

#include "headers/exec.h"
#include <raylib.h>
#include <raymath.h>
#include <stddef.h>

// ------------------------------------------------------------------------------------
// Camera movement and zooming functions
// ------------------------------------------------------------------------------------

void moveCamera(Camera2D* camera, const InputData *input) {
	
	if (input->mouseButtonPressed[MOUSE_BUTTON_MIDDLE] && !input->mouseButtonHeld[MOUSE_BUTTON_LEFT]) SetMouseCursor(MOUSE_CURSOR_RESIZE_ALL);
	if (input->mouseButtonHeld[MOUSE_BUTTON_MIDDLE]) {
		camera->target = Vector2Add(camera->target, Vector2Scale(input->mouseDelta, -1.0f / camera->zoom));
	}
	if (input->mouseButtonReleased[MOUSE_BUTTON_MIDDLE] && !input->mouseButtonHeld[MOUSE_BUTTON_LEFT]) SetMouseCursor(MOUSE_CURSOR_DEFAULT);
	
	size_t i = 0;
	while (input->keyboardPressedBuffer[i] != KEY_NULL) {
		if (input->keyboardPressedBuffer[i] == KEY_EQUAL || input->keyboardPressedBuffer[i] == KEY_KP_ADD) {
			if (camera->zoom < 10.0f) ++camera->zoom; // Zoom in
		}
		if (input->keyboardPressedBuffer[i] == KEY_MINUS || input->keyboardPressedBuffer[i] == KEY_KP_SUBTRACT) {
			if (camera->zoom >= 2.0f) --camera->zoom; // Zoom out
		}
		++i;
	}
	
	if (!FloatEquals(input->mouseWheelDelta, 0.0f)) {
		if (input->mouseWheelDelta < 0.0f) {
			if (camera->zoom >= 2.0f) {
				Vector2 oldPos = GetScreenToWorld2D(input->mousePosition, *camera);
				--camera->zoom; // Zoom in
				Vector2 newPos = GetScreenToWorld2D(input->mousePosition, *camera);
				camera->target = Vector2Add(camera->target, Vector2Subtract(oldPos, newPos));
			}	
		} else {
			if (camera->zoom < 10.0f) {
				Vector2 oldPos = GetScreenToWorld2D(input->mousePosition, *camera);
				++camera->zoom; // Zoom in
				Vector2 newPos = GetScreenToWorld2D(input->mousePosition, *camera);
				camera->target = Vector2Add(camera->target, Vector2Subtract(oldPos, newPos));
			}
		}
	}
	
	float defaultMoveSpeed = 400.0f/camera->zoom; // Adjust this value to change the movement speed
	float moveSpeed = defaultMoveSpeed;
	
	i = 0;
	while (input->keyboardHeldBuffer[i] != KEY_NULL) {
		if (input->keyboardHeldBuffer[i] == KEY_LEFT_SHIFT || input->keyboardHeldBuffer[i] == KEY_RIGHT_SHIFT) {
			moveSpeed = defaultMoveSpeed*2.0f; // Double the speed when Shift is held
			break;
		} else if (input->keyboardHeldBuffer[i] == KEY_LEFT_CONTROL || input->keyboardHeldBuffer[i] == KEY_RIGHT_CONTROL) {
			moveSpeed = defaultMoveSpeed*0.5f; // Halve the speed when Control is held
			break;
		}
		++i;
	}
	
	moveSpeed *= (float)input->deltaTime;
	
	i = 0;
	while (input->keyboardHeldBuffer[i] != KEY_NULL) {
		if (input->keyboardHeldBuffer[i] == KEY_W || input->keyboardHeldBuffer[i] == KEY_UP) {
			camera->target.y -= moveSpeed;
		}
		if (input->keyboardHeldBuffer[i] == KEY_A || input->keyboardHeldBuffer[i] == KEY_LEFT) {
			camera->target.x -= moveSpeed;
		}
		if (input->keyboardHeldBuffer[i] == KEY_S || input->keyboardHeldBuffer[i] == KEY_DOWN) {
			camera->target.y += moveSpeed;
		}
		if (input->keyboardHeldBuffer[i] == KEY_D || input->keyboardHeldBuffer[i] == KEY_RIGHT) {
			camera->target.x += moveSpeed;
		}
		++i;
	}
	
}

void constrainCamera(Camera2D* camera, const int32_t minX, const int32_t minY, const int32_t maxX, const int32_t maxY) {
	
	camera->zoom = roundf(camera->zoom);
	
	if (camera->target.x < (float)minX) camera->target.x = (float)minX;
	if (camera->target.x > (float)maxX) camera->target.x = (float)maxX;
	if (camera->target.y < (float)minY) camera->target.y = (float)minY;
	if (camera->target.y > (float)maxY) camera->target.y = (float)maxY;
	
}
