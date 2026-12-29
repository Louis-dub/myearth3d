/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Init vertex to create sphere
*/

#include <CSFML/Graphics.h>
#include <CSFML/System.h>
#include <math.h>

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

static sfVertex create_vertex_from_point(sfVector2i *p, float r, sphere_t *sphere, int color)
{
    if (color == 0)
        return (sfVertex){
            (sfVector2f){p->x, p->y},
            get_land_color(sphere, r)
        };
    else
        return (sfVertex){
            (sfVector2f){p->x, p->y},
            sfBlack
        };
}

static float dist(sfVector2i *p1, sfVector2i *p2)
{
    float a = p2->x - p1->x;
    float b = p2->y - p1->y;
    
    return sqrtf(a * a + b * b);
}

static sfVector2f get_center_triange(point_t *p0, point_t *p1, point_t *p2)
{
    float a = dist(&p1->screen, &p2->screen); /* côté opposé à p0 */
    float b = dist(&p0->screen, &p2->screen); /* côté opposé à p1 */
    float c = dist(&p0->screen, &p1->screen); /* côté opposé à p2 */
    float sum = a + b + c;
    sfVector2f in = {0, 0};

    in.x = (a * p0->screen.x + b * p1->screen.x + c * p2->screen.x) / sum;
    in.y = (a * p0->screen.y + b * p1->screen.y + c * p2->screen.y) / sum;
    return in;
}

static sfVector2f get_center_square(point_t *p0, point_t *p1, point_t *p2, point_t *p3)
{
    int a = p0->screen.x + p1->screen.x + p2->screen.x + p3->screen.x;
    int b = p0->screen.y + p1->screen.y + p2->screen.y + p3->screen.y;
    
    return (sfVector2f){a / 4.0, b / 4.0};
}

static sfVector2i shrink_vertex(sfVector2i *p, sfVector2f *c)
{
    float dx = p->x - c->x;
    float dy = p->y - c->y;
    float len = sqrtf(dx * dx + dy * dy);

    if (len < 0.0001f)
        return *p;
    return (sfVector2i){
        c->x + dx * (len - (2 * sqrtf(2))) / len,
        c->y + dy * (len - (2 * sqrtf(2))) / len
    };
}

static void add_square(sfVertexArray *vertex, point_t *points_s[4], sphere_t *sphere, int fold)
{
    sfVector2f o = points_s[3]
        ? get_center_square(points_s[0], points_s[1], points_s[2], points_s[3])
        : get_center_triange(points_s[0], points_s[1], points_s[2]);
    sfVector2i shrunks[4] = {
        shrink_vertex(&points_s[0]->screen, &o),
        shrink_vertex(&points_s[1]->screen, &o),
        shrink_vertex(&points_s[2]->screen, &o),
        points_s[3] ? shrink_vertex(&points_s[3]->screen, &o) : (sfVector2i){0, 0}
    };
    
    if (!points_s[3]) {
        sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[0], points_s[0]->spherical.x, sphere, 0));
        sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[1], points_s[1]->spherical.x, sphere, 0));
        sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[2], points_s[2]->spherical.x, sphere, 0));
    } else {
        if (fold == 0) {
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[1], points_s[1]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[2], points_s[2]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[0], points_s[0]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[3], points_s[3]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[0], points_s[0]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[2], points_s[2]->spherical.x, sphere, 0));
        } else {
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[0], points_s[0]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[1], points_s[1]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[3], points_s[3]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[2], points_s[2]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[3], points_s[3]->spherical.x, sphere, 0));
            sfVertexArray_append(vertex, create_vertex_from_point(&shrunks[1], points_s[1]->spherical.x, sphere, 0));
        }
    }
}

static void add_square_black(square_points_t *square_point, sfVertexArray *vertex, point_t **points, sphere_t *sphere)
{
    point_t *p0 = points[square_point->ids[0]];
    point_t *p1 = points[square_point->ids[1]];
    point_t *p2 = points[square_point->ids[2]];
    point_t *p3 = square_point->type == TRIANGLE ? NULL : points[square_point->ids[3]];
    point_t *points_s[4] = {p0, p1, p2, p3};
    int fold = square_point->type == SQUARE
               ? find_fold(p0->spherical.x, p1->spherical.x, p2->spherical.x, p3->spherical.x)
               : -1;
    
    if (square_point->type == TRIANGLE) {
        sfVertexArray_append(vertex, create_vertex_from_point(&p0->screen, 0.0, sphere, 1));
        sfVertexArray_append(vertex, create_vertex_from_point(&p1->screen, 0.0, sphere, 1));
        sfVertexArray_append(vertex, create_vertex_from_point(&p2->screen, 0.0, sphere, 1));
    } else {
        if (fold == 0) {
            sfVertexArray_append(vertex, create_vertex_from_point(&p1->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p2->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p0->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p3->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p0->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p2->screen, 0.0, sphere, 1));
        } else {
            sfVertexArray_append(vertex, create_vertex_from_point(&p0->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p1->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p3->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p2->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p3->screen, 0.0, sphere, 1));
            sfVertexArray_append(vertex, create_vertex_from_point(&p1->screen, 0.0, sphere, 1));
        }
    }
    add_square(vertex, points_s, sphere, fold);
}

sfVertexArray *init_vertex(point_t **points, square_points_t **square_points, sphere_t *sphere)
{
    sfVertexArray *vertex_face = sfVertexArray_create();
    
    sfVertexArray_setPrimitiveType(vertex_face, sfTriangles);
    for (int i = 0; i < sphere->nbs[1]; i++) {
        add_square_black(square_points[i], vertex_face, points, sphere);
    }
    return vertex_face;
}
