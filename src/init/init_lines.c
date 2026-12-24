/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Init vertex to create lines
*/

#include <CSFML/Graphics.h>
#include <CSFML/Graphics/PrimitiveType.h>
#include <CSFML/Graphics/Types.h>

#include "enums.h"
#include "my_functions.h"
#include "my_struct.h"

static sfVertex create_vertex_from_point(point_t *p, sphere_t *sphere)
{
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
    
    sfVertexArray_append(vertex, create_vertex_from_point(p0, sphere));
    sfVertexArray_append(vertex, create_vertex_from_point(p1, sphere));
    sfVertexArray_append(vertex, create_vertex_from_point(p1, sphere));
    sfVertexArray_append(vertex, create_vertex_from_point(p2, sphere));
    sfVertexArray_append(vertex, create_vertex_from_point(p2, sphere));
    if (square_point->type == SQUARE) {
        sfVertexArray_append(vertex, create_vertex_from_point(p3, sphere));
        sfVertexArray_append(vertex, create_vertex_from_point(p3, sphere));
    }
    sfVertexArray_append(vertex, create_vertex_from_point(p0, sphere));
}

sfVertexArray *init_lines(point_t **points, square_points_t **square_points, sphere_t *sphere)
{
    sfVertexArray *vertex_face = sfVertexArray_create();
    
    sfVertexArray_setPrimitiveType(vertex_face, sfLines);
    for (int i = 324; i < 648; i++) {
        add_square(square_points[i], vertex_face, points, sphere);
    }
    return vertex_face;
}
