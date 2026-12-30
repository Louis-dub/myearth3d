/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Resize window and set new view
*/

#include <CSFML/Graphics.h>
#include <CSFML/System.h>

#include "my_functions.h"
#include "my_struct.h"

static void replace_btn(button_t *btn, sfVector2u *size, float y)
{
    btn->position.x = (size->x / 2.0) - (btn->rect.size.x / 2.0);
    btn->position.y = y - (btn->rect.size.y / 2.0);
    sfSprite_setPosition(btn->base, btn->position);
    sfSprite_setPosition(btn->hover, btn->position);
    sfSprite_setPosition(btn->click, btn->position);
    sfText_setPosition(btn->text, (sfVector2f){
        btn->position.x + btn->rect.size.x / 2.0,
        btn->position.y + btn->rect.size.y / 2.0 - 5
    });
}

void replace_menu_element(menu_t *menu, sfVector2u *size)
{
    sfText_setPosition(menu->title, (sfVector2f){
        size->x / 2.0,
        size->y * 0.1
    });
    replace_btn(menu->btn_create, size, size->y * 0.25);
    replace_btn(menu->btn_small, size, size->y * 0.7);
    replace_btn(menu->btn_big, size, size->y * 0.9);
    sfRectangleShape_setPosition(menu->input, (sfVector2f){
        size->x / 2.0,
        size->y * 0.3
    });
    sfRectangleShape_setPosition(menu->cursor->cursor, (sfVector2f){
        size->x / 2.0,
        size->y * 0.3
    });
    set_text_pos(menu->name, size);
    for (int i = 0; menu->btn_maps[i] != NULL; i++)
        replace_btn(menu->btn_maps[i], size, (size->y * 0.4) + (i * 85));
}

void resize_window(window_t *w, sphere_t *sphere)
{
    w->size = sfRenderWindow_getSize(w->window);
    sfView_setCenter(w->view, (sfVector2f){
        (float){w->size.x / 2.0} + w->set_view.x,
        (float){w->size.y / 2.0} + w->set_view.y});
    sfView_setSize(w->view, (sfVector2f){(float){w->size.x}, (float){w->size.y}});
    sfRenderWindow_setView(w->window, w->view);
    if (sphere)
        recalculation(w, sphere);
}
