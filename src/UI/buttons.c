#include "UI/buttons.h"
#include "Game.h"

Rectangle get_button_bounds(button_UI* button)
{
    Rectangle bounds = {
        button->button.scaledRect.x,
        button->button.scaledRect.y,
        button->button.scaledRect.width,
        button->button.scaledRect.height
    };
    return bounds;
}

void check_button(sprite* arrow, button_UI* button)
{
    if(CheckCollisionPointRec(GetMousePosition(),get_button_bounds(button)))
    {
        Vector2 arrowPos = {button->button.pos.x - 25, button->button.pos.y};
        arrow->pos = arrowPos;
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) button->buttonSelect(button);
    }
}

void select_character(button_UI* button)
{
    Game* game = (Game*)button->gameData;

    game->Player.playerStats.spriteInfo.sprite = button->button.sprite;
    UI_shown = BANNER;
}

void resume_game(button_UI* button)
{
    UI_shown = BANNER;
}

void go_to_char_selection(button_UI* button)
{
    UI_shown = CHARACTERSELECTION;
}