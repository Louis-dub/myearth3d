/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Init menu
*/

#include <CSFML/Graphics.h>
#include <CSFML/Graphics/RectangleShape.h>
#include <CSFML/Graphics/Types.h>
#include <CSFML/System.h>
#include <CSFML/System/Vector2.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

#include "enums.h"
#include "my_functions.h"
#include "my_struct.h"

static void create_title(menu_t *menu, sfFont *font, sfVector2u *w_size)
{
    sfFloatRect rect;

    menu->title = sfText_create(font);
    sfText_setCharacterSize(menu->title, 60);
    sfText_setString(menu->title, "MyEarth3D");
    sfText_setFillColor(menu->title, sfWhite);
    sfText_setOutlineThickness(menu->title, 1.0);
    sfText_setOutlineColor(menu->title, sfBlack);
    rect = sfText_getLocalBounds(menu->title);
    sfText_setOrigin(menu->title, (sfVector2f){
        rect.size.x / 2.0,
        rect.size.y / 2.0,
    });
    sfText_setPosition(menu->title, (sfVector2f){
        w_size->x / 2.0,
        w_size->y * 0.1
    });    
}

static int find_nb_file(void)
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

button_t **init_btn_maps(earth_t *earth)
{
    int nb = find_nb_file();
    button_t **btns = malloc(sizeof(button_t*) * (nb + 1));
    DIR *dir = opendir("./maps");
    struct dirent *entry = readdir(dir);
    int i = 0;    
    
    while (entry != NULL) {
        if (strstr(entry->d_name, ".earth.txt") != NULL) {
            btns[i] = create_button(entry->d_name, earth->btn_maps_text, &(sfVector2f){
                earth->w->size.x / 2.0,
                earth->w->size.y * 0.4 + (i * 85)
            }, earth->font, btn_create_map, MENU);
            i++;
        }
        entry = readdir(dir);
    }
    closedir(dir);
    btns[nb] = NULL;
    return btns;
}

static sfRectangleShape *create_input(sfVector2u *w_size)
{
    sfRectangleShape *input = sfRectangleShape_create();
    sfFloatRect rect;
    
    sfRectangleShape_setSize(input, (sfVector2f){600.0, 96.0});
    sfRectangleShape_setFillColor(input, sfBlack);
    sfRectangleShape_setOutlineColor(input, sfWhite);
    sfRectangleShape_setOutlineThickness(input, 5.0);
    sfRectangleShape_setOrigin(input, (sfVector2f){300.0, 48.0});
    sfRectangleShape_setPosition(input, (sfVector2f){
        w_size->x / 2.0,
        w_size->y * 0.3
    });
    return input;
}

static cursor_t *create_cursor(menu_t *menu, sfVector2u *w_size)
{
    cursor_t *cursor = malloc(sizeof(cursor_t));
    sfFloatRect rect = sfText_getLocalBounds(menu->title);

    cursor->cursor = sfRectangleShape_create();
    sfRectangleShape_setOrigin(cursor->cursor, (sfVector2f){
        rect.size.x / 2.0,
        rect.size.y / 2.0,
    });
    sfRectangleShape_setPosition(cursor->cursor, (sfVector2f){
        w_size->x / 2.0,
        w_size->y * 0.1
    });
    sfRectangleShape_setSize(cursor->cursor, (sfVector2f){20.0, 90.0});
    sfRectangleShape_setFillColor(cursor->cursor, sfWhite);
    sfRectangleShape_setOutlineColor(cursor->cursor, sfWhite);
    return cursor;
}

menu_t *init_menu(sfFont *font, sfVector2u *w_size, earth_t *earth)
{
    menu_t *menu = malloc(sizeof(menu_t));

    menu->btn_create = earth->buttons[CREATE_MAP];
    menu->btn_small = earth->buttons[CREATE_LTL_MAP];
    menu->btn_big = earth->buttons[CREATE_BIG_MAP];
    menu->btn_maps = init_btn_maps(earth);
    create_title(menu, font, w_size);
    menu->input = create_input(w_size);
    menu->name = sfText_create(earth->font);
    menu->title_index = 0;
    sfText_setFillColor(menu->name, sfWhite);
    sfText_setCharacterSize(menu->name, 40);
    menu->cursor = create_cursor(menu, w_size);
    return menu;
}
