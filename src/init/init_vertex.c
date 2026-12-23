/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Init vertex to create sphere
*/

#include <CSFML/Graphics.h>
#include <CSFML/Graphics/PrimitiveType.h>
#include <CSFML/Graphics/Types.h>
#include <CSFML/Graphics/VertexArray.h>

#include "enums.h"
#include "my_functions.h"
#include "my_struct.h"

static int find_fold(float r1, float r2, float r3, float r4)
{
    if (r1 >= r2 && r1 >= r3 && r1 >= r4)
        return 1;
    if (r2 >= r3 && r2 >= r4)
        return 0;
    if (r3 >= r4)
        return 1;
    return 0;
}

static sfColor get_land_color(sphere_t *sphere,  float r)
{
    if (r < 1.1)
        return sphere->colors[0].color;
    if (r < 1.2)
        return sphere->colors[1].color;
    if (r < 1.5)
        return sphere->colors[2].color;
    if (r < 1.8)
        return sphere->colors[3].color;
    return sphere->colors[4].color;
}

static sfVertex create_vertex_from_point(point_t *p, sphere_t *sphere, int color)
{
    if (color == 0)
        return (sfVertex){
            (sfVector2f){p->screen.x, p->screen.y},
            get_land_color(sphere, p->spherical.x)
        };
    else
        return (sfVertex){
            (sfVector2f){p->screen.x, p->screen.y},
            sfBlack
        };
}

static void add_square(square_points_t *square_point, sfVertexArray *vertex, point_t **points, sphere_t *sphere)
{
    point_t *p0 = points[square_point->ids[0]];
    point_t *p1 = points[square_point->ids[1]];
    point_t *p2 = points[square_point->ids[2]];
    point_t *p3 = square_point->type == TRIANGLE ? NULL : points[square_point->ids[3]];
    int fold = square_point->type == SQUARE
               ? find_fold(p0->spherical.x, p1->spherical.x, p2->spherical.x, p3->spherical.x)
               : -1;
    
    if (square_point->type == TRIANGLE) {
        sfVertexArray_append(vertex, create_vertex_from_point(p0, sphere, 0));
        sfVertexArray_append(vertex, create_vertex_from_point(p1, sphere, 0));
        sfVertexArray_append(vertex, create_vertex_from_point(p2, sphere, 0));
    } else {
        if (fold == 0) {
            sfVertexArray_append(vertex, create_vertex_from_point(p1, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p2, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p0, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p3, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p0, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p2, sphere, 0));
        } else {
            sfVertexArray_append(vertex, create_vertex_from_point(p0, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p1, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p3, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p2, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p3, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(p1, sphere, 0));
        }
    }
}

sfVertexArray *init_vertex(point_t **points, square_points_t **square_points, sphere_t *sphere)
{
    sfVertexArray *vertex_face = sfVertexArray_create();
    
    sfVertexArray_setPrimitiveType(vertex_face, sfTriangles);
    for (int i = 0; i < 648; i++) {
        add_square(square_points[i], vertex_face, points, sphere);
    }
    return vertex_face;
}
