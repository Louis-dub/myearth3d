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

void btn_save(earth_t *earth)
{
    int nb = find_nb_maps();
    char filename[64];
    snprintf(filename, sizeof(filename), "./maps/%d.earth.txt", nb);
    FILE *file = fopen(filename, "w");
    
    fwrite("LTL\n", 4, 1,  file);
    fclose(file);
}
