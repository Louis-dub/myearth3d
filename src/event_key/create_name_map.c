/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Analyse key event for create map name
*/

#include <CSFML/Graphics.h>
#include <CSFML/Window.h>

#include "my_functions.h"
#include "my_struct.h"

void set_text_pos(sfText *name, sfVector2u *size)
{
    sfFloatRect rect = sfText_getLocalBounds(name);
    
    sfText_setOrigin(name, (sfVector2f){
        rect.size.x / 2.0,
        rect.size.y / 2.0
    });
    sfText_setPosition(name, (sfVector2f){
        size->x / 2.0,
        size->y * 0.3
    });
}

static void set_cursor_pos(sfRectangleShape *cursor, sfText *name, sfVector2u *size)
{
    sfFloatRect rect = sfText_getLocalBounds(name);
    
    sfRectangleShape_setPosition(cursor, (sfVector2f){
        size->x / 2.0 + rect.size.x / 2.0 + 20,
        size->y * 0.3
    });
}

void create_map_name(earth_t *earth, sfEvent *event)
{
    if (((event->text.unicode >= 97 && event->text.unicode <= 122)
         || event->text.unicode == 95)
        && earth->menu->title_index < 15) {
        earth->filename[earth->menu->title_index] = event->text.unicode;
        earth->menu->title_index++;
        earth->filename[earth->menu->title_index] = '\0';
        make_white(earth->menu->cursor);
        sfClock_restart(earth->menu->cursor->clock);
    }
    if (event->key.code == sfKeyBackspace && earth->menu->title_index > 0) {
        earth->menu->title_index--;
        earth->filename[earth->menu->title_index] = '\0';
        make_white(earth->menu->cursor);
        sfClock_restart(earth->menu->cursor->clock);
    }
    sfText_setString(earth->menu->name, earth->filename);
    set_text_pos(earth->menu->name, &earth->w->size);
    set_cursor_pos(earth->menu->cursor->cursor, earth->menu->name, &earth->w->size);
}
