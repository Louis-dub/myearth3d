/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Display Map
*/

#include <CSFML/Graphics.h>
#include <stdlib.h>

#include "my_functions.h"
#include "my_struct.h"

void display_map(sfRenderWindow *w, sphere_t *sphere)
{
    sfRenderWindow_drawVertexArray(w, sphere->vertex_face, NULL);
    sfRenderWindow_drawVertexArray(w, sphere->vertex_lines, NULL);
}
