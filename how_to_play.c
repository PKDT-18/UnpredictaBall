#include "game.h"

void DrawHowToPlay(void)
{
    DrawBackground();

    // Title
    DrawCenteredText("HOW TO PLAY", 30, 45);

    DrawDivider(90);

    // Objective
    DrawCenteredText("OBJECTIVE", 110, 25);

    DrawCenteredText(
        "Be the first player to score 3 points to win!",
        145, 20);

    // Controls
    DrawCenteredText("CONTROLS", 180, 25);

    DrawCenteredText(
        "PLAYER 1: W, A, S, D     |     PLAYER 2: ARROW KEYS",
        215, 19);

    DrawDivider(255);

    // BUFFS
    DrawCenteredText("BUFFS", 270, 27);

    DrawText("SPEED-UP", 70, 310, 20, BLACK);
    DrawText(
        "Temporarily increases your racket movement speed.",
        300, 310, 19, BLACK);

    DrawText("GHOST BALL", 70, 345, 20, BLACK);
    DrawText(
        "Makes the ball translucent and harder for the opponent to track.",
        300, 345, 19, BLACK);

    DrawText("EXTENDED RACKET", 70, 380, 20, BLACK);
    DrawText(
        "Temporarily increases your racket size.",
        300, 380, 19, BLACK);

    // DEBUFFS
    DrawCenteredText("DEBUFFS", 425, 27);

    DrawText("SLOW DOWN", 70, 465, 20, BLACK);
    DrawText(
        "Temporarily reduces your opponent's racket movement speed.",
        300, 465, 19, BLACK);

    DrawText("INVERT CONTROLS", 70, 500, 20, BLACK);
    DrawText(
        "Temporarily reverses your opponent's directional inputs.",
        300, 500, 19, BLACK);

    DrawText("FREEZE", 70, 535, 20, BLACK);
    DrawText(
        "Temporarily prevents your opponent's racket from moving.",
        300, 535, 19, BLACK);

    // Back button
    if (DrawButton("BACK",
        (Rectangle){475, 580, 180, 45}))
    {
        currentScreen = MAIN_MENU;
    }
}
