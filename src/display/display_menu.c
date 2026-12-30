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
    if (screen == MENU) {
        sfRenderWindow_drawSprite(w, menu->btn_create->display, NULL);
        sfRenderWindow_drawText(w, menu->btn_create->text, NULL);
        for (int i = 0; menu->btn_maps[i] != NULL; i++) {
            sfRenderWindow_drawSprite(w, menu->btn_maps[i]->display, NULL);
            sfRenderWindow_drawText(w, menu->btn_maps[i]->text, NULL);
        }
    } else {
        sfRenderWindow_drawSprite(w, menu->btn_small->display, NULL);
        sfRenderWindow_drawText(w, menu->btn_small->text, NULL);
        sfRenderWindow_drawSprite(w, menu->btn_big->display, NULL);
        sfRenderWindow_drawText(w, menu->btn_big->text, NULL);
        sfRenderWindow_drawRectangleShape(w, menu->input, NULL);
        sfRenderWindow_drawText(w, menu->name, NULL);
        sfRenderWindow_drawRectangleShape(w, menu->cursor->cursor, NULL);
    }
}
