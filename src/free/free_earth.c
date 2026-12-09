/*
** DUBOIS PRJECT, 2026
** myearth3d
** File decription:
** free struct all datas
*/

#include <CSFML/Graphics.h>
#include <stdlib.h>

#include "my_functions.h"
#include "my_struct.h"

void free_earth(earth_t *earth)
{
    free_window(earth->w);
    if (earth->sphere)
        free_sphere(earth->sphere);
    free_btn_text(earth->btn_textures);
    free_btn_text(earth->btn_maps_text);
    free_buttons(earth->buttons);
    sfFont_destroy(earth->font);
    free_menu(earth->menu);
    if (earth->filename)
        free(earth->filename);
    free(earth);
}
