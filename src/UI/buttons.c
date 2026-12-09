#include "UI/buttons.h"
#include "Game.h"

Rectangle GetButtonBounds(button_UI* button)
{
    Rectangle bounds = {
        button->button.scaledRect.x,
        button->button.scaledRect.y,
        button->button.scaledRect.width,
        button->button.scaledRect.height
    };
    return bounds;
}

void checkButton(sprite* arrow, button_UI* button)
{
    if(CheckCollisionPointRec(GetMousePosition(),GetButtonBounds(button)))
    {
        Vector2 arrowPos = {button->button.pos.x - 25, button->button.pos.y};
        arrow->pos = arrowPos;
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) button->buttonSelect(button);
    }
}

void selectCharacter(button_UI* button)
{
    Game* game = (Game*)button->gameData;

    game->Player.sprite_size.sprite = button->button.sprite;
    UI_shown = BANNER;
}
void quitGame(button_UI* button)
{
    CloseWindow();
}
void resumeGame(button_UI* button)
{
    UI_shown = BANNER;
}

void goToCharSelection(button_UI* button)
{
    UI_shown = CHARACTERSELECTION;
}