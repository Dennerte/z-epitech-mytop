/*
** EPITECH PROJECT, 2025
** ncurses_init.c
** File description:
** initializing ncurses
*/

#include "my.h"

/*
** Initializing all the ncurses.
** Returns nothing
*/
void init_ncurses(void)
{
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
}
