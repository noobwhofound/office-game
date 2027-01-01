#include <ncurses.h>

#ifndef MENU_H
#define MENU_H

extern int draw_title(WINDOW *w_title, int y, int full);
extern int draw_menu(WINDOW *w_menu, WINDOW *w_help, WINDOW *w_tasks, int chosen_level);
extern int play_level(WINDOW *w_points, WINDOW *w_current, WINDOW *w_desks, WINDOW *w_input, WINDOW *w_output, WINDOW *w_map, WINDOW *w_message, int LEVEL);



#endif