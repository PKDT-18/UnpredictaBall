#include "game.h"

void draw_game_over(void)
{
    draw_background();

    // Game Over title
    draw_centered_text("GAME OVER!", 75, 52);

    // Display the winning player
    draw_centered_text(
        TextFormat("PLAYER %d WINS!", winner),
        170, 30);

    // Divider line
    draw_divider(235);

    // Final score
    draw_centered_text("FINAL SCORE", 270, 33);

    draw_centered_text(
        TextFormat("%d-%d",
                   player1_score, player2_score),
        310, 38);

    // Play Again button
    if (draw_button("PLAY AGAIN",
        (Rectangle){465, 360, 200, 65}))
    {
        reset_game();
    }

    // Main Menu button
    if (draw_button("MAIN MENU",
        (Rectangle){465, 447, 200, 65}))
    {
        current_screen = main_menu;
    }

    // Exit button
    if (draw_button("EXIT",
        (Rectangle){465, 534, 200, 65}))
    {
        exit_game = true;
    }
}