/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Calculate depth for a square
 */

#include <CSFML/System.h>
#include <stddef.h>
#include <math.h>

#include "my_struct.h"
#include "my_functions.h"
#include "enums.h"

static float depth_calculation(point_t **ps, int nb)
{
    float d = (ps[0]->rotate_cartesian.x * (sqrt(3) / 2) +
               ps[0]->rotate_cartesian.y * (sqrt(3) / 2) +
               ps[0]->rotate_cartesian.z * (sqrt(3) / 2));
    float temp_d = 0.0;

    for (int i = 1; i < nb; i++) {
        temp_d = (ps[i]->rotate_cartesian.x * (sqrt(3) / 2) +
                  ps[i]->rotate_cartesian.y * (sqrt(3) / 2) +
                  ps[i]->rotate_cartesian.z * (sqrt(3) / 2));
        if (temp_d < d)
            d = temp_d;
    }
    return d;
}

static void depth_square(square_points_t *square_point, point_t **points)
{
    point_t *ps[4] = {
        points[square_point->ids[0]],
        points[square_point->ids[1]],
        points[square_point->ids[2]],
        points[square_point->ids[3]]
    };

    square_point->depth = depth_calculation(ps, 4);
}

static void depth_triangle(square_points_t *square_point, point_t **points)
{
    point_t *ps[3] = {
        points[square_point->ids[0]],
        points[square_point->ids[1]],
        points[square_point->ids[2]]
    };

    square_point->depth = depth_calculation(ps, 3);
}

void depth(square_points_t **square_points, sphere_t *sphere)
{
    for (int i = 0; i < sphere->nbs[1]; i++) {
        if (square_points[i]->type == SQUARE)
            depth_square(square_points[i], sphere->points);
        else
            depth_triangle(square_points[i], sphere->points);
    }
}
