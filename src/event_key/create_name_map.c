/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Analyse key event for create map name
*/

#include <CSFML/Window.h>
#include <stdio.h>

#include "my_struct.h"

void create_map_name(earth_t *earth, sfEvent *event)
{
    if (((event->text.unicode >= 97 && event->text.unicode <= 122)
         || event->text.unicode == 95)
        && earth->menu->title_index < 46) {
        earth->filename[earth->menu->title_index] = event->text.unicode;
        earth->menu->title_index++;
        earth->filename[earth->menu->title_index] = '\0';
    }
    if (event->key.code == sfKeyBackspace && earth->menu->title_index > 0) {
        earth->menu->title_index--;
        earth->filename[earth->menu->title_index] = '\0';
    }
    printf("filename: %s\n", earth->filename);
}
