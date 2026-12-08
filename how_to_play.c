#include "game.h"

void draw_how_to_play(void)
{
    draw_background();

    // Title
    draw_centered_text("HOW TO PLAY", 30, 45);

    draw_divider(90);

    // Objective
    draw_centered_text("OBJECTIVE", 110, 25);

    draw_centered_text(
        "Be the first player to score 3 points to win!",
        145, 20);

    // Controls
    draw_centered_text("CONTROLS", 180, 25);

    draw_centered_text(
        "PLAYER 1: W, A, S, D     |     PLAYER 2: ARROW KEYS",
        215, 19);

    draw_divider(255);

    // BUFFS
    draw_centered_text("BUFFS", 270, 27);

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
    draw_centered_text("DEBUFFS", 425, 27);

    DrawText("SLOW DOWN", 70, 465, 20, BLACK);
    DrawText(
        "Temporarily reduces your opponent's racket movement speed.",
        300, 465, 19, BLACK);

    DrawText("INVERT CONTROLS", 70, 500, 20, BLACK);
    DrawText(
        "Temporarily reverses your opponent's directional inputs.",
        300, 500, 19, BLACK);

    DrawText("freeze", 70, 535, 20, BLACK);
    DrawText(
        "Temporarily prevents your opponent's racket from moving.",
        300, 535, 19, BLACK);

    // Back button
    if (draw_button("BACK",
        (Rectangle){475, 580, 180, 45}))
    {
        current_screen = main_menu;
    }
}