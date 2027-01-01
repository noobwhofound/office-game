#include <ncurses.h>
#include "levels.h"        
#include "levels_inoutput.h"
#include <stdlib.h>
#include <math.h>
#include "draw.h"
#include <time.h>
#include "office_art.h"
#include <string.h>

int draw_title(WINDOW *w_title, int y, int full) {
    int rows = (int) (sizeof(the_office_art) / sizeof(the_office_art[0]));
    int line_size = strlen(the_office_art[0]);
    for (int i = 0; i < rows; i++)
        mvwprintw(w_title, y + i, (COLS - line_size) / 2, "%s", the_office_art[i]);

    if (full) {     
        char text[] = "Made by Amirmahdi Hosseini";
        mvwprintw(w_title, y + rows + 2, (COLS - strlen(text)) / 2, "%s", text);
        char text2[] = "Press any key to play";
        mvwprintw(w_title, LINES - 3, (COLS - strlen(text2)) / 2, "%s", text2);
    }
    return rows;
}


int draw_menu(WINDOW *w_menu, WINDOW *w_help, WINDOW *w_tasks, int chosen_level) {
    wbkgd(w_menu, COLOR_PAIR(2));
    wbkgd(w_help, COLOR_PAIR(2));
    wbkgd(w_tasks, COLOR_PAIR(2));
    keypad(w_menu, TRUE);
    WINDOW *w_task_text = derwin(w_tasks, 6, getmaxx(w_tasks) - 4, 2, 2);   

    int key = 0;
    while (key != 'q') {
        werase(w_menu);
        werase(w_help);
        werase(w_tasks);

        wattron(w_menu, COLOR_PAIR(3));
        box(w_menu, 0, 0);
        wattroff(w_menu, COLOR_PAIR(3));

        wattron(w_help, COLOR_PAIR(3));
        box(w_help, 0, 0);
        wattroff(w_help, COLOR_PAIR(3));
        
        wattron(w_tasks, COLOR_PAIR(3));
        box(w_tasks, 0, 0);
        wattroff(w_tasks, COLOR_PAIR(3));

        for (int i = 0; i < LEVEL_COUNT; i++) {
            if (i == chosen_level) {
                wattron(w_menu, A_BOLD);
                mvwprintw(w_menu, 2 + i * 2, 2, "> %d.%s <", i + 1, LEVEL_NAME[i]);
                wattroff(w_menu, A_BOLD);
            }
            else {
                mvwprintw(w_menu, 2 + i * 2, 2, "%d.%s", i + 1, LEVEL_NAME[i]);
            }
        }

        mvwprintw(w_help, 2, 2, "Press space/enter to play");
        mvwprintw(w_help, 4, 2, "Press up/down to move");
        mvwprintw(w_help, 6, 2, "Press q to exit");

        mvwprintw(w_task_text, 0, 0, "%s", LEVEL_TASK[chosen_level]);

        wrefresh(w_menu);
        wrefresh(w_help);
        wrefresh(w_tasks);

        key = wgetch(w_menu);

        if (key == 'w' || key == 'a' || key == KEY_UP) {
            if (chosen_level > 0) chosen_level--;
            else chosen_level = LEVEL_COUNT - 1;
        }
        else if (key == 's' || key == 'd' || key == KEY_DOWN) {
            if (chosen_level < LEVEL_COUNT - 1) chosen_level++;
            else chosen_level = 0;
        }
        else if (key == ' ' || key == '\n' || key == '\r' || key == KEY_ENTER) {
            delwin(w_task_text);
            return chosen_level;
        }
    }
    delwin(w_task_text);
    return -1;
}

int play_level(WINDOW *w_points, WINDOW *w_current, WINDOW *w_desks, WINDOW *w_input, WINDOW *w_output, WINDOW *w_map, WINDOW *w_message, int LEVEL){
    srand(time(NULL));
    int memory_numbers[20];
    int memory_has_number[20] = {0};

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
    int lost = 0;               

    int points = 50;

    int desks_window_size = COLS - MAX_NAME_LEN - 21;
    int inputs_window_size = MAX_NAME_LEN + 5;

    wbkgd(w_points, COLOR_PAIR(2));
    wbkgd(w_current, COLOR_PAIR(2));
    wbkgd(w_desks, COLOR_PAIR(2));
    wbkgd(w_input, COLOR_PAIR(2));
    wbkgd(w_output, COLOR_PAIR(2));
    wbkgd(w_map, COLOR_PAIR(2));
    wbkgd(w_message, COLOR_PAIR(2));

    WINDOW *w_task_text = derwin(w_message, 5, getmaxx(w_message) - 2, 1, 1);

    int key = 0;
    while (key != 'q' && key != 'r') {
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
            mvwprintw(w_current, 1, 1, "_");

        
        
        wattrset(w_desks, COLOR_PAIR(3));
        mvwprintw(w_desks, 0, 2, "Desks");
        wattrset(w_desks, COLOR_PAIR(5));
        for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
            if (memory_has_number[i]) 
                mvwprintw(w_desks, (i / 3) + 1, (i % 3) * (desks_window_size / 3) + 1, "%c:%d ", MEMORY_TILES[i], memory_numbers[i]);
            else 
                mvwprintw(w_desks, (i / 3) + 1, (i % 3) * (desks_window_size / 3) + 1, "%c:_", MEMORY_TILES[i]);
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
        for (int i = 0; i < outputed; i++)
            mvwprintw(w_output, i + 1, 2, "%d", outputs[i]);
        if (lost)
            mvwprintw(w_output, outputed + 1, 2, "%d (wrong)", current);
        mvwprintw(w_output, getmaxy(w_output) - 2, 2, "%d / %d", outputed, output_count);

        draw_map(w_map);
        wattron(w_map, COLOR_PAIR(1));
        mvwaddch(w_map, ky + 1, kx + 1, '@');     /* after the map, so he is on top */
        wattroff(w_map, COLOR_PAIR(1));

        wattrset(w_message, COLOR_PAIR(3));
        mvwprintw(w_message, 0, 2, "Message");
        wattrset(w_message, COLOR_PAIR(2));
        mvwprintw(w_task_text, 0, 0, "%s", LEVEL_TASK[LEVEL]);
        
        wrefresh(w_points);
        wrefresh(w_current);
        wrefresh(w_desks);
        wrefresh(w_input);
        wrefresh(w_output);
        wrefresh(w_map);
        wrefresh(w_message);

        int is_lost = lost || points < 0;
        if (is_lost || outputed == output_count) {
            int color = is_lost ? 6 : 7;
            wattron(w_message, COLOR_PAIR(color));
            mvwprintw(w_message, 7, 1, is_lost ? "You Lost!" : "You Won!");
            wattroff(w_message, COLOR_PAIR(color));
            wrefresh(w_message);
            do {
                key = getch();
            } while (key != 'q' && key != 'r');
            break;
        }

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
                lost = 1;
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
                
    }

    delwin(w_task_text);
    free(inputs);
    free(outputs);

    return (key == 'q') ? 0 : 1;
}