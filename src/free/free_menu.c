/*
** DUBOIS PRJECT, 2026
** myearth3d
** File decription:
** free menu screen
 */

#include <CSFML/Graphics.h>
#include <stdlib.h>

#include "my_struct.h"
#include "my_functions.h"

void free_menu(menu_t *menu)
{
    sfText_destroy(menu->title);
    for (int i = 0; menu->btn_maps[i] != NULL; i++)
        free_button(menu->btn_maps[i]);
    free(menu->btn_maps);
    sfRectangleShape_destroy(menu->input);
    sfText_destroy(menu->name);
    free(menu);
}
