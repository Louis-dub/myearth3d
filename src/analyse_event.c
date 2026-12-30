/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** analyse events
*/

#include <CSFML/Graphics.h>
#include <CSFML/System.h>

#include "enums.h"
#include "my_functions.h"
#include "my_struct.h"

void make_white(cursor_t *cursor)
{
    sfRectangleShape_setFillColor(cursor->cursor, sfWhite);
    sfRectangleShape_setOutlineColor(cursor->cursor, sfWhite);
    cursor->colour = true;
}

static void make_transparent(cursor_t *cursor)
{
    sfRectangleShape_setFillColor(cursor->cursor, sfTransparent);
    sfRectangleShape_setOutlineColor(cursor->cursor, sfTransparent);
    cursor->colour = false;
}

void event_cursor(cursor_t *cursor, earth_t *earth)
{
    if (earth->screen == CREATE) {
        cursor->time = sfClock_getElapsedTime(cursor->clock);
        cursor->second = cursor->time.microseconds;
        if (cursor->second > 500000) {
            if (cursor->colour)
                make_transparent(cursor);
            else
                make_white(cursor);
            sfClock_restart(cursor->clock);
        }
    }
}

void analyse_event(earth_t *earth, window_t *w)
{
    if (w->event.type == sfEvtClosed)
        sfRenderWindow_close(w->window);
    analyse_event_key_mouse(earth, w);
 }
