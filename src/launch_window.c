/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** launch csfml window
*/

#include <CSFML/Graphics.h>
#include <stddef.h>

#include "my_functions.h"
#include "my_struct.h"
#include "enums.h"

int launch_window(void)
{
    earth_t *earth = init_earth();

    while (sfRenderWindow_isOpen(earth->w->window)) {
        sfRenderWindow_clear(earth->w->window, earth->w->background[earth->screen]);
        while (sfRenderWindow_pollEvent(earth->w->window, &earth->w->event))
            analyse_event(earth, earth->w);
        if (earth->screen == MENU || earth->screen == CREATE)
            display_menu(earth->w->window, earth->menu, earth->screen);
        else {
            display_map(earth->w->window, earth->sphere);
            display_button(earth);
        }
        sfRenderWindow_display(earth->w->window);
        event_cursor(earth->menu->cursor, earth);
    }
    free_earth(earth);
    return 0;
}
