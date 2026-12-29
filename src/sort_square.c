/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** sort squares list
*/

#include <stdlib.h>

#include "my_struct.h"

static square_points_t **fusion(square_points_t **left, square_points_t **right, int len)
{
    square_points_t **square_points = malloc(sizeof(square_points_t*) * (len + 1));
    int i_left = 0;
    int i_right = 0;

    square_points[len] = NULL;
    for (int i = 0; i < len; i++) {
        if (!left[i_left]) {
            square_points[i] = right[i_right];
            i_right++;
        } else if (!right[i_right]) {
            square_points[i] = left[i_left];
            i_left++;
        } else if (left[i_left]->depth < right[i_right]->depth) {
            square_points[i] = left[i_left];
            i_left++;
        } else {
            square_points[i] = right[i_right];
            i_right++;
        }
    }
    free(left);
    free(right);
    return square_points;
}

static square_points_t **create_copy(square_points_t **og, int len, int index)
{
    square_points_t **copy_square = malloc(sizeof(square_points_t*) * (len + 1));

    copy_square[len] = NULL;
    for (int i = 0; i < len; i++) {
        copy_square[i] = og[index];
        index++;
    }
    return copy_square;
}

square_points_t **sort_squares(square_points_t **square_points, int len)
{
    if (len == 1)
        return square_points;
    square_points_t **left = create_copy(square_points, len / 2, 0);
    square_points_t **right = create_copy(square_points, len - len / 2, len / 2);

    left = sort_squares(left, len / 2);
    right = sort_squares(right, len - len / 2);
    free(square_points);
    return fusion(left, right, len);
}
