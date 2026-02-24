#include <iostream>
#include "Game.h"
#include "Pieces.h"
#include "Queen.h"

// -----------------------------
// Queen Constructor
// -----------------------------
Queen::Queen(int color)
{
    isWhite = color;                      // 1 = white queen, 0 = black queen
    isAlive = true;                       // Queen starts alive

    // Load textures for queen sprites
    blackQueen.loadFromFile("Textures/b_queen.png");
    whiteQueen.loadFromFile("Textures/w_queen.png");

    // Apply texture based on piece color
    piece.setTexture((color == 0) ? blackQueen : whiteQueen);

    // Starting positions:
    // Black queen: row 0, column 3
    // White queen: row 7, column 3
    x = (color == 0) ? 0 : 7;
    y = 3;

    // Queen internal code (you use 2 for Queens)
    occupied_value = 2;

    // Place queen on board visually
    piece.setPosition(y * 100.0f + 50.f, x * 100.0f + 50.f);

    // Center the sprite
    piece.setOrigin(sf::Vector2f(piece.getTexture()->getSize().x / 2,
                                 piece.getTexture()->getSize().y / 2));

    // Scale down queen sprite
    piece.setScale(sf::Vector2f(0.375f, 0.375f));

    // Queen’s score value
    pointValue = 9;
}


// --------------------------------------------------------------
// Queen Movement Logic
// --------------------------------------------------------------
// A Queen combines:
//   • Rook movement (horizontal & vertical)
//   • Bishop movement (diagonals)
//
// So she moves:
//   ↘ ↙ ↖ ↗   (4 diagonals)
//   ↑ ↓ ← →   (4 straight lines)
//
// Movement continues until:
//   - It hits board boundary
//   - It hits own piece (stop)
//   - It hits enemy piece (capture + stop)
// --------------------------------------------------------------
vector<Square> Queen::getMoves(Square cells[][8], int x, int y)
{
    possibleMoves.clear();

    // --------------------------------------------------------------
    // 1. DIAGONAL MOVES
    // --------------------------------------------------------------

    // ----- Down-Right (x+1, y+1) -----
    int a = x + 1, b = y + 1;
    while (a <= 7 && b <= 7)
    {
        if (cells[a][b].occupied_value == 0)                   // empty → valid
            possibleMoves.push_back(cells[a][b]);

        else if (cells[a][b].occupied_color == cells[x][y].occupied_color)
            break;                                             // own piece blocks

        else                                                   // enemy piece → capture
        {
            possibleMoves.push_back(cells[a][b]);
            break;
        }

        a++; b++;                                              // move further along diagonal
    }


    // ----- Down-Left (x+1, y-1) -----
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


    // ----- Up-Left (x-1, y-1) -----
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


    // ----- Up-Right (x-1, y+1) -----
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


    // --------------------------------------------------------------
    // 2. STRAIGHT MOVES (Rook-style)
    // --------------------------------------------------------------

    // ----- Move UP (x decreases) -----
    int r = x - 1;
    while (r >= 0)
    {
        if (cells[r][y].occupied_value == 0)
            possibleMoves.push_back(cells[r][y]);

        else if (cells[r][y].occupied_color == cells[x][y].occupied_color)
            break;

        else
        {
            possibleMoves.push_back(cells[r][y]);
            break;
        }

        r--;
    }


    // ----- Move DOWN (x increases) -----
    r = x + 1;
    while (r <= 7)
    {
        if (cells[r][y].occupied_value == 0)
            possibleMoves.push_back(cells[r][y]);

        else if (cells[r][y].occupied_color == cells[x][y].occupied_color)
            break;

        else
        {
            possibleMoves.push_back(cells[r][y]);
            break;
        }

        r++;
    }


    // ----- Move LEFT (y decreases) -----
    r = y - 1;
    while (r >= 0)
    {
        if (cells[x][r].occupied_value == 0)
            possibleMoves.push_back(cells[x][r]);

        else if (cells[x][r].occupied_color == cells[x][y].occupied_color)
            break;

        else
        {
            possibleMoves.push_back(cells[x][r]);
            break;
        }

        r--;
    }


    // ----- Move RIGHT (y increases) -----
    r = y + 1;
    while (r <= 7)
    {
        if (cells[x][r].occupied_value == 0)
            possibleMoves.push_back(cells[x][r]);

        else if (cells[x][r].occupied_color == cells[x][y].occupied_color)
            break;

        else
        {
            possibleMoves.push_back(cells[x][r]);
            break;
        }

        r++;
    }

    // Return all legal rook + bishop moves combined
    return possibleMoves;
}
