#include <iostream>
#include "Game.h"
#include "Pieces.h"
#include <vector>
#include "Rook.h"
using namespace std;

// Constructor for the Rook class
Rook::Rook(int color)
{
    // Store the color of the rook (1 = white, 0 = black)
    isWhite = color;

    // Rook starts alive
    isAlive = true;

    // Load the texture for the rook based on its color
    blackRook.loadFromFile("Textures/b_rook.png");   // black rook image
    whiteRook.loadFromFile("Textures/w_rook.png");   // white rook image

    // occupied_value = 1 means "this piece is a rook" on our board array
    occupied_value = 1;

    // Initial row position depends on color:
    // Black pieces start at row 0, white pieces start at row 7
    x = (color == 0) ? 0 : 7;

    // Set the texture of the SFML sprite to the correct rook image
    piece.setTexture((color == 0) ? blackRook : whiteRook);

    // Point value used for scoring system (rook = 5)
    pointValue = 5;
}




// Generate and return all legal moves for this rook
vector<Square> Rook::getMoves(Square cells[][8], int x, int y)
{
    // Clear any previously calculated moves
    possibleMoves.clear();

    // Knight-like movement offsets:
    // These represent the 8 possible L-shaped moves
    int dx[8] = { 2,  2, -2, -2,  1,  1, -1, -1 };
    int dy[8] = { 1, -1,  1, -1,  2, -2,  2, -2 };

    // Loop through all 8 possible knight-style moves
    for (int i = 0; i < 8; i++)
    {
        // Check if new X is inside the board
        if (x + dx[i] > 7 || x + dx[i] < 0)
            continue;

        // Check if new Y is inside the board
        if (y + dy[i] > 7 || y + dy[i] < 0)
            continue;

        // If the target square contains a friendly piece → cannot move there
        if (cells[x + dx[i]][y + dy[i]].occupied_color == cells[x][y].occupied_color)
            continue;

        // If valid and not blocked, add this square to possible move list
        possibleMoves.push_back(cells[x + dx[i]][y + dy[i]]);
    }

    // Return the list of all legal knight-like moves for this rook
    return possibleMoves;
}
