#include <iostream>
#include <vector>
#include "Square.h"
#include "Pieces.h"
#include "King.h"
using namespace std;

// ------------------------------------------------------------
// KING CONSTRUCTOR
// Initializes the king with correct texture, position, and values
// ------------------------------------------------------------
King::King(int color)
{
    isWhite = color;          // 1 = white, 0 = black
    isAlive = true;           // King starts alive

    // Load textures for white and black king
    blackKing.loadFromFile("Textures/b_king.png");
    whiteKing.loadFromFile("Textures/w_king.png");

    // Apply correct texture depending on color
    piece.setTexture((color == 0) ? blackKing : whiteKing);

    // Set starting row:
    // Black king starts at row 0
    // White king starts at row 7
    x = (color == 0) ? 0 : 7;

    // Both kings start at column 4 (standard chess)
    y = 4;

    // occupied_value = 3 identifies the piece as a king
    occupied_value = 3;

    // Set graphical position on screen
    piece.setPosition(y * 100.0f + 50.f, x * 100.f + 50.f);

    // Center the sprite
    piece.setOrigin(sf::Vector2f(
        piece.getTexture()->getSize().x / 2,
        piece.getTexture()->getSize().y / 2));

    // Scale king image to fit board square
    piece.setScale(sf::Vector2f(0.375f, 0.375f));

    // King has 0 points (game ends if captured)
    pointValue = 0;
}



// ------------------------------------------------------------
// KING MOVEMENT — moves 1 square in any direction
// ------------------------------------------------------------
vector<Square> King::getMoves(Square Cells[][8], int x, int y)
{
    possibleMoves.clear();

    // These arrays represent the 8 directions a king can move:
    int dx[] = {1,  1,  1, -1, -1, -1, 0,  0};
    int dy[] = {1, -1,  0, -1,  1,  0, -1, 1};

    // Try all 8 possible directions
    for (int i = 0; i < 8; i++)
    {
        // Reject moves that leave the board
        if (x + dx[i] > 7 || x + dx[i] < 0)
            continue;
        if (y + dy[i] > 7 || y + dy[i] < 0)
            continue;

        // Reject moves where the target square has a friendly piece
        if (Cells[x + dx[i]][y + dy[i]].occupied_color == Cells[x][y].occupied_color)
            continue;

        // Valid move → add it
        possibleMoves.push_back(Cells[x + dx[i]][y + dy[i]]);
    }

    return possibleMoves;
}



