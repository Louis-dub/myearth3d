/*
** DUBOIS PROJECT, 2026
** myearth3d
** File description:
** Functions prototypes
*/

#ifndef INCLUDED_MY_FUNCTIONS_H
    #define INCLUDED_MY_FUNCTIONS_H
    #include <CSFML/Graphics.h>
    #include <CSFML/System.h>
    #include "my_struct.h"

// src
int launch_window(void);
void analyse_event(earth_t *earth, window_t *w);
square_points_t **sort_squares(square_points_t **square_points, int len);
void event_cursor(cursor_t *cursor, earth_t *earth);
void make_white(cursor_t *cursor);

// init
earth_t *init_earth(void);
window_t *init_window(void);
sphere_t *init_sphere(sfVector2u *size, char *filename, int mode);
void init_textures(sphere_t *sphere);
button_texture_t *load_btn_texture(void);
button_texture_t *load_btn_maps_text(void);
button_t *create_button(char *text, button_texture_t *textures, sfVector2f *pos, sfFont *font,
                        void (*function)(earth_t*, const char*), screen_t screen);
void init_button(button_t *buttons[BTN_COUNT], earth_t *earth);
menu_t *init_menu(sfFont *font, sfVector2u *w_size, earth_t *earth);
button_t **init_btn_maps(earth_t *earth);
sfVertexArray *init_vertex(point_t **points, square_points_t **square_points, sphere_t *sphere);
square_points_t **create_square_points_list_b(point_t **points, sphere_t *sphere);

// free
void free_earth(earth_t *earth);
void free_window(window_t *w);
void free_sphere(sphere_t *sphere);
void free_btn_text(button_texture_t *btn_texture);
void free_button(button_t *btn);
void free_buttons(button_t *buttons[BTN_COUNT]);
void free_menu(menu_t *menu);

// maths
sfVector2i project_iso_point(sfVector3f *cartesian, sphere_t *sphere, sfVector2u *size);
void recalculation(window_t *w, sphere_t *sphere);
void apply_rotation(sphere_t *sphere);
void set_cartesian(sfVector3f *cartesian, sfVector3f *rotate_cartesian, sphere_t *sphere);
void depth(square_points_t **square_points, sphere_t *sphere);

// event_key
void analyse_event_key_mouse(earth_t *earth, window_t *w);
void resize_window(window_t *w, sphere_t *sphere);
void replace_menu_element(menu_t *menu, sfVector2u *size);
void mouse_scroll(window_t *w, sphere_t *sphere);
void rotate_map(window_t *w, sphere_t *sphere);
void move_point(window_t *w, sphere_t *sphere);
void move_map(earth_t *earth, sfKeyCode code);
void create_map_name(earth_t *earth, sfEvent *event);
void set_text_pos(sfText *name, sfVector2u *size);
// btn_event
void btn_hover(sfEvent *event, button_t *buttons[BTN_COUNT], window_t *w, screen_t mode);
void btn_maps_hover(button_t **btn, sfEvent *event, window_t *w);
void btn_released(button_t *btn, earth_t *earth);
void set_pos_btn(button_t *buttons[BTN_COUNT], sfVector2f *set_view);
// btn function
void btn_create_map(earth_t *earth, const char *filename);
void btn_reset(earth_t *earth, const char *filename);
void btn_go_menu(earth_t *earth, const char *filename);
void btn_save(earth_t *earth, const char *filename);

// display
void display_map(sfRenderWindow *w, sphere_t *sphere);
void display_xyz(sfRenderWindow *w, sphere_t *sphere, sfVector2u size);
void display_button(earth_t *earth);
void display_menu(sfRenderWindow *w, menu_t *menu, screen_t screen);

#endif
