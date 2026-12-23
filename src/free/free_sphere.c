/*
** DUBOIS PROJECT, 2026
** myearth3d
** File decsription:
** free square
*/

#include <CSFML/Graphics.h>
#include <stdlib.h>

#include "my_functions.h"
#include "my_struct.h"

void free_sphere(sphere_t *sphere)
{
    for (int i = 0; i < 614; i++)
        free(sphere->points[i]);
    free(sphere->points);
    for (int i = 0; i < 648; i++)
        free(sphere->square_points[i]);
    free(sphere->square_points);
    for (int i = 0; i < 5; i++)
        sfTexture_destroy(sphere->colors[i].texture);
    if (sphere->vertex_face != NULL) {
        sfVertexArray_destroy(sphere->vertex_face);
        sphere->vertex_face = NULL;
    }
    free(sphere);
}
