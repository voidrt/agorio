#pragma once
#include <raylib.h>



//window and world size
inline constexpr int kWindowWidth = 1920;
inline constexpr int kWindowHeight = 1080;
inline constexpr int kWorldWidth =1920*8;
inline constexpr int kWorldHeight = 1080*8;

//simulation
inline constexpr int kSimulationSteps = 1;
inline constexpr int kAmebaCount = 1004;
inline constexpr int kAmebaMaxCount = 2000;
inline constexpr int kAmebaBaseSpeed = 70.0f;
inline constexpr int kGridCellSize = 240;
inline constexpr int kColumns = kWorldWidth / kGridCellSize;
inline constexpr int kRows = kWorldHeight / kGridCellSize;
inline constexpr float kDeltaTime = 0.016f;
inline constexpr Vector2 kWorldCenter = {.x = kWorldWidth / 2.0f, .y = kWorldHeight / 2.0f};

//visuals
inline constexpr float kAmebaBaseSize = 26.0f;
inline constexpr float kFoodSize = 13.0f;
inline constexpr float kAmebaMaxSize = kGridCellSize;
constexpr Color kAmebaColors[4] = {GREEN, RED, BLUE, YELLOW};