/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Display Menu
*/

#include <CSFML/Graphics.h>
#include <stdio.h>

#include "enums.h"
#include "my_struct.h"

void display_menu(sfRenderWindow *w, menu_t *menu, screen_t screen)
{
    sfRenderWindow_drawText(w, menu->title, NULL);
    sfRenderWindow_drawSprite(w, menu->btn_create->display, NULL);
    sfRenderWindow_drawText(w, menu->btn_create->text, NULL);
    if (screen == MENU) {
        for (int i = 0; menu->btn_maps[i] != NULL; i++) {
            sfRenderWindow_drawSprite(w, menu->btn_maps[i]->display, NULL);
            sfRenderWindow_drawText(w, menu->btn_maps[i]->text, NULL);
        }
    } else {
        sfRenderWindow_drawRectangleShape(w, menu->input, NULL);
    }
}
