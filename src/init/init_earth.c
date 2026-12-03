/*
** DUBOIS PRJECT, 2026
** myearth3d
** File decription:
** init all datas
*/

#include <CSFML/Graphics.h>
#include <stdlib.h>

#include "my_functions.h"
#include "my_struct.h"
#include "enums.h"

earth_t *init_earth(void)
{
    earth_t *earth = malloc(sizeof(earth_t));

    earth->w = init_window();
    earth->sphere = init_sphere(&earth->w->size);
    earth->screen = MENU;
    earth->btn_textures = load_btn_texture();
    earth->btn_maps_text = load_btn_maps_text();
    earth->btn_click = -1;
    earth->font = sfFont_createFromFile("assets/Minecraft.ttf");
    init_button(earth->buttons, earth);
    earth->menu = init_menu(earth->font, &earth->w->size, earth->buttons[CREATE_MAP]);
    return earth;
}
