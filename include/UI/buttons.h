#ifndef BUTTONS_H
#define BUTTONS_H

#include "globals.h"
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

void check_button(sprite* arrow, button_UI* button);

Rectangle get_button_bounds(button_UI* button);

void go_to_char_selection(button_UI* button);

void resume_game(button_UI* button);

void select_character(button_UI* button);


#endif