#include <iostream>
#include <unistd.h>
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Pieces.h"
#include "Square.h"

Game::Game(sf::Color c1, sf::Color c2)
{
    font.loadFromFile("Textures/roboto.ttf");
    infoRestart.setFillColor(sf::Color::White);
    infoRestart.setOutlineThickness(-5.f);
    infoRestart.setOutlineColor(sf::Color::Black);
    infoRestart.setPosition(sf::Vector2f(850.f, 0.f));
    infoRestart.setSize(sf::Vector2f(180.f, 60.f));
    textRestart.setFont(font);
    textRestart.setString("Start Again");
    textRestart.setCharacterSize(28);
    textRestart.setFillColor(sf::Color::Blue);
    textRestart.setPosition(infoRestart.getPosition().x + 35.f, infoRestart.getPosition().y + 13.f);
    turn.setFont(font);
    turn.setCharacterSize(30);
    turn.setStyle(sf::Text::Regular);
    turn.setFillColor(sf::Color::White);
    turn.setPosition(880.f, 70.f);
    chance.setFont(font);
    chance.setCharacterSize(30);
    chance.setStyle(sf::Text::Regular);
    chance.setFillColor(sf::Color::White);
    chance.setPosition(turn.getPosition().x, turn.getPosition().y + 50.f);
    situation.setFont(font);
    situation.setCharacterSize(30);
    situation.setStyle(sf::Text::Regular);
    situation.setFillColor(sf::Color::White);
    situation.setPosition(chance.getPosition().x, chance.getPosition().y + 50.f);
    
    // Score display setup
    whiteScore.setFont(font);
    whiteScore.setCharacterSize(28);
    whiteScore.setFillColor(sf::Color::White);
    whiteScore.setPosition(880.f, 220.f);
    
    blackScore.setFont(font);
    blackScore.setCharacterSize(28);
    blackScore.setFillColor(sf::Color::White);
    blackScore.setPosition(880.f, 260.f);
    
    whitePoints = 0;
    blackPoints = 0;
    
    // Initialize all pieces
    w_king = new King(1);
    whitePieces.push_back(w_king);
    w_queen = new Queen(1);
    whitePieces.push_back(w_queen);
    b_king = new King(0);
    blackPieces.push_back(b_king);
    b_queen = new Queen(0);
    blackPieces.push_back(b_queen);
    for (int i = 0; i < 8; i++)
    {
        b_pawn[i] = new Pawn(0);
        blackPieces.push_back(b_pawn[i]);
        w_pawn[i] = new Pawn(1);
        whitePieces.push_back(w_pawn[i]);
    }
    for (int i = 0; i < 2; i++)
    {
        w_bishop[i] = new Bishop(1);
        whitePieces.push_back(w_bishop[i]);
        w_rook[i] = new Rook(1);
        whitePieces.push_back(w_rook[i]);
        w_knight[i] = new Knight(1);
        whitePieces.push_back(w_knight[i]);
        b_bishop[i] = new Bishop(0);
        blackPieces.push_back(b_bishop[i]);
        b_rook[i] = new Rook(0);
        blackPieces.push_back(b_rook[i]);
        b_knight[i] = new Knight(0);
        blackPieces.push_back(b_knight[i]);
    }
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            cells[i][j].x = i;
            cells[i][j].y = j;
        }
    }
    Start(c1, c2);
}

void Game::Start(sf::Color c1, sf::Color c2)
{
    number_of_moves = 0;
    whitePoints = 0;
    blackPoints = 0;
    isOver = false;
    gameStatus = true, whiteTurn = 1, selected = false;
    selected_piece = NULL;
    
    // Reset all pieces to alive
    for(int i = 0; i < whitePieces.size(); i++)
        whitePieces[i]->isAlive = true;
    for(int i = 0; i < blackPieces.size(); i++)
        blackPieces[i]->isAlive = true;
    
    for (int i = 0; i < 8; i++)
    {
        b_pawn[i]->x = 1;
        b_pawn[i]->y = i;
        b_pawn[i]->piece.setPosition(b_pawn[i]->y * 100.f + 50.f, b_pawn[i]->x * 100.f + 50.f);
        b_pawn[i]->piece.setOrigin(sf::Vector2f(b_pawn[i]->piece.getTexture()->getSize().x / 2, b_pawn[i]->piece.getTexture()->getSize().y / 2));
        b_pawn[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        w_pawn[i]->x = 6;
        w_pawn[i]->y = i;
        w_pawn[i]->piece.setPosition(w_pawn[i]->y * 100.f + 50.f, w_pawn[i]->x * 100.f + 50.f);
        w_pawn[i]->piece.setOrigin(sf::Vector2f(w_pawn[i]->piece.getTexture()->getSize().x / 2, w_pawn[i]->piece.getTexture()->getSize().y / 2));
        w_pawn[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
    }
    b_bishop[0]->x = 0; b_bishop[0]->y = 2;
    b_bishop[1]->x = 0; b_bishop[1]->y = 5;
    b_rook[0]->x = 0; b_rook[0]->y = 0;
    b_rook[1]->x = 0; b_rook[1]->y = 7;
    b_knight[0]->x = 0; b_knight[0]->y = 1;
    b_knight[1]->x = 0; b_knight[1]->y = 6;
    w_bishop[0]->x = 7; w_bishop[0]->y = 2;
    w_bishop[1]->x = 7; w_bishop[1]->y = 5;
    w_rook[0]->x = 7; w_rook[0]->y = 0;
    w_rook[1]->x = 7; w_rook[1]->y = 7;
    w_knight[0]->x = 7; w_knight[0]->y = 1;
    w_knight[1]->x = 7; w_knight[1]->y = 6;
    
    for (int i = 0; i < 2; i++)
    {
        b_bishop[i]->piece.setPosition(100.0f * b_bishop[i]->y + 50.f, 100.0f * b_bishop[i]->x + 50.f);
        b_knight[i]->piece.setPosition(100.0f * b_knight[i]->y + 50.f, 100.0f * b_knight[i]->x + 50.f);
        b_rook[i]->piece.setPosition(100.0f * b_rook[i]->y + 50.f, 100.0f * b_rook[i]->x + 50.f);
        b_bishop[i]->piece.setOrigin(sf::Vector2f(b_bishop[i]->piece.getTexture()->getSize().x / 2, b_bishop[i]->piece.getTexture()->getSize().y / 2));
        b_bishop[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        b_rook[i]->piece.setOrigin(sf::Vector2f(b_rook[i]->piece.getTexture()->getSize().x / 2, b_rook[i]->piece.getTexture()->getSize().y / 2));
        b_rook[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        b_knight[i]->piece.setOrigin(sf::Vector2f(b_knight[i]->piece.getTexture()->getSize().x / 2, b_knight[i]->piece.getTexture()->getSize().y / 2));
        b_knight[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        w_bishop[i]->piece.setPosition(100.0f * w_bishop[i]->y + 50.f, 100.0f * w_bishop[i]->x + 50.f);
        w_knight[i]->piece.setPosition(100.0f * w_knight[i]->y + 50.f, 100.0f * w_knight[i]->x + 50.f);
        w_rook[i]->piece.setPosition(100.0f * w_rook[i]->y + 50.f, 100.0f * w_rook[i]->x + 50.f);
        w_bishop[i]->piece.setOrigin(sf::Vector2f(w_bishop[i]->piece.getTexture()->getSize().x / 2, w_bishop[i]->piece.getTexture()->getSize().y / 2));
        w_bishop[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        w_rook[i]->piece.setOrigin(sf::Vector2f(w_rook[i]->piece.getTexture()->getSize().x / 2, w_rook[i]->piece.getTexture()->getSize().y / 2));
        w_rook[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        w_knight[i]->piece.setOrigin(sf::Vector2f(w_knight[i]->piece.getTexture()->getSize().x / 2, w_knight[i]->piece.getTexture()->getSize().y / 2));
        w_knight[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
    }
    
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            cells[i][j].square.setPosition(sf::Vector2f(j * 100.0f, i * 100.0f));
            cells[i][j].square.setSize(sf::Vector2f(100.f, 100.f));
            cells[i][j].square.setFillColor((i + j) % 2 ? c2 : c1);
            cells[i][j].occupied_value = 0;
            cells[i][j].occupied_color = 0;
        }
    }
    
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            cells[7 - i][j].occupied_color = 1;
            cells[i][j].occupied_color = -1;
        }
    }
    // loop to set up pawns on board
    for (int j = 0; j < 8; j++)
    {
        cells[1][j].occupied_value = -3;
        cells[6][j].occupied_value = -3;
    }
    cells[0][0].occupied_value = 1;
    cells[7][7].occupied_value = 1;
    cells[7][0].occupied_value = 1;
    cells[0][7].occupied_value = 1; // setting up rook
    cells[0][1].occupied_value = -1;
    cells[7][6].occupied_value = -1;
    cells[0][6].occupied_value = -1;
    cells[7][1].occupied_value = -1; // setting up knight
    cells[0][2].occupied_value = -2;
    cells[7][5].occupied_value = -2;
    cells[0][5].occupied_value = -2;
    cells[7][2].occupied_value = -2; // setting up bishop
    cells[7][3].occupied_value = 2;
    cells[0][3].occupied_value = 2; // setting up queen
    cells[7][4].occupied_value = 3;
    cells[0][4].occupied_value = 3; // setting up king
    SetRightSideofWindow();
}

// This function updates the right side UI panel:
// - move counter
// - whose turn it is
// - both players' scores
void Game::SetRightSideofWindow()
{
    // Set the "Moves: X" text.
    // it is a way to count full turns (both players)
    turn.setString("Moves: " + std::to_string(number_of_moves / 2 + number_of_moves % 2));

    // Increase the internal move counter every time this function is called
    number_of_moves++;

    // If it's black's turn and the game is not over, show "Black's Turn"
    if (whiteTurn == 0 && !isOver)
        chance.setString("Black's Turn");
    // If it's white's turn and the game is not over, show "White's Turn"
    else if (whiteTurn == 1 && !isOver)
        chance.setString("White's Turn");
    
    // Update White's score text: "White: X pts"
    whiteScore.setString("White: " + std::to_string(whitePoints) + " pts");
    // Update Black's score text: "Black: Y pts"
    blackScore.setString("Black: " + std::to_string(blackPoints) + " pts");
}



// This function draws the entire game window each frame:
// - board squares
// - UI elements
// - move highlights
// - all pieces
void Game::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    // Clear the screen before drawing anything
    target.clear();

    // Draw all 64 board squares
    for (int i = 0; i < 8; i++)          // rows
    {
        for (int j = 0; j < 8; j++)      // columns
        {
            // Draw the square at (i, j)
            target.draw(cells[i][j].square);
        }
    }

    // Draw the restart button background rectangle
    target.draw(infoRestart);

    // Draw the "Start Again" button text
    target.draw(textRestart);

    // Draw the move counter text ("Moves: X")
    target.draw(turn);

    // Draw the situation text (e.g., "CHECKMATE!" or status message)
    target.draw(situation);

    // Draw current scores for both players
    target.draw(whiteScore);
    target.draw(blackScore);

    // Only draw "White's Turn" / "Black's Turn" if the game is not over
    if (isOver == false)
        target.draw(chance);

    // Draw old move indicators (if you store them in 'moves')
    for (int i = 0; i < moves.size(); i++)
    {
        target.draw(moves[i].square);
    }

    // If a piece is currently selected, draw the possible move highlights
    if (selected_piece != NULL)
    {
        for (int i = 0; i < newmoves.size(); i++)
        {
            target.draw(newmoves[i]);    // these are semi-transparent squares
        }
    }

    // Draw all alive white pieces
    for (int i = 0; i < whitePieces.size(); i++)
    {
        if (whitePieces[i]->isAlive)     // only draw if the piece has not been captured
        {
            target.draw(whitePieces[i]->piece); // draw SFML sprite for this piece
        }
    }

    // Draw all alive black pieces
    for (int i = 0; i < blackPieces.size(); i++)
    {
        if (blackPieces[i]->isAlive)
        {
            target.draw(blackPieces[i]->piece);
        }
    }
}



// This function is called when the game ends (king captured):
// It sets the game over flag and updates the message.
void Game::gameOver()
{
    // Mark that the game is finished
    isOver = true;


    if (whiteTurn == 0)
        situation.setString("CHECKMATE! \n White Won!!");

    else
        situation.setString("CHECKMATE! \n Black Won!!");
}




// It also highlights the selected piece itself with a red outline.
void Game::DrawPossibleMoves()
{
    // If no piece is selected, there is nothing to draw
    if (selected_piece == NULL)
        return;

    // Clear previous move highlights
    newmoves.clear();
    // Clear old stored moves
    moves.clear();

    // Ask the currently selected piece to generate its legal moves
    // using the current board 'cells' and its (x,y) position.
    moves = selected_piece->getMoves(cells, selected_piece->x, selected_piece->y);

    // For each possible move square, create a semi-transparent highlight box
    for (int i = 0; i < moves.size(); i++)
    {
        sf::RectangleShape tmp;

        // Position is based on board coordinates:
        // x = row (vertical), y = column (horizontal)
        tmp.setPosition(sf::Vector2f(moves[i].y * 100.f, moves[i].x * 100.f));

        // Each square on the board is 100x100 pixels
        tmp.setSize(sf::Vector2f(100.f, 100.f));

        // Semi-transparent blue color (0x66b4cc50 in ARGB)
        tmp.setFillColor(sf::Color(0x66b4cc50));

        // Store this highlight rectangle
        newmoves.push_back(tmp);
    }

    // Also highlight the selected piece's current square with a red outline
    sf::RectangleShape tmp;
    tmp.setPosition(sf::Vector2f(selected_piece->y * 100.f, selected_piece->x * 100.f));
    tmp.setSize(sf::Vector2f(100.f, 100.f));

    // Fully transparent fill (so only the red outline is visible)
    tmp.setFillColor(sf::Color(0x00000000));

    // Red outline to show which piece is selected
    tmp.setOutlineColor(sf::Color::Red);
    tmp.setOutlineThickness(-3.f);  // negative = inward border

    // Add this rectangle to the highlights vector
    newmoves.push_back(tmp);
}



// ATOMIC CHESS FEATURE: This function creates an explosion around (x,y)
// after a capture, destroying pieces in a 3x3 area except pawns and kings.
void Game::atomicExplosion(int x, int y)
{
    // Loop over a 3x3 grid centered at (x, y):
    // i from x-1 to x+1 and j from y-1 to y+1
    for (int i = x - 1; i <= x + 1; i++)
    {
        for (int j = y - 1; j <= y + 1; j++)
        {
            // First, make sure (i,j) is still inside the 8x8 board
            if (i >= 0 && i < 8 && j >= 0 && j < 8)
            {
                // Only explode if there is a piece here and it's NOT:
                // - a pawn (occupied_value == -3)
                // - a king (occupied_value == 3)
                // - an empty square (occupied_value == 0)
                if (cells[i][j].occupied_value != -3 &&   // not a pawn
                    cells[i][j].occupied_value != 3  &&   // not a king
                    cells[i][j].occupied_value != 0)      // not empty
                {
                    // If the piece here is white (occupied_color == 1)
                    if (cells[i][j].occupied_color == 1)
                    {
                        // Find the corresponding white piece object and kill it
                        for (int k = 0; k < whitePieces.size(); k++)
                        {
                            if (whitePieces[k]->x == i && whitePieces[k]->y == j &&
                                whitePieces[k]->isAlive)
                            {
                                // Mark the white piece as dead (removed from game)
                                whitePieces[k]->isAlive = false;

                                // Clear the board cell (no piece now)
                                cells[i][j].occupied_value = 0;
                                cells[i][j].occupied_color = 0;
                                break; // stop searching after found
                            }
                        }
                    }
                    // If the piece here is black (occupied_color == -1)
                    else if (cells[i][j].occupied_color == -1)
                    {
                        // Find the corresponding black piece and kill it
                        for (int k = 0; k < blackPieces.size(); k++)
                        {
                            if (blackPieces[k]->x == i && blackPieces[k]->y == j &&
                                blackPieces[k]->isAlive)
                            {
                                // Mark the black piece as dead
                                blackPieces[k]->isAlive = false;

                                // Clear the board cell
                                cells[i][j].occupied_value = 0;
                                cells[i][j].occupied_color = 0;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

// PAWN PROMOTION FEATURE
void Game::promotePawn(int x, int y)
{
    // Check if pawn reached the end
    if (cells[x][y].occupied_value == -3)
    {
        if ((cells[x][y].occupied_color == 1 && x == 0) || (cells[x][y].occupied_color == -1 && x == 7))
        {
            // Promote to Queen
            cells[x][y].occupied_value = 2; // Queen value
            
            // Create new Queen and replace pawn
            if (cells[x][y].occupied_color == 1)
            {
                // Find which white pawn to replace
                for (int i = 0; i < 8; i++)
                {
                    if (w_pawn[i]->x == x && w_pawn[i]->y == y)
                    {
                        // Create new Queen at pawn's position
                        Queen *newQueen = new Queen(1);
                        newQueen->x = x;
                        newQueen->y = y;
                        newQueen->piece.setPosition(y * 100.0f + 50.f, x * 100.f + 50.f);
                        whitePieces.push_back(newQueen);
                        
                        // Remove pawn
                        w_pawn[i]->isAlive = false;
                        break;
                    }
                }
            }
            else
            {
                // Find which black pawn to replace
                for (int i = 0; i < 8; i++)
                {
                    if (b_pawn[i]->x == x && b_pawn[i]->y == y)
                    {
                        // Create new Queen at pawn's position
                        Queen *newQueen = new Queen(0);
                        newQueen->x = x;
                        newQueen->y = y;
                        newQueen->piece.setPosition(y * 100.0f + 50.f, x * 100.f + 50.f);
                        blackPieces.push_back(newQueen);
                        
                        // Remove pawn
                        b_pawn[i]->isAlive = false;
                        break;
                    }
                }
            }
        }
    }
}

bool Game::SelectPiece(Square Cells[][8], int x, int y)
{
    // If no piece is on this square → cannot select
    if (Cells[x][y].occupied_color == 0)
    {
        selected_piece = NULL;
        return false;
    }

    // Prevent selecting opponent's piece
    // whiteTurn == 1 → white's turn
    // whiteTurn == 0 → black's turn
    if ( (Cells[x][y].occupied_color == 1 && whiteTurn == 0) ||  
         (Cells[x][y].occupied_color == -1 && whiteTurn == 1) )
    {
        selected_piece = NULL;
        return false;
    }

    // A selection is being made
    selected = true;

    // SELECTING A WHITE PIECE
    if (Cells[x][y].occupied_color == 1)
    {
        // White king
        if (Cells[x][y].occupied_value == 3)
            selected_piece = w_king;

        // White queen (could be many due to promotion)
        else if (Cells[x][y].occupied_value == 2)
        {
            for (int i = 0; i < whitePieces.size(); i++)
            {
                if (whitePieces[i]->x == x && whitePieces[i]->y == y &&
                    whitePieces[i]->occupied_value == 2 && whitePieces[i]->isAlive)
                {
                    selected_piece = whitePieces[i];
                    break;
                }
            }
        }

        // White rook (2 rooks)
        else if (Cells[x][y].occupied_value == 1)
        {
            if (w_rook[0]->x == x && w_rook[0]->y == y && w_rook[0]->isAlive)
                selected_piece = w_rook[0];
            else if (w_rook[1]->x == x && w_rook[1]->y == y && w_rook[1]->isAlive)
                selected_piece = w_rook[1];
        }

        // White bishop (2 bishops)
        else if (Cells[x][y].occupied_value == -2)
        {
            if (w_bishop[0]->x == x && w_bishop[0]->y == y && w_bishop[0]->isAlive)
                selected_piece = w_bishop[0];
            else if (w_bishop[1]->x == x && w_bishop[1]->y == y && w_bishop[1]->isAlive)
                selected_piece = w_bishop[1];
        }

        // White knight (2 knights)
        else if (Cells[x][y].occupied_value == -1)
        {
            if (w_knight[0]->x == x && w_knight[0]->y == y && w_knight[0]->isAlive)
                selected_piece = w_knight[0];
            else if (w_knight[1]->x == x && w_knight[1]->y == y && w_knight[1]->isAlive)
                selected_piece = w_knight[1];
        }

        // White pawn (8 pawns)
        else if (Cells[x][y].occupied_value == -3)
        {
            for (int i = 0; i < 8; i++)
            {
                if (w_pawn[i]->x == x && w_pawn[i]->y == y && w_pawn[i]->isAlive)
                {
                    selected_piece = w_pawn[i];
                    break;
                }
            }
        }
    }

    // -----------------------------
    // SELECTING A BLACK PIECE
    // -----------------------------
    else
    {
        // Black king
        if (Cells[x][y].occupied_value == 3)
            selected_piece = b_king;

        // Black queen (could be many from promotion)
        else if (Cells[x][y].occupied_value == 2)
        {
            for (int i = 0; i < blackPieces.size(); i++)
            {
                if (blackPieces[i]->x == x && blackPieces[i]->y == y &&
                    blackPieces[i]->occupied_value == 2 && blackPieces[i]->isAlive)
                {
                    selected_piece = blackPieces[i];
                    break;
                }
            }
        }

        // Black rooks
        else if (Cells[x][y].occupied_value == 1)
        {
            if (b_rook[0]->x == x && b_rook[0]->y == y && b_rook[0]->isAlive)
                selected_piece = b_rook[0];
            else if (b_rook[1]->x == x && b_rook[1]->y == y && b_rook[1]->isAlive)
                selected_piece = b_rook[1];
        }

        // Black bishops
        else if (Cells[x][y].occupied_value == -2)
        {
            if (b_bishop[0]->x == x && b_bishop[0]->y == y && b_bishop[0]->isAlive)
                selected_piece = b_bishop[0];
            else if (b_bishop[1]->x == x && b_bishop[1]->y == y && b_bishop[1]->isAlive)
                selected_piece = b_bishop[1];
        }

        // Black knights
        else if (Cells[x][y].occupied_value == -1)
        {
            if (b_knight[0]->x == x && b_knight[0]->y == y && b_knight[0]->isAlive)
                selected_piece = b_knight[0];
            else if (b_knight[1]->x == x && b_knight[1]->y == y && b_knight[1]->isAlive)
                selected_piece = b_knight[1];
        }

        // Black pawns
        else
        {
            for (int i = 0; i < 8; i++)
            {
                if (b_pawn[i]->x == x && b_pawn[i]->y == y && b_pawn[i]->isAlive)
                {
                    selected_piece = b_pawn[i];
                    break;
                }
            }
        }
    }

    // After selecting piece → show possible moves
    DrawPossibleMoves();
    return true;
}



// ------------------------------
// Return whether a piece is selected
// ------------------------------
bool Game::getSelected()
{
    return selected;
}



// ------------------------------
// MOVE SELECTED PIECE
// ------------------------------
void Game::moveSelected(Square Cells[][8], int x, int y)
{
    // No piece selected → nothing to do
    if (selected_piece == NULL)
        return;

    bool valid = false;

    // Get all possible moves for this piece
    vector<Square> a = selected_piece->getMoves(cells, selected_piece->x, selected_piece->y);

    // Check if (x,y) is one of the legal moves
    for (int i = 0; i < a.size(); i++)
    {
        if (x == a[i].x && y == a[i].y)
        {
            valid = true;
            break;
        }
    }

    // Only continue if the move is legal
    if (valid)
    {
        // Move sprite visually
        selected_piece->piece.setPosition(sf::Vector2f(100.f * y + 50.f, 100.f * x + 50.f));

        // Store old position to clear board later
        int oldX = selected_piece->x, oldY = selected_piece->y;

        bool isCapture = false;
        Pieces* capturedPiece = NULL;

        // If destination square has enemy piece → capture
        if (Cells[x][y].occupied_color != 0 &&
            Cells[x][y].occupied_color != Cells[oldX][oldY].occupied_color)
        {
            isCapture = true;

            // ----- Capturing white piece -----
            if (Cells[x][y].occupied_color == 1)
            {
                for (int i = 0; i < whitePieces.size(); i++)
                {
                    if (whitePieces[i]->x == x && whitePieces[i]->y == y && whitePieces[i]->isAlive)
                    {
                        capturedPiece = whitePieces[i];
                        blackPoints += whitePieces[i]->pointValue;  // scoring
                        whitePieces[i]->isAlive = false;
                        break;
                    }
                }
            }
            // ----- Capturing black piece -----
            else
            {
                for (int i = 0; i < blackPieces.size(); i++)
                {
                    if (blackPieces[i]->x == x && blackPieces[i]->y == y && blackPieces[i]->isAlive)
                    {
                        capturedPiece = blackPieces[i];
                        whitePoints += blackPieces[i]->pointValue; // scoring
                        blackPieces[i]->isAlive = false;
                        break;
                    }
                }
            }

            // Trigger ATOMIC EXPLOSION
            atomicExplosion(x, y);
        }

        // Update board array
        Cells[x][y].occupied_color = (whiteTurn == 1) ? 1 : -1;
        Cells[x][y].occupied_value = selected_piece->occupied_value;
        Cells[oldX][oldY].occupied_value = 0;
        Cells[oldX][oldY].occupied_color = 0;

        // Update piece object's coordinates
        selected_piece->x = x;
        selected_piece->y = y;

        // Check for pawn promotion
        promotePawn(x, y);

        // Switch turns
        whiteTurn = !whiteTurn;

        // Update moves counter + UI
        SetRightSideofWindow();
    }

    // Checkmate: if king died (possible because of explosion)
    if (!w_king->isAlive || !b_king->isAlive)
    {
        gameOver();
    }

    // Clear selection after move
    selected_piece = NULL;
    selected = false;
}

