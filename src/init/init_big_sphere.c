/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Init sphere
*/

#include <CSFML/Graphics.h>
#include <CSFML/System.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

#include "enums.h"
#include "my_functions.h"
#include "my_struct.h"

static square_points_t *create_square_points(int i0, int i1, int i2, int i3)
{
    square_points_t *square_point = malloc(sizeof(square_points_t));
    
    square_point->type = i3 == -1 ? TRIANGLE : SQUARE;
    square_point->ids[0] = i0;
    square_point->ids[1] = i1;
    square_point->ids[2] = i2;
    square_point->ids[3] = i3;
    return square_point;
}

square_points_t **create_square_points_list_b(point_t **points, sphere_t *sphere)
{
    square_points_t **square_points = malloc(sizeof(square_points_t*) * 2592);
    int  index = 0;

    for (int i = 1; i < 73; i++) {
        square_points[index] = create_square_points(0, i, i % 72 + 1, -1);
        index++;
    }
    for (int i = 0; i < 34; i++) {
        for (int j = 0; j < 72; j++) {
            int id = 1 + i * 72 + j;
            square_points[index] = create_square_points(id,
                                                        id + 1 - (j / 71 * 72),
                                                        id + 72 + 1 - (j / 71 * 72),
                                                        id  + 72);
            index++;
        }
    }
    for (int i = 2449; i < 2521; i++) {
        square_points[index] = create_square_points(2521, i, i + 1 == 2521 ? 2449 : i + 1, -1);
        index++;
    }
    depth(square_points, sphere);
    return sort_squares(square_points, 2592);
}
