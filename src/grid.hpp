#pragma once //ensures header file is only included once in compilation unit
#include<vector>
using namespace std;

class Grid
{
    public:
        Grid(int width, int height, int cellsize)
        : rows(height/cellsize), cols(width/cellsize), cellsize(cellsize), cells(rows, vector<int>(cols, 0)) {};
        void Draw();
        void SetValue(int row, int col, int value);
        int GetValue(int row, int col);
        bool IsWithinBounds(int row, int col);
        int GetRows(){return rows;}
        int GetCols(){return cols;}
        void FillRandom();
        void Clear();
        void ToggleCell(int row, int col);
    private:
        int rows;
        int cols;
        int cellsize;
        vector<vector<int>> cells;
};