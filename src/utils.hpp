#pragma once

#include <raylib.h>
#include <climits>
#include <raymath.h>

#include "constants.hpp"
#include <array>
#include <vector>

using Grid = std::array<std::array<std::vector<int>, kColumns>, kRows>;

struct Utils
{
    static float GetRandomFValue(const float min, const float max)
    {
        return min + ((max - min) * static_cast<float>((GetRandomValue(1, INT_MAX)) / static_cast<float>(INT_MAX))); // NOLINT(*-narrowing-conversions)
    }

    static float GetRandomFNormalized()
    {
        const float random = GetRandomFValue(-1, 1);
        return (random / abs(random));
    }

    static void HandleSimulationControl(Camera2D& camera, bool& isPaused)
    {
        camera.zoom = Clamp(expf(logf(camera.zoom) + ((float)GetMouseWheelMove() * 0.075f)), 0.1f, 3.5f);
        if (IsKeyPressed(KEY_SPACE))
        {
            isPaused = !isPaused;
        }

        if (IsKeyDown(KEY_W))
        {
            camera.target.y -= 5.0f * (1/camera.zoom);
        }
        if (IsKeyDown(KEY_A))
        {
            camera.target.x -= 5.0f * (1/camera.zoom);
        }
        if (IsKeyDown(KEY_D))
        {
            camera.target.x += 5.0f * (1/camera.zoom);
        }
        if (IsKeyDown(KEY_S))
        {
            camera.target.y += 5.0f * (1/camera.zoom);
        }

    }

    static Vector2 VectorMod(Vector2 vector, const Vector2 worldSpace)
    {
        if (vector.x > (worldSpace.x))
        {
            vector.x -= worldSpace.x;
        }
        else if (vector.x < 0)
        {
            vector.x += worldSpace.x;
        }
        if (vector.y > (worldSpace.y))
        {
            vector.y -= worldSpace.y;
        }
        else if (vector.y < 0)
        {
            vector.y += worldSpace.y;
        }
        return vector;
    }

};
