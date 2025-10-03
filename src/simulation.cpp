#include "simulation.hpp"
#include<vector>
#include<utility>
using namespace std;
void Simulation::Draw()
{
    grid.Draw();
}

void Simulation::SetCellValue(int row, int col, int value)
{
    grid.SetValue(row, col, value);
}

int Simulation::CountLiveNeighbors(int row, int col)
{
    int liveNeighbors = 0;
    vector<pair<int, int>> neighborOffsets = 
    {
        //here, {rowindex, columnindex}
        {-1, 0},//up
        {1, 0},//down
        {0, -1},//left
        {0, 1},//right
        {-1, -1},//top left
        {-1, 1},//top right
        {1, -1},//bottom left
        {1, 1}//bottom right
    };

    for(const auto& offset : neighborOffsets)
    {
        int neighborRow = (row + offset.first + grid.GetRows()) % grid.GetRows();
        int neighborCol = (col + offset.second + grid.GetCols()) % grid.GetCols();
        liveNeighbors += grid.GetValue(neighborRow, neighborCol);
    }
    return liveNeighbors;
}

void Simulation::Update()
{
    if(IsRunning())
    {
        for(int row = 0; row < grid.GetRows(); row++)
        {
            for(int col = 0; col < grid.GetCols(); col++)
            {
                int liveNeighbors = CountLiveNeighbors(row, col);
                int cellValue = grid.GetValue(row, col);

                if(cellValue==1)
                {
                    if(liveNeighbors > 3 || liveNeighbors < 2)
                    {
                        tgrid.SetValue(row, col, 0);
                    }
                    else
                    {
                        tgrid.SetValue(row, col, 1);
                    }
                }
                else
                {
                    if(liveNeighbors==3)
                    {
                        tgrid.SetValue(row, col, 1);
                    }
                    else
                    {
                        tgrid.SetValue(row, col, 0);
                    }
                }
            }
        }
        grid = tgrid;
    }
}

void Simulation::ClearGrid()
{
    if(!IsRunning())
    {
        grid.Clear();
    }
}

void Simulation::CreateRandomState()
{
    if(!IsRunning())
    {
        grid.FillRandom();
    }
}

void Simulation::ToggleCell(int row, int col)
{
    if(!IsRunning())
    {
        grid.ToggleCell(row, col);
    }
}
