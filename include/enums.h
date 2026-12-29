/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Enums definition
*/

#ifndef ENUMS_H_
#define ENUMS_H_

typedef enum cursor_type_s {
    HAND,
    ARROW,
    TYPE_COUNT
} cursor_type_t;

typedef enum button_click_s {
    CREATE_MAP,
    CREATE_LTL_MAP,
    CREATE_BIG_MAP,
    GO_MENU,
    RESET,
    SAVE,
    BTN_COUNT
} button_click_t;

typedef enum mouse_pressed_s {
    NONE,
    MAP,
    POINT
} mouse_pressed_t;

typedef enum type_square_s {
    TRIANGLE,
    SQUARE
} type_square_t;

typedef enum screen_s {
    MENU,
    CREATE,
    EDIT,
    SCREEN_COUNT
} screen_t;

#endif
