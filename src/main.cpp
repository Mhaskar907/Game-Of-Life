#include <raylib.h>
#include<iostream>
#include "simulation.hpp"

int main()
{
    Color Grey = {29, 29, 29, 255};
    const int WindowWidth = 900;
    const int WindowHeight = 900;
    const int CellSize = 15;
    int FPS = 12;

    InitWindow(WindowWidth, WindowHeight, "C++ MiniProject (Conway's game of life)");
    SetTargetFPS(FPS);
    Simulation simulation(WindowWidth, WindowHeight, CellSize);

    //simulation loop

    while(WindowShouldClose()==false)
    {
        //Event handling
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
        Vector2 mousePosition = GetMousePosition();
        int row = mousePosition.y / CellSize;
        int col = mousePosition.x / CellSize;
        simulation.ToggleCell(row, col);
        }

        if(IsKeyPressed(KEY_ENTER))
        {
            simulation.Start();
            SetWindowTitle("Running");
        }
        else if(IsKeyPressed(KEY_SPACE))
        {
            simulation.Stop();
            SetWindowTitle("Stopped");
        }
        else if(IsKeyPressed(KEY_UP))
        {
            FPS += 2;
            SetTargetFPS(FPS);
        }
        else if(IsKeyPressed(KEY_DOWN))
        {
            if(FPS > 5)
            {
                FPS -= 2;
                SetTargetFPS(FPS);
            }
        }
        else if(IsKeyPressed(KEY_R))
        {
            simulation.CreateRandomState();
        }
        else if(IsKeyPressed(KEY_C))
        {
            simulation.ClearGrid();
        }

        //Updating state
        simulation.Update();

        //Drawing
        BeginDrawing();
        ClearBackground(Grey);
        simulation.Draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}