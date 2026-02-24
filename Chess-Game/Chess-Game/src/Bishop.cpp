#include <iostream>
#include "Game.h"
#include <vector>
#include "Pieces.h"
#include "Bishop.h"
using namespace std;

// -------------------------
// Bishop Constructor
// -------------------------
Bishop::Bishop(int color)
{
    isWhite = color;                     // 1 = white bishop, 0 = black bishop
    isAlive = true;                      // Bishop starts alive

    // Load textures for bishop sprites
    blackBishop.loadFromFile("Textures/b_bishop.png");
    whiteBishop.loadFromFile("Textures/w_bishop.png");

    // Set starting row:
    // Black bishops start on row 0
    // White bishops start on row 7
    x = (color == 0) ? 0 : 7;

    // Internally bishop uses -2 (your code structure)
    occupied_value = -2;

    // Apply texture based on bishop color
    piece.setTexture((color == 0) ? blackBishop : whiteBishop);

    // Bishop is worth 3 points in scoring
    pointValue = 3;
}


// -------------------------
// Bishop Movement Logic
// -------------------------
// Bishops move diagonally in all 4 diagonal directions.
//
// Directions:
//  1. Down-Right   (x+1, y+1)
//  2. Down-Left    (x+1, y-1)
//  3. Up-Left      (x-1, y-1)
//  4. Up-Right     (x-1, y+1)
//
// Bishop moves until:
//  - It hits edge of board
//  - It hits its own piece (stop)
//  - It hits opponent piece (can capture; stop)
// -------------------------
vector<Square> Bishop::getMoves(Square cells[][8], int x, int y)
{
    possibleMoves.clear(); // fresh start

    // ------------------------------------
    // 1. DOWN-RIGHT (x+1, y+1)
    // ------------------------------------
    int a = x + 1, b = y + 1;
    while (a <= 7 && b <= 7)                // stay inside board
    {
        if (cells[a][b].occupied_value == 0)    // empty square → valid move
            possibleMoves.push_back(cells[a][b]);

        else if (cells[a][b].occupied_color == cells[x][y].occupied_color)
            break;                              // own piece blocks movement

        else                                     // opponent piece → capture allowed
        {
            possibleMoves.push_back(cells[a][b]);
            break;                              // cannot move past capture
        }

        a++; b++;                                // keep moving diagonally
    }


    // ------------------------------------
    // 2. DOWN-LEFT (x+1, y-1)
    // ------------------------------------
    a = x + 1; b = y - 1;
    while (a <= 7 && b >= 0)
    {
        if (cells[a][b].occupied_value == 0)
            possibleMoves.push_back(cells[a][b]);
        else if (cells[a][b].occupied_color == cells[x][y].occupied_color)
            break;
        else
        {
            possibleMoves.push_back(cells[a][b]);
            break;
        }
        a++; b--;
    }


    // ------------------------------------
    // 3. UP-LEFT (x-1, y-1)
    // ------------------------------------
    a = x - 1; b = y - 1;
    while (a >= 0 && b >= 0)
    {
        if (cells[a][b].occupied_value == 0)
            possibleMoves.push_back(cells[a][b]);
        else if (cells[a][b].occupied_color == cells[x][y].occupied_color)
            break;
        else
        {
            possibleMoves.push_back(cells[a][b]);
            break;
        }
        a--; b--;
    }


    // ------------------------------------
    // 4. UP-RIGHT (x-1, y+1)
    // ------------------------------------
    a = x - 1; b = y + 1;
    while (a >= 0 && b <= 7)
    {
        if (cells[a][b].occupied_value == 0)
            possibleMoves.push_back(cells[a][b]);
        else if (cells[a][b].occupied_color == cells[x][y].occupied_color)
            break;
        else
        {
            possibleMoves.push_back(cells[a][b]);
            break;
        }
        a--; b++;
    }

    return possibleMoves;  // return all legal moves
}
