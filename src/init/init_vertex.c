/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Init vertex to create sphere
*/

#include <CSFML/Graphics.h>
#include <CSFML/Graphics/VertexArray.h>

#include "enums.h"
#include "my_functions.h"
#include "my_struct.h"

sfVertexArray *init_vertex(point_t **points)
{
    sfVertexArray *vertex = sfVertexArray_create();
    
    return vertex;
}
