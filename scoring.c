#include "game.h"

// Initial scores
int player1_score = 0;
int player2_score = 0;
int winner = 0;

// Reset the game
void reset_game(void)
{
    player1_score = 0;
    player2_score = 0;
    winner = 0;

    current_screen = playing;
}

// Award a point
void award_point(int player)
{
    // Prevent scoring when the game is over
    if (current_screen != playing)
    {
        return;
    }

    // Increase the player's score
    if (player == 1)
    {
        player1_score++;
    }
    else if (player == 2)
    {
        player2_score++;
    }

    // Check if Player 1 wins
    if (player1_score >= win_score)
    {
        winner = 1;
        current_screen = game_over;
    }

    // Check if Player 2 wins
    else if (player2_score >= win_score)
    {
        winner = 2;
        current_screen = game_over;
    }
}

// Display the current score
void draw_score(void)
{
    draw_centered_text(
        TextFormat("%d - %d", player1_score, player2_score),
        180, 60);
}