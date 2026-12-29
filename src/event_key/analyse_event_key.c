/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Analyse key and mouse events
*/

#include <CSFML/Graphics.h>
#include <CSFML/Window.h>
#include <CSFML/Window/Event.h>
#include <stdbool.h>

#include "enums.h"
#include "my_functions.h"
#include "my_struct.h"

static button_t *check_btn_click(earth_t *earth, window_t *w)
{
    int x = w->event.mouseButton.position.x + w->set_view.x;
    int y = w->event.mouseButton.position.y + w->set_view.y;
    int xb = 0;
    int yb = 0;
    int start = earth->screen == MENU ? 0 : CREATE ? 1 : 2;
    int end = earth->screen == EDIT ? BTN_COUNT : CREATE ? 2 : 1;

    for (int i = start; i < end; i++) {
        xb = earth->buttons[i]->position.x;
        yb = earth->buttons[i]->position.y;
        if (xb <= x && x <= xb + 300 && yb <= y && y <= yb + 48) {
            earth->buttons[i]->display = earth->buttons[i]->click;
            return earth->buttons[i];
        }
    }
    xb = 0;
    yb = 0;
    if (earth->screen == MENU)
        for (int i = 0; earth->menu->btn_maps[i]; i++) {
            xb = earth->menu->btn_maps[i]->position.x;
            yb = earth->menu->btn_maps[i]->position.y;
            if (xb <= x && x <= xb + 545 && yb <= y && y <= yb + 75) {
                earth->menu->btn_maps[i]->display = earth->menu->btn_maps[i]->click;
                return earth->menu->btn_maps[i];
            }
        }
    return NULL;
}

static void mouse_pressed(window_t *w, sphere_t *sphere, earth_t *earth)
{
    int x = w->event.mouseButton.position.x;
    int y = w->event.mouseButton.position.y;
    int t = 0;
    int id = 0;

    earth->btn_click = check_btn_click(earth, w);
    if (earth->btn_click)
        return;
    if (!sphere) {
        w->if_mouse_pressed = NONE;
        return;
    }
    w->if_mouse_pressed = MAP;
    w->coor_mouse_pressed.x = x;
    w->coor_mouse_pressed.y = y;
    for (int i = 0; i < sphere->nbs[1]; i++) {
        t = sphere->square_points[i]->type == SQUARE ? 4 : 3;
        for (int j = 0; j < t; j++) {
            id = sphere->square_points[i]->ids[j];
            if ((sphere->points[id]->screen.x - w->set_view.x) - sphere->nbs[2] <= x && (sphere->points[id]->screen.x - w->set_view.x) + sphere->nbs[2] >= x &&
                (sphere->points[id]->screen.y - w->set_view.y) - sphere->nbs[2] <= y && (sphere->points[id]->screen.y - w->set_view.y) + sphere->nbs[2] >= y) {
                w->if_mouse_pressed = POINT;
                w->touch_point = id;
            }
        }
    }
}

void analyse_event_key_mouse(earth_t *earth, window_t *w)
{
    switch (w->event.type) {
    case sfEvtResized:
        resize_window(w, earth->sphere);
        replace_menu_element(earth->menu, &earth->w->size);
        break;
    case sfEvtMouseWheelScrolled:
        mouse_scroll(w, earth->sphere);
        break;
    case sfEvtMouseButtonPressed:
        mouse_pressed(w, earth->sphere, earth);
        break;
    case sfEvtMouseButtonReleased:
        if (earth->btn_click)
            btn_released(earth->btn_click, earth);
        w->if_mouse_pressed = NONE;
        break;
    case sfEvtMouseMoved:
        if (w->if_mouse_pressed == MAP)
            rotate_map(w, earth->sphere);
        if (w->if_mouse_pressed == POINT)
            move_point(w, earth->sphere);
        if (w->if_mouse_pressed == NONE && !earth->btn_click) {
            btn_hover(&w->event, earth->buttons, w, earth->screen);
            if (earth->screen == MENU)
                btn_maps_hover(earth->menu->btn_maps, &w->event, w);
        }
        break;
    case sfEvtKeyPressed:
        move_map(earth, w->event.key.code);
        if (earth->screen == CREATE)
            create_map_name(earth, &w->event);
        break;
    case sfEvtTextEntered:
        if (earth->screen == CREATE)
            create_map_name(earth, &w->event);
        break;
    default:
        break;
    }
}
