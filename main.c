#include <ncurses.h>
#include "levels.h"         /* MAP_H, MAP_W, ROOMS, SPAWN, ... */
#include "levels_inoutput.h"
#include <stdlib.h>
#include <math.h>
#include "draw.h"
#include <time.h>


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


// gcc main.c draw.c levels_inoutput.c -o main -lncurses


int main(void)
{
    srand(time(NULL));
    int memory_numbers[20];
    int memory_has_number[20] = {0};

    int LEVEL = 1; 

    build_map(LEVEL);

    /* Kevin's first cell: corner of his room + place inside the room */
    int r = find_room(LEVEL, SPAWN[LEVEL][0]);
    int ky = ROOMS[r][2] + SPAWN[LEVEL][1];
    int kx = ROOMS[r][3] + SPAWN[LEVEL][2];
    int moves = 0;

    int input_count;
    int *inputs; 
    inputs = generate_inputs(LEVEL, &input_count);

    
    int taken = 0;              /* how many inputs are already picked up */

    int current = 0;            /* Kevin's number...                     */
    int has_number = 0;         /* ...but only if this is 1              */

    int output_count;
    int *outputs;
    outputs = generate_outputs(LEVEL, inputs, input_count, &output_count);

    int outputed = 0;

    int points = 50;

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

    int desks_window_size = COLS - MAX_NAME_LEN - 21;
    int inputs_window_size = MAX_NAME_LEN + 5;

    WINDOW *w_points = newwin(3, MAX_NAME_LEN + 20, 0, 0);
    WINDOW *w_current = newwin(3, 15, 3, 0);    // nlines, ncols, begin_y, begin_x
    WINDOW *w_desks   = newwin(9, desks_window_size, 0, MAX_NAME_LEN + 21);
    WINDOW *w_input   = newwin(6, inputs_window_size, 3, 16);
    WINDOW *w_output  = newwin(3, 15, 6, 0);
    WINDOW *w_map     = newwin(MAP_H + 2, MAP_W + 2, 10, 1);
    WINDOW *w_message = newwin(MAP_H + 2, COLS - MAP_W - 3, 10, MAP_W + 4); 

    wbkgd(w_points, COLOR_PAIR(2));
    wbkgd(w_current, COLOR_PAIR(2));
    wbkgd(w_desks, COLOR_PAIR(2));
    wbkgd(w_input, COLOR_PAIR(2));
    wbkgd(w_output, COLOR_PAIR(2));
    wbkgd(w_map, COLOR_PAIR(2));
    wbkgd(w_message, COLOR_PAIR(2));

    int key = 0;
    while (key != 'q') {
        werase(w_points);
        werase(w_current);
        werase(w_desks);
        werase(w_input);
        werase(w_output);
        werase(w_map);
        werase(w_message);

        wattron(w_points, COLOR_PAIR(3));
        box(w_points, 0, 0);
        wattroff(w_points, COLOR_PAIR(3));

        wattron(w_current, COLOR_PAIR(3));
        box(w_current, 0, 0);
        wattroff(w_current, COLOR_PAIR(3));

        wattron(w_desks, COLOR_PAIR(3));
        box(w_desks, 0, 0);
        wattroff(w_desks, COLOR_PAIR(3));

        wattron(w_input, COLOR_PAIR(3));
        box(w_input, 0, 0);
        wattroff(w_input, COLOR_PAIR(3));

        wattron(w_output, COLOR_PAIR(3));
        box(w_output, 0, 0);
        wattroff(w_output, COLOR_PAIR(3));

        wattron(w_map, COLOR_PAIR(3));
        box(w_map, 0, 0);
        wattroff(w_map, COLOR_PAIR(3));

        wattron(w_message, COLOR_PAIR(3));
        box(w_message, 0, 0);
        wattroff(w_message, COLOR_PAIR(3));

        wattrset(w_points, COLOR_PAIR(3));
        points = 50 + (10 * outputed) - (moves / 20);
        mvwprintw(w_points, 0, 2, "Level : %d", LEVEL + 1);
        wattrset(w_points, COLOR_PAIR(2));
        mvwprintw(w_points, 1, 1, "%s", LEVEL_NAME[LEVEL]);
        mvwprintw(w_points, 1, MAX_NAME_LEN + 20 - 12, "Points : %d", points);

        wattrset(w_current, COLOR_PAIR(3));
        mvwprintw(w_current, 0, 2, "Current");
        wattrset(w_current, COLOR_PAIR(2));
        if (has_number)
            mvwprintw(w_current, 1, 1, "%d", current);
        else
            mvwprintw(w_current, 1, 1, "-");

        
        
        wattrset(w_desks, COLOR_PAIR(3));
        mvwprintw(w_desks, 0, 2, "Desks");
        wattrset(w_desks, COLOR_PAIR(5));
        for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
            if (memory_has_number[i]) 
                mvwprintw(w_desks, (i / 3) + 1, (i % 3) * (desks_window_size / 3) + 1, "%c:%d ", MEMORY_TILES[i], memory_numbers[i]);
            else 
                mvwprintw(w_desks, (i / 3) + 1, (i % 3) * (desks_window_size / 3) + 1, "%c:-", MEMORY_TILES[i]);
        }

        wattrset(w_input, COLOR_PAIR(3));
        mvwprintw(w_input, 0, 2, "Inputs");
        wattrset(w_input, COLOR_PAIR(10));
        for (int i = 0; i < input_count - taken; i++) {
            mvwprintw(w_input, (i / 10) + 1, (i % 10) * (inputs_window_size / 10) + 1, "%d", inputs[i + taken]);
        }
        wattrset(w_input, COLOR_PAIR(3));
        mvwprintw(w_input, 4, inputs_window_size - 9, "%d left", input_count - taken);
        
        wattrset(w_output, COLOR_PAIR(3));
        mvwprintw(w_output, 0, 2, "Outputs");
        wattrset(w_output, COLOR_PAIR(11));
        mvwprintw(w_output, 1, 1, "%d / %d", outputed, output_count);

        draw_map(w_map);
        wattron(w_map, COLOR_PAIR(1));
        mvwaddch(w_map, ky + 1, kx + 1, '@');     /* after the map, so he is on top */
        wattroff(w_map, COLOR_PAIR(1));

        wattrset(w_message, COLOR_PAIR(3));
        mvwprintw(w_message, 0, 2, "Message");
        wattrset(w_message, COLOR_PAIR(2));
        mvwprintw(w_message, 1, 1, "%s", LEVEL_TASK[LEVEL]);
        
        wrefresh(w_points);
        wrefresh(w_current);
        wrefresh(w_desks);
        wrefresh(w_input);
        wrefresh(w_output);
        wrefresh(w_map);
        wrefresh(w_message);

        key = getch();

        int ny = ky, nx = kx;           /* where he wants to go */
        if (key == 'w') ny--;
        if (key == 's') ny++;
        if (key == 'a') nx--;
        if (key == 'd') nx++;

        if (key == 'w' || key == 'a' || key == 's' || key == 'd')
            moves++;                    /* counts even if a wall stops him */

        if (can_walk(ny, nx)) {
            ky = ny;
            kx = nx;
        }

        if (key == 'i' && map[ky][kx] == 'I' && taken < input_count) {
            current = inputs[taken];
            has_number = 1;
            taken++;
        }

        else if (key == 'o' && map[ky][kx] == 'O' && has_number) {
            if (outputs[outputed] == current) {
                outputed++;
            }
            else {
                erase();
                mvprintw(MAP_H / 2, (MAP_W - 9) / 2, "You Lost!");
                refresh();
                break;
            }
        }

        else if (key == 'm') {
            for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
                if (MEMORY_TILES[i] == map[ky][kx]) {
                    if (has_number) {
                        memory_numbers[i] = current;
                        memory_has_number[i] = 1;
                    }
                    break;
                }
            }
        }

        else if (key == '+') {
            for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
                if (MEMORY_TILES[i] == map[ky][kx]) { 
                    if (has_number && memory_has_number[i]) 
                        current += memory_numbers[i];
                    break;
                }
            }
        }

        else if (key == '-') {
            for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
                if (MEMORY_TILES[i] == map[ky][kx]) { 
                    if (has_number && memory_has_number[i]) 
                        current -= memory_numbers[i];
                    break;
                }
            }
        }
                
            
         

        if (points < 0) {
            erase();
            mvprintw(MAP_H / 2, (MAP_W - 9) / 2, "You Lost!");
            refresh();
            break;
        }

        if (outputed == output_count) {
            erase();
            mvprintw(MAP_H / 2, (MAP_W - 8) / 2, "You Won!");
            refresh();
            break;
        }
    
    }

    free(inputs);
    free(outputs);
    endwin();
    return 0;
}