/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Events for menu buttons
*/

#include <CSFML/Graphics.h>
#include <CSFML/System.h>
#include <CSFML/Window.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "my_functions.h"
#include "my_struct.h"
#include "enums.h"

void btn_create_map(earth_t *earth, const char *filename)
{
    char tmp[64];

    if (strcmp(filename, "SMALL MAP") == 0) {
        earth->screen = EDIT;
        snprintf(tmp, 64, "./maps/%s.earth.txt", earth->filename);
        snprintf(earth->filename, 64, "%s", tmp);
        earth->sphere = init_sphere(&earth->w->size, NULL, 0);
        sfClock_reset(earth->menu->cursor->clock);
    } else if (strcmp(filename, "BIG MAP") == 0) {
        earth->screen = EDIT;
        snprintf(tmp, 64, "./maps/%s.earth.txt", earth->filename);
        snprintf(earth->filename, 64, "%s", tmp);
        earth->sphere = init_sphere(&earth->w->size, NULL, 1);
        sfClock_reset(earth->menu->cursor->clock);
    } else if (strcmp(filename, "CREATE MAP") == 0) {
         earth->menu->title_index = 0;
         earth->filename = malloc(sizeof(char) * 64);
         earth->filename[0] = '\0';
         sfText_setString(earth->menu->name, "");
         earth->screen = CREATE;
         make_white(earth->menu->cursor);
         sfClock_start(earth->menu->cursor->clock);
    } else {
        earth->screen = EDIT;
        earth->filename = malloc(sizeof(char) * 64);
        snprintf(earth->filename, 64, "./maps/%s", filename);
        earth->sphere = init_sphere(&earth->w->size, earth->filename, -1);
    }
}

void btn_go_menu(earth_t *earth, const char *filename)
{
    btn_reset(earth, filename);
    earth->screen = MENU;
    free_sphere(earth->sphere);
    earth->sphere = NULL;
    if (earth->filename) {
        free(earth->filename);
        earth->filename = NULL;
    }
}
