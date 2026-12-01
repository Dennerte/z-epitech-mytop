/*
** EPITECH PROJECT, 2025
** ncurses_draw.c
** File description:
** drawing ncurses
*/

#include "my.h"

/*
** Displays process information at given position
** Returns nothing
*/
void print_process_row(process_t *current, int row, char *time_str)
{
    char virt_str[16];
    char res_str[16];
    char shr_str[16];

    format_memory(current->vsize, virt_str, sizeof(virt_str), 1);
    format_memory(current->res, res_str, sizeof(res_str), 0);
    format_memory(current->shr, shr_str, sizeof(shr_str), 0);
    mvprintw(row, 0, "%d", current->pid);
    mvprintw(row, 7, "%s", current->user);
    mvprintw(row, 16, "%ld", current->priority);
    mvprintw(row, 20, "%ld", current->nice);
    mvprintw(row, 25, "%s", virt_str);
    mvprintw(row, 35, "%s", res_str);
    mvprintw(row, 43, "%s", shr_str);
    mvprintw(row, 51, "%c", current->state);
    mvprintw(row, 53, "%.1f", current->cpu_percent);
    mvprintw(row, 59, "%.1f", current->mem_percent);
    mvprintw(row, 67, "%s", time_str);
    mvprintw(row, 76, "%s", current->command);
}

/*
** Prints the title/header line for the process list
** Returns nothing
*/
void title_row(void)
{
    mvprintw(6, 0, "%s", "PID");
    mvprintw(6, 7, "%s", "USER");
    mvprintw(6, 16, "%s", "PR");
    mvprintw(6, 20, "%s", "NI");
    mvprintw(6, 25, "%s", "VIRT");
    mvprintw(6, 35, "%s", "RES");
    mvprintw(6, 43, "%s", "SHR");
    mvprintw(6, 51, "S");
    mvprintw(6, 53, "%s", "%CPU");
    mvprintw(6, 59, "%s", "%MEM");
    mvprintw(6, 67, "%s", "TIME+");
    mvprintw(6, 76, "%s", "COMMAND");
}
