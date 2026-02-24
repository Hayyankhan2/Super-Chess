#include <iostream>
#include "Game.h"
#include "Pieces.h"
#include "Pawn.h"

// Constructor for Pawn class
Pawn::Pawn(int color)
{
    isWhite = color;                  // 1 = white pawn, 0 = black pawn
    isAlive = true;                   // Pawn starts alive

    // Load the correct pawn texture based on color
    blackPawn.loadFromFile("Textures/b_pawn.png");
    whitePawn.loadFromFile("Textures/w_pawn.png");

    // Set starting row:
    // Black pawns start at row 1
    // White pawns start at row 6
    x = (color == 0) ? 1 : 6;

    // Set sprite texture
    piece.setTexture((color == 0) ? blackPawn : whitePawn);

    // Pawn's internal board value
    // Your system uses -3 for ALL pawns
    occupied_value = -3;

    // Pawn is worth 1 point (used in scoring system)
    pointValue = 1;
}

// Calculate all legal moves for the pawn
vector<Square> Pawn::getMoves(Square cells[][8], int x, int y)
{
    possibleMoves.clear(); // Reset previous moves

    // -------------------------
    // CASE 1: BLACK PAWN LOGIC
    // Black pawns move DOWN (towards increasing x)
    // -------------------------
    if (cells[x][y].occupied_color == -1)
    {
        // BLACK pawn double-step (only from row 1)
        if (x == 1)
            // Only possible if both squares are empty
            if (cells[x + 2][y].occupied_color == 0 && 
                cells[x + 1][y].occupied_color == 0)
                possibleMoves.push_back(cells[x + 2][y]);

        // BLACK pawn single-step forward if square is empty
        if (x != 7) // stay inside board
            if (cells[x + 1][y].occupied_value == 0 && 
                cells[x + 1][y].occupied_color == 0)
                possibleMoves.push_back(cells[x + 1][y]);

        // BLACK pawn capture: bottom-left (toward +x, -y)
        if (y != 0 && x != 7 && cells[x + 1][y - 1].occupied_color == 1)
            possibleMoves.push_back(cells[x + 1][y - 1]);

        // BLACK pawn capture: bottom-right (toward +x, +y)
        if (y != 7 && x != 7 && cells[x + 1][y + 1].occupied_color == 1)
            possibleMoves.push_back(cells[x + 1][y + 1]);
    }

    // -------------------------
    // CASE 2: WHITE PAWN LOGIC
    // White pawns move UP (towards decreasing x)
    // -------------------------
    if (cells[x][y].occupied_color == 1)
    {
        // WHITE pawn double-step (only from row 6)
        if (x == 6)
            if (cells[x - 2][y].occupied_color == 0 &&
                cells[x - 1][y].occupied_color == 0)
                possibleMoves.push_back(cells[x - 2][y]);

        // WHITE pawn single-step forward
        if (x != 0)
            if (cells[x - 1][y].occupied_value == 0 &&
                cells[x - 1][y].occupied_color == 0)
                possibleMoves.push_back(cells[x - 1][y]);

        // WHITE pawn capture: top-left (toward -x, -y)
        if (y != 0 && x != 0 && cells[x - 1][y - 1].occupied_color == -1)
            possibleMoves.push_back(cells[x - 1][y - 1]);

        // WHITE pawn capture: top-right (toward -x, +y)
        if (y != 7 && x != 0 && cells[x - 1][y + 1].occupied_color == -1)
            possibleMoves.push_back(cells[x - 1][y + 1]);
    }

    // Return all calculated legal moves
    return possibleMoves;
}
