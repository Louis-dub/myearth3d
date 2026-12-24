/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Recalculate 2d projection
 */

#include <CSFML/Graphics.h>

#include "my_functions.h"
#include "my_struct.h"

void recalculation(window_t *w, sphere_t *sphere)
{
    sfVertexArray_destroy(sphere->vertex_face);
    sfVertexArray_destroy(sphere->vertex_lines);
    for (int i = 0; i < 614; i++)
        sphere->points[i]->screen = project_iso_point(&sphere->points[i]->rotate_cartesian, sphere, &w->size);
    depth(sphere->square_points, sphere);
    sphere->square_points = sort_squares(sphere->square_points, 648);
    sphere->vertex_face = init_vertex(sphere->points, sphere->square_points, sphere);
    sphere->vertex_lines = init_lines(sphere->points, sphere->square_points);
}
