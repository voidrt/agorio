#pragma once
#include <raylib.h>

//window and world size
inline constexpr int kWindowWidth = 1920;
inline constexpr int kWindowHeight = 1080;
inline constexpr int kWorldWidth =1920*8;
inline constexpr int kWorldHeight = 1080*8;

//simulation
inline constexpr int kSimulationSteps = 1;
inline constexpr int kParticleCount = 1004;
inline constexpr int kMaximumParticleCount = 2000;
inline constexpr int kColumnWidth = 240;
inline constexpr int kRowHeight = 240;
inline constexpr int kColumns = kWorldWidth / kColumnWidth;
inline constexpr int kRows = kWorldHeight / kRowHeight;
inline constexpr float kDeltaTime = 0.016f;
inline constexpr Vector2 kWorldCenter = {.x = kWorldWidth / 2.0f, .y = kWorldHeight / 2.0f};

//visuals
inline constexpr float kParticleBaseSize = 23.0f;
inline constexpr float kParticleMaxSize = kRowHeight;