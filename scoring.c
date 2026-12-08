#include "game.h"

// Initial scores
int player1Score = 0;
int player2Score = 0;
int winner = 0;

// Reset the game
void ResetGame(void)
{
    player1Score = 0;
    player2Score = 0;
    winner = 0;

    currentScreen = PLAYING;
}

// Award a point
void AwardPoint(int player)
{
    // Prevent scoring when the game is over
    if (currentScreen != PLAYING)
    {
        return;
    }

    // Increase the player's score
    if (player == 1)
    {
        player1Score++;
    }
    else if (player == 2)
    {
        player2Score++;
    }

    // Check if Player 1 wins
    if (player1Score >= WIN_SCORE)
    {
        winner = 1;
        currentScreen = GAME_OVER;
    }

    // Check if Player 2 wins
    else if (player2Score >= WIN_SCORE)
    {
        winner = 2;
        currentScreen = GAME_OVER;
    }
}

// Display the current score
void DrawScore(void)
{
    DrawCenteredText(
        TextFormat("%d - %d",
                   player1Score, player2Score),
        180, 60);
}
