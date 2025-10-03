#pragma once
#include "Grid.hpp"

class Simulation
{
    public:
        Simulation(int width, int height, int cellsize)
        : grid(width, height, cellsize), tgrid(width, height, cellsize), run(false) {};
        void Draw();
        void SetCellValue(int row, int col, int val);
        int CountLiveNeighbors(int row, int col);
        void Update();
        bool IsRunning(){return run;}
        void Start() {run = true;}
        void Stop() {run = false;}
        void ClearGrid();
        void CreateRandomState();
        void ToggleCell(int row, int col);
    private:
    Grid grid;
    Grid tgrid;
    bool run;
};