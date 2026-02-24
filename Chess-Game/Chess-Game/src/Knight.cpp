#include <iostream>
#include <vector>
#include "Square.h"
#include "Pieces.h"
#include "Knight.h"
using namespace std;

// -------------------------
// Knight Constructor
// -------------------------
Knight::Knight(int color)
{
    isWhite = color;                      // 1 = white knight, 0 = black knight
    isAlive = true;                       // Knight starts alive

    // Load textures for graphics
    blackKnight.loadFromFile("Textures/b_knight.png");
    whiteKnight.loadFromFile("Textures/w_knight.png");

    // Starting position:
    // Black knights start on row 0
    // White knights start on row 7
    x = (color == 0) ? 0 : 7;

    // Your system uses -1 for knights internally
    occupied_value = -1;

    // Apply correct texture based on piece color
    piece.setTexture((color == 0) ? blackKnight : whiteKnight);

    // Knight is worth 3 points in scoring
    pointValue = 3;
}


// ------------------------------------------------------
// SWAPPED BEHAVIOR: Knight now moves like a ROOK
// ------------------------------------------------------
// A normal knight moves in an L-shape.
// But in your custom rules, the knight moves like a rook:
//
//  • It can move up, down, left, right
//  • It keeps moving until it hits:
//      - board boundary
//      - its own piece (STOP)
//      - enemy piece (CAPTURE + STOP)
// ------------------------------------------------------
std::vector<Square> Knight::getMoves(Square Cells[][8], int x, int y)
{
    possibleMoves.clear(); // Clear previous moves

    // ------------------------------------------------------
    // 1. Move UP (x decreases)
    // ------------------------------------------------------
    int r = x - 1;
    while (r >= 0) // stay inside board
    {
        if (Cells[r][y].occupied_value == 0)                // empty → valid move
            possibleMoves.push_back(Cells[r][y]);

        else if (Cells[r][y].occupied_color == Cells[x][y].occupied_color)
            break;                                          // own piece blocks path

        else                                                // enemy piece → capture allowed
        {
            possibleMoves.push_back(Cells[r][y]);
            break;                                          // stop after capturing
        }

        r--;                                                // keep moving upward
    }



    // ------------------------------------------------------
    // 2. Move DOWN (x increases)
    // ------------------------------------------------------
    r = x + 1;
    while (r <= 7)
    {
        if (Cells[r][y].occupied_value == 0)
            possibleMoves.push_back(Cells[r][y]);

        else if (Cells[r][y].occupied_color == Cells[x][y].occupied_color)
            break;

        else
        {
            possibleMoves.push_back(Cells[r][y]);
            break;
        }

        r++;
    }



    // ------------------------------------------------------
    // 3. Move LEFT (y decreases)
    // ------------------------------------------------------
    r = y - 1;
    while (r >= 0)
    {
        if (Cells[x][r].occupied_value == 0)
            possibleMoves.push_back(Cells[x][r]);

        else if (Cells[x][r].occupied_color == Cells[x][y].occupied_color)
            break;

        else
        {
            possibleMoves.push_back(Cells[x][r]);
            break;
        }

        r--;
    }



    // ------------------------------------------------------
    // 4. Move RIGHT (y increases)
    // ------------------------------------------------------
    r = y + 1;
    while (r <= 7)
    {
        if (Cells[x][r].occupied_value == 0)
            possibleMoves.push_back(Cells[x][r]);

        else if (Cells[x][r].occupied_color == Cells[x][y].occupied_color)
            break;

        else
        {
            possibleMoves.push_back(Cells[x][r]);
            break;
        }

        r++;
    }


    // Return all possible rook-like moves for this knight
    return possibleMoves;
}
