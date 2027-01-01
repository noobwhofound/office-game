#include <ncurses.h>        
#include "menu.h"
#include "levels.h"


#define PINK 200 // kevin
#define DARK_GRAY 236 // background
#define LIGHT_GRAY 244 // texts
#define AQUA 87 // walls 
#define BLUE 26 // desks
#define RED 160 // npcs
#define GREEN 76 // corridors
#define YELLOW 226 // input
#define ORANGE 208 // output
#define BLACK 0
#define WHITE 15

#define MIN_LINES 39            // map starts at row 10 and is MAP_H + 2 high
#define MIN_COLS 112            // level list: 35 + 42 + 35
#define OUTPUT_H 15             


// gcc main.c menu.c draw.c levels_inoutput.c -o main -lncurses


int main(void)
{
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    start_color();
    init_pair(1, WHITE, PINK);
    init_pair(2, WHITE, DARK_GRAY);
    init_pair(3, LIGHT_GRAY, DARK_GRAY);
    init_pair(4, AQUA, DARK_GRAY);
    init_pair(5, BLUE, DARK_GRAY);
    init_pair(6, RED, DARK_GRAY);
    init_pair(7, GREEN, DARK_GRAY);
    init_pair(8, BLACK, YELLOW);
    init_pair(9, WHITE, ORANGE);
    init_pair(10, YELLOW, DARK_GRAY);
    init_pair(11, ORANGE, DARK_GRAY);

    bkgd(COLOR_PAIR(2));

    if (LINES < MIN_LINES || COLS < MIN_COLS) {
        mvprintw(0, 0, "Terminal too small: %dx%d.", COLS, LINES);
        mvprintw(1, 0, "Need at least %dx%d.", MIN_COLS, MIN_LINES);
        mvprintw(2, 0, "Press any key to exit.");
        getch();
        endwin();
        return 1;
    }

    int title_size = draw_title(stdscr, (LINES - 16) / 2, 1);
    refresh();
    int key = getch();
    if (key == 'q') {
        endwin();
        return 0;
    }
    erase();
    refresh();

    WINDOW *w_title = newwin(LINES, COLS, 0, 0);
    wbkgd(w_title, COLOR_PAIR(2));

    WINDOW *w_menu = newwin(LEVEL_COUNT * 2 + 3, MAX_NAME_LEN + 10, title_size + 2, (COLS - MAX_NAME_LEN - 10) / 2);
    WINDOW *w_help = newwin(10, 35, title_size + 2, (COLS - MAX_NAME_LEN - 10) / 2 - 35);
    WINDOW *w_tasks = newwin(10, 35, title_size + 2, (COLS - MAX_NAME_LEN - 10) / 2 + MAX_NAME_LEN + 10);

    int desks_window_size = COLS - MAX_NAME_LEN - 21;
    int inputs_window_size = MAX_NAME_LEN + 5;

    WINDOW *w_points = newwin(3, MAX_NAME_LEN + 20, 0, 0);
    WINDOW *w_current = newwin(6, 15, 3, 0);    // nlines, ncols, begin_y, begin_x
    WINDOW *w_desks   = newwin(9, desks_window_size, 0, MAX_NAME_LEN + 21);
    WINDOW *w_input   = newwin(6, inputs_window_size, 3, 16);
    WINDOW *w_output  = newwin(OUTPUT_H, COLS - MAP_W - 4, 10 + MAP_H + 2 - OUTPUT_H, MAP_W + 4);
    WINDOW *w_map     = newwin(MAP_H + 2, MAP_W + 2, 10, 1);
    WINDOW *w_message = newwin(MAP_H + 2 - OUTPUT_H, COLS - MAP_W - 4, 10, MAP_W + 4); 

    int LEVEL = 0;
    while (1) {
        werase(w_title);

        werase(w_menu);
        werase(w_help);
        werase(w_tasks);

        werase(w_points);
        werase(w_current);
        werase(w_desks);
        werase(w_input);
        werase(w_output);
        werase(w_map);
        werase(w_message);

        wrefresh(w_menu);
        wrefresh(w_help);
        wrefresh(w_tasks);

        wrefresh(w_points);
        wrefresh(w_current);
        wrefresh(w_desks);
        wrefresh(w_input);
        wrefresh(w_output);
        wrefresh(w_map);
        wrefresh(w_message);
        
        draw_title(w_title, 1, 0);
        wrefresh(w_title);
        LEVEL = draw_menu(w_menu, w_help, w_tasks, LEVEL);
        if (LEVEL == -1) break;
        werase(w_title);
        wrefresh(w_title);

        werase(w_menu);
        werase(w_help);
        werase(w_tasks);
        wrefresh(w_menu);
        wrefresh(w_help);
        wrefresh(w_tasks);
        
        if (! play_level(w_points, w_current, w_desks, w_input, w_output, w_map, w_message, LEVEL)) break;
    }

    endwin();
    return 0;
}