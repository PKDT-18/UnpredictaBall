#include "game.h"

void DrawGameOver(void)
{
    DrawBackground();

    // Game Over title
    DrawCenteredText("GAME OVER!", 75, 52);

    // Display the winning player
    DrawCenteredText(
        TextFormat("PLAYER %d WINS!", winner),
        170, 30);

    // Divider line
    DrawDivider(235);

    // Final score
    DrawCenteredText("FINAL SCORE", 270, 33);

    DrawCenteredText(
        TextFormat("%d-%d",
                   player1Score, player2Score),
        310, 38);

    // Play Again button
    if (DrawButton("PLAY AGAIN",
        (Rectangle){465, 360, 200, 65}))
    {
        ResetGame();
    }

    // Main Menu button
    if (DrawButton("MAIN MENU",
        (Rectangle){465, 447, 200, 65}))
    {
        currentScreen = MAIN_MENU;
    }

    // Exit button
    if (DrawButton("EXIT",
        (Rectangle){465, 534, 200, 65}))
    {
        exitGame = true;
    }
}