// ------------------------------------------------------------
// CHECK LOGIC — determines if the king is being attacked
// ------------------------------------------------------------
// This function checks attacks from:
// - Rooks / queens (straight lines)
// - Bishops / queens (diagonals)
// - Opposing kings (adjacent squares)
// - Opposing knights (L-shaped jumps)
// - Opposing pawns (diagonal forward attacks)
// ------------------------------------------------------------
bool King::isCheck(Square Cells[][8], int x, int y)
{
    int r = x + 1;

    // --------------------------------------------------------
    // CHECK ATTACKS FROM NORTH (downwards)
    // --------------------------------------------------------
    while (r < 8)
    {
        if (Cells[r][y].occupied_color == 0)
        {
            // Empty square → keep scanning
            r++;
            continue;
        }
        else if (Cells[r][y].occupied_color == Cells[x][y].occupied_color)
        {
            // Friendly piece blocks attack → stop looking in this direction
            break;
        }
        else
        {
            // Enemy piece: check if it's a rook or queen (straight-line attack)
            if (Cells[r][y].occupied_value == 2 ||   // queen
                Cells[r][y].occupied_value == 1)     // rook
                return true;

            // Otherwise enemy but not attacking → stop
            break;
        }
    }

    // --------------------------------------------------------
    // CHECK ATTACKS FROM SOUTH (upwards)
    // --------------------------------------------------------
    r = x - 1;
    while (r >= 0)
    {
        if (Cells[r][y].occupied_color == 0)
        {
            r--;
            continue;
        }
        else if (Cells[r][y].occupied_color == Cells[x][y].occupied_color)
            break;
        else
        {
            if (Cells[r][y].occupied_value == 2 || Cells[r][y].occupied_value == 1)
                return true;
            else
                break;
        }
    }

    // --------------------------------------------------------
    // CHECK ATTACKS FROM EAST (right)
    // --------------------------------------------------------
    r = y + 1;
    while (r < 8)
    {
        if (Cells[x][r].occupied_color == 0)
        {
            r++;
            continue;
        }
        else if (Cells[x][r].occupied_color == Cells[x][y].occupied_color)
            break;
        else
        {
            if (Cells[x][r].occupied_value == 2 || Cells[x][r].occupied_value == 1)
                return true;
            else
                break;
        }
    }

    // --------------------------------------------------------
    // CHECK ATTACKS FROM WEST (left)
    // --------------------------------------------------------
    r = y - 1;
    while (r >= 0)
    {
        if (Cells[x][r].occupied_color == 0)
        {
            r--;
            continue;
        }
        else if (Cells[x][r].occupied_color == Cells[x][y].occupied_color)
            break;
        else
        {
            if (Cells[x][r].occupied_value == 2 || Cells[x][r].occupied_value == 1)
                return true;
            else
                break;
        }
    }

    // --------------------------------------------------------
    // CHECK DIAGONAL ATTACKS (bishop or queen)
    // --------------------------------------------------------

    // Northeast
    int a = x + 1, b = y + 1;
    while (a < 8 && b < 8)
    {
        if (Cells[a][b].occupied_color == 0)
        {
            a++; b++;
            continue;
        }
        else if (Cells[a][b].occupied_color == Cells[x][y].occupied_color)
            break;
        else
        {
            if (Cells[a][b].occupied_value == 2 ||   // queen
                Cells[a][b].occupied_value == -2)    // bishop
                return true;
            else
                break;
        }
    }

    // Southeast
    a = x + 1; b = y - 1;
    while (a < 8 && b >= 0)
    {
        if (Cells[a][b].occupied_color == 0)
        {
            a++; b--;
            continue;
        }
        else if (Cells[a][b].occupied_color == Cells[x][y].occupied_color)
            break;
        else
        {
            if (Cells[a][b].occupied_value == 2 || Cells[a][b].occupied_value == -2)
                return true;
            else
                break;
        }
    }

    // Northwest
    a = x - 1; b = y + 1;
    while (a >= 0 && b < 8)
    {
        if (Cells[a][b].occupied_color == 0)
        {
            a--; b++;
            continue;
        }
        else if (Cells[a][b].occupied_color == Cells[x][y].occupied_color)
            break;
        else
        {
            if (Cells[a][b].occupied_value == 2 || Cells[a][b].occupied_value == -2)
                return true;
            else
                break;
        }
    }

    // Southwest
    a = x - 1; b = y - 1;
    while (a >= 0 && b >= 0)
    {
        if (Cells[a][b].occupied_color == 0)
        {
            a--; b--;
            continue;
        }
        else if (Cells[a][b].occupied_color == Cells[x][y].occupied_color)
            break;
        else
        {
            if (Cells[a][b].occupied_value == 2 || Cells[a][b].occupied_value == -2)
                return true;
            else
                break;
        }
    }

    
    // CHECK ADJACENT KING (enemy king beside this king)
   
    int dx2[] = {0, 0, 1, 1, 1, -1, -1, -1};
    int dy2[] = {1, -1, 1, -1, 0, 0, -1, 1};

    for (int i = 0; i < 8; i++)
    {
        if (Cells[x + dx2[i]][y + dy2[i]].occupied_color != Cells[x][y].occupied_color &&
            Cells[x + dx2[i]][y + dy2[i]].occupied_value == 3)
        {
            return true;
        }
    }

   
    // CHECK KNIGHT ATTACKS
    int kx[] = {2, 2, -2, -2, 1, 1, -1, -1};
    int ky[] = {1, -1, 1, -1, 2, -2, 2, -2};

    for (int i = 0; i < 8; i++)
    {
        if (Cells[x + kx[i]][y + ky[i]].occupied_color != Cells[x][y].occupied_color &&
            Cells[x + kx[i]][y + ky[i]].occupied_value == -1)   // knight
        {
            return true;
        }
    }

    // --------------------------------------------------------
    // CHECK PAWN ATTACKS
    // --------------------------------------------------------

    // If king is white, black pawns attack from below (x+1)
    if (Cells[x][y].occupied_color == 1)
    {
        if (x < 8 && y > 0 &&
            Cells[x + 1][y - 1].occupied_value == -3)   // black pawn
            return true;

        if (x < 8 && y < 8 &&
            Cells[x + 1][y + 1].occupied_value == -3)
            return true;
    }

    // If king is black, white pawns attack from above (x-1)
    else if (Cells[x][y].occupied_color == -1)
    {
        if (x > 0 && y > 0 &&
            Cells[x - 1][y - 1].occupied_value == -3)
            return true;

        if (x > 0 && y < 8 &&
            Cells[x - 1][y + 1].occupied_value == -3)
            return true;
    }

    // No threats found → king is safe
    return false;
}



// ------------------------------------------------------------
// CHECKMATE = king is in check AND has no legal moves
// ------------------------------------------------------------
bool King::isCheckmate(Square Cells[][8], int x, int y)
{
    if (!possibleMoves.size() && isCheck(Cells, x, y))
        return true;
    return false;
}



// ------------------------------------------------------------
// STALEMATE = king is NOT in check but has no legal moves
// ------------------------------------------------------------
bool King::isStaleMate(Square Cells[][8], int x, int y)
{
    if (!possibleMoves.size() && !isCheck(Cells, x, y))
        return true;
    return false;
}
