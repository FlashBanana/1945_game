#ifndef BUTTONS_H
#define BUTTONS_H

#include "constants.h"
#include <stdlib.h>
#include "engine/spriteRenderer.h"

typedef struct button_UI button_UI;

struct button_UI 
{
 sprite button;
 int btnState;
 void* gameData;
 void (*buttonHover)(button_UI* button);
 void (*buttonSelect)(button_UI* button);
};

void checkButton(sprite* arrow, button_UI* button);

Rectangle GetButtonBounds(button_UI* button);

void goToCharSelection(button_UI* button);

void resumeGame(button_UI* button);

void quitGame(button_UI* button);

void selectCharacter(button_UI* button);


#endif