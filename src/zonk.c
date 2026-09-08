/*
 ============================================================================
 Name        : zonk.c
 Author      : Andre Bacon
 Version     :
 Copyright   : Copyright 2025 Andre Bacon
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <assert.h>

#include <math.h>
#include <raylib.h>
#include <stdlib.h>

#include "headers/exec.h"
#include "headers/main.h"
#include "headers/game.h"
#include "headers/saved.h"
#include "headers/title.h"

#define UNLIMITED_FPS 0

typedef enum ApplicationState {
	APPLICATION_STATE_GAME,
	APPLICATION_STATE_TITLE_SCREEN,
} ApplicationState;

typedef struct Application {
	SavedFile *savedFile;
	union {
		struct {
			GameWorld gameWorld;
			Palette *palette;
		} gameData;
		struct {
			TitleScreen titleScreen;
		} titleData;
	};
	ApplicationState state;
} Application;

static void updateSavedFilePlaytime(const Application *app, const InputData *input) {
	
	assert(app != NULL && "Application pointer cannot be NULL");
	assert(input != NULL && "InputData pointer cannot be NULL");
	assert(app->state != APPLICATION_STATE_TITLE_SCREEN && "Application state cannot be TITLE_SCREEN and have a save file loaded.");
	
	if (app->savedFile != NULL) {
		
		long double oldPlaytime = app->savedFile->playtimeSeconds;
		app->savedFile->playtimeSeconds += input->deltaTime;
		
		// ignore the warning about comparing floating-point numbers for equality, as exact equality is important here.
		#pragma GCC diagnostic push
		#pragma GCC diagnostic ignored "-Wfloat-equal"
		// allows clock to still advance even if the increment is too small to be represented in the long double type.
		if (oldPlaytime == app->savedFile->playtimeSeconds) {
			app->savedFile->playtimeSeconds = nexttowardl(app->savedFile->playtimeSeconds, HUGE_VALL);
		}
		#pragma GCC diagnostic pop
		
	}
	
}

static void updateApplication(Application *app, const InputData *input, Settings *settings) {
	assert(app != NULL && "Application pointer cannot be NULL");
	updateSavedFilePlaytime(app, input);
	switch (app->state) {
	case APPLICATION_STATE_GAME:
    	updateGame(&app->gameData.gameWorld, input, settings);
    	break;
	case APPLICATION_STATE_TITLE_SCREEN:
		updateTitleScreen(&app->titleData.titleScreen, input, settings);
		break;
	default:
		assert(false && "Unknown application state");
		break;
	}
}

static void drawApplication(const Application *app, const InputData *input, const Settings *settings) {
	assert(app != NULL && "Application pointer cannot be NULL");
	switch (app->state) {
	case APPLICATION_STATE_GAME:
		drawGame(&app->gameData.gameWorld, app->savedFile, app->gameData.palette, input, settings);
		break;
	case APPLICATION_STATE_TITLE_SCREEN:
		drawTitleScreen(&app->titleData.titleScreen, input, settings);
		break;
	default:
		assert(false && "Unknown application state!");
		break;
	}
}

static void destroyApplication(Application *app) {
	assert(app != NULL && "Application pointer cannot be NULL");
	switch (app->state) {
	case APPLICATION_STATE_GAME:
		destroyGameWorld(&app->gameData.gameWorld);
		unloadPalette(app->gameData.palette);
		break;
	case APPLICATION_STATE_TITLE_SCREEN:
		destroyTitleScreen(&app->titleData.titleScreen);
		break;
	default:
		assert(false && "Unknown application state");
		break;
	}
	free(app->savedFile);
}

Application application = {0};



int main(void) {
	
	// function prototype
	SavedFile *loadSavedFile(const char *savedFileDir, const uint8_t saveFileNumber);
	void initializeSinCosTables();
	
	//--------------------------------------------------------------------------------------
    // Initialization
    //--------------------------------------------------------------------------------------
    
    initializeSinCosTables();
    
    Settings settings = {
		.windowProperties = {
			.width = 1600,
			.height = 600,
			.targetFps = 0,
			.title = "Konike"
		},
		.logLevel = LOG_DEBUG,
		.uiScale = 2,
		.moonwalkingModeEnabled = false,
		.useProgrammerNumbersInInfoBox = false,
		.displayVersionInformation = true,
		.displayDebugInformation = true,
		.displayFps = true,
		.showFilmGrain = false,
		.windowResizingEnabled = true
	};
    
    if (settings.windowResizingEnabled) SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    SetTraceLogLevel(settings.logLevel);
    InitWindow(settings.windowProperties.width, settings.windowProperties.height, settings.windowProperties.title);
    InitAudioDevice(); // Initialize audio device
    SetTargetFPS(settings.windowProperties.targetFps);
    
    application.savedFile = loadSavedFile("resources_/saves_", 1);
    
    application.state = APPLICATION_STATE_GAME;
    
	application.gameData.gameWorld = createGameWorld("0Level", application.savedFile, 20);
	Vector2 pieceAnimationsStart[4] = {
		(Vector2){ 0, 80 }, // Daniel
		(Vector2){ 260, 80 }, // Arlo
		(Vector2){ 540, 80 }, // Taylor
		(Vector2){ 540, 320 }  // Ophelia
	};
	Vector2 finderAnimationsStart[] = {
		(Vector2){ 60, 60 },   // Chromatic Red (4 frames)
		(Vector2){ 140, 60 },  // Chromatic Green (2 frames)
		(Vector2){ 180, 60 },  // Chromatic Purple (2 frames)
		(Vector2){ 220, 60 },   // Polar E-W (1 frame)
		(Vector2){ 240, 60 }   // Lucky (8 frames)
	};
	Vector2 charaPortraits[4] = {
		(Vector2){ 0, 400 }, // Daniel
		(Vector2){ 100, 400 }, // Arlo
		(Vector2){ 200, 400 }, // Taylor
		(Vector2){ 300, 400 }  // Ophelia
	};
	application.gameData.palette = loadPalette(
		"resources_/GameWorldAtlas.png", 20, 
		(Vector2){ 0, 0 }, (Vector2){ 0, 20 }, 
		(Vector2){ 0, 60 }, (Vector2){ 320, 20 }, 
		(Vector2){ 0, 504 }, pieceAnimationsStart,
		finderAnimationsStart, (Vector2){ 0, 512 }, charaPortraits,
		(Vector2){ 340, 20 }, (Vector2){ 348, 20 },
		(Vector2){ 356, 20 }, (Vector2){ 356, 30 },
		(Vector2){ 340, 50 }, (Vector2){ 347, 50 },
		"resources_/PixelOperator.ttf", 16);
	
    // Main game loop
    while (!WindowShouldClose()) {    // Detect window close button or ESC key
    	
    	//----------------------------------------------------------------------------------
        // Update
        //----------------------------------------------------------------------------------
        InputData input = getInput();
        checkWindowResize(&settings.windowProperties);
		updateApplication(&application, &input, &settings);
        //----------------------------------------------------------------------------------
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            drawApplication(&application, &input, &settings);
			if (settings.displayFps) DrawFPS(4, 4);
			
        EndDrawing();
        
	}
	
	//--------------------------------------------------------------------------------------
	// De-Initialization
    //--------------------------------------------------------------------------------------
    destroyApplication(&application);
    CloseAudioDevice();     // Close audio device (music streaming is automatically stopped)
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
