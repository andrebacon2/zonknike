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

#include <raylib.h>

#include "exec.h"
#include "game.h"
#include "saved.h"
#include "title.h"

#define UNLIMITED_FPS 0

typedef enum ApplicationState {
	APPLICATION_STATE_GAME,
	APPLICATION_STATE_TITLE_SCREEN,
} ApplicationState;

typedef struct Application {
	union {
		struct {
			GameWorld gameWorld;
			Palette palette;
		} gameData;
		struct {
			TitleScreen titleScreen;
		} titleData;
	};
	ApplicationState state;
} Application;

static void updateApplication(Application *app, const InputData *input, Settings *settings) {
	assert(app != NULL && "Application pointer cannot be NULL");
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
		drawGame(&app->gameData.gameWorld, &app->gameData.palette, input, settings);
		break;
	case APPLICATION_STATE_TITLE_SCREEN:
		drawTitleScreen(&app->titleData.titleScreen, input, settings);
		break;
	default:
		assert(false && "Unknown application state");
		break;
	}
}

static void destroyApplication(Application *app) {
	assert(app != NULL && "Application pointer cannot be NULL");
	switch (app->state) {
	case APPLICATION_STATE_GAME:
		destroyGameWorld(&app->gameData.gameWorld);
		unloadPalette(&app->gameData.palette);
		break;
	case APPLICATION_STATE_TITLE_SCREEN:
		destroyTitleScreen(&app->titleData.titleScreen);
		break;
	default:
		assert(false && "Unknown application state");
		break;
	}
}

Application application = {0};

int main(void) {
	
	//--------------------------------------------------------------------------------------
    // Initialization
    //--------------------------------------------------------------------------------------
    
    Settings settings = {
		.windowProperties = {
			.width = 1600,
			.height = 600,
			.targetFps = UNLIMITED_FPS,
			.title = "Konike"
		},
		.logLevel = LOG_DEBUG,
		.uiScale = 2,
		.moonwalkingModeEnabled = false,
		.useProgrammerNumbersInInfoBox = false
	};
    
    SetTraceLogLevel(settings.logLevel);
    InitWindow(settings.windowProperties.width, settings.windowProperties.height, settings.windowProperties.title);
    InitAudioDevice(); // Initialize audio device
    SetTargetFPS(settings.windowProperties.targetFps);
    
    SavedFile savedFile = loadSavedFile("resources_/saves_", 1);
    
    application.state = APPLICATION_STATE_GAME;
    
	application.gameData.gameWorld = createGameWorld("0Level", &savedFile);
    application.gameData.palette = loadPalette((const char*[]) {
		[TILE_TYPE_GRASS] = "resources_/TileImages/Grass.png",
		[TILE_TYPE_COBBLESTONE] = "resources_/TileImages/StoneFloor.png",
		[TILE_TYPE_REDBRICK] = "resources_/TileImages/Brick.png",
		[TILE_TYPE_STONE_BRICK] = "resources_/TileImages/StoneBrick.png",
		[TILE_TYPE_HARDWOOD] = "resources_/TileImages/Hardwood.png",
		[TILE_TYPE_CONCRETE] = "resources_/TileImages/ConcretePath.png",
		[TILE_TYPE_RED_LINOLEUM] = "resources_/TileImages/RedLinoleum.png",
		[TILE_TYPE_GREEN_LINOLEUM] = "resources_/TileImages/GreenLinoleum.png",
		[TILE_TYPE_BLUE_LINOLEUM] = "resources_/TileImages/BlueLinoleum.png",
		[TILE_TYPE_PURPLE_LINOLEUM] = "resources_/TileImages/PurpleLinoleum.png",
		[TILE_TYPE_IMPASSABLE_GRASS] = "resources_/TileImages/Grass.png", // TODO: handle duplicate textures
		[TILE_TYPE_TREE] = "resources_/TileImages/Grass.png", // TODO: handle duplicate textures
		[TILE_TYPE_VOID] = "resources_/TileImages/Void.png",
		[TILE_TYPE_WOOD_WALL] = "resources_/TileImages/WoodWall.png",
		[TILE_TYPE_STEEL_WALL] = "resources_/TileImages/SteelWall.png",
		[TILE_TYPE_WOOD_SIDING] = "resources_/TileImages/WoodSiding.png"
	}, 
	"resources_/WallImages",
	(const char*[]) {
		"resources_/TileSelectionImages/TileSelectionDark.png",
		"resources_/TileSelectionImages/TileSelectionLight.png"	
	},
	"resources_/TreeImages/DefaultTree.png",
	(const char*[]) {
		[INFOBOX_ICON_DRAG] = "resources_/InfoBoxIcons/DragIcon.png",
		[INFOBOX_ICON_LOCATION] = "resources_/InfoBoxIcons/LocationIconNew.png",
		[INFOBOX_ICON_GRIDCOORDS] = "resources_/InfoBoxIcons/GridCoordsIcon.png",
		[INFOBOX_ICON_IMPASSABLE] = "resources_/InfoBoxIcons/ImpassableIcon.png",
		[INFOBOX_ICON_LOCKED] = "resources_/InfoBoxIcons/LockedDoorIcon.png",
		[INFOBOX_ICON_PIECE] = "resources_/InfoBoxIcons/PieceIcon.png"
	},
	"resources_/TileSelectionImages/InfoBoxSelection.png",
	"resources_/PixelOperator.ttf", 16,
	(const char*[]) {
		[PIECE_TYPE_DANIEL] = "resources_/PieceAnimations/Daniel",
		[PIECE_TYPE_ARLO] = "resources_/PieceAnimations/Daniel",
		[PIECE_TYPE_TAYLOR] = "resources_/PieceAnimations/Daniel",
		[PIECE_TYPE_OPHELIA] = "resources_/PieceAnimations/Daniel"
	});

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
			DrawFPS(4, 4);
			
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
