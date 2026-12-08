/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Event save button
*/

#include <dirent.h>
#include <stdio.h>
#include <unistd.h>

#include "my_struct.h"
#include "my_functions.h"

static void save_point(FILE *file, sphere_t *sphere)
{
    int index = 1;

    fprintf(file, "%.4f\n", sphere->points[0]->spherical.x);
    for (int i = 1; i < 18; i++) {
        for (int j = 0; j < 36; j++) {
            fprintf(file, "%.4f ", sphere->points[index]->spherical.x);
            index++;
        }
        fprintf(file, "\n");
    }
    fprintf(file, "%.4f\n", sphere->points[613]->spherical.x);
}

void btn_save(earth_t *earth, const char *filename)
{
    FILE *file = fopen(earth->filename, "w");
    
    fprintf(file, "LTL\n");
    save_point(file, earth->sphere);
    fclose(file);
    for (int i = 0; earth->menu->btn_maps[i] != NULL; i++)
        free_button(earth->menu->btn_maps[i]);
    free(earth->menu->btn_maps);
    earth->menu->btn_maps = init_btn_maps(earth);
}
