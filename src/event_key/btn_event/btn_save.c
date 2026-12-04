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

static char *find_filename(void)
{
    char *filename = malloc(sizeof(char) * 64);
    DIR *dir = opendir("./maps");
    struct dirent *entry = readdir(dir);
    int nb = 0;
    
    while (entry != NULL) {
        if (strstr(entry->d_name, ".earth.txt") != NULL)
            nb++;
        entry = readdir(dir);
    }
    closedir(dir);
    snprintf(filename, 64, "./maps/%d.earth.txt", nb);
    return filename;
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

void btn_save(earth_t *earth, const char *filename)
{
    char *new_filename = earth->filename
        ? earth->filename
        : find_filename();
    FILE *file = fopen(new_filename, "w");
    
    earth->filename = new_filename;
    fprintf(file, "LTL\n");
    save_point(file, earth->sphere);
    fclose(file);
}
