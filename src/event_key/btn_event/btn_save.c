/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Event save button
*/

#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "my_struct.h"

static int find_nb_maps(void)
{
    DIR *dir = opendir("./maps");
    struct dirent *entry = readdir(dir);
    int nb = 0;
    
    while (entry != NULL) {
        if (strstr(entry->d_name, ".earth.txt") != NULL)
            nb++;
        entry = readdir(dir);
    }
    closedir(dir);
    return nb;
}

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

void btn_save(earth_t *earth)
{
    int nb = find_nb_maps();
    char filename[64];
    snprintf(filename, sizeof(filename), "./maps/%d.earth.txt", nb);
    FILE *file = fopen(filename, "w");
    
    fprintf(file, "LTL\n");
    save_point(file, earth->sphere);
    fclose(file);
}
