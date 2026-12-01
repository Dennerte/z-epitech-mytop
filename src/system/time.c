/*
** EPITECH PROJECT, 2025
** time.c
** File description:
** getting the time
*/

#include "my.h"

/*
** Getting the time.
** Returns nothing
*/
void get_time(char *buffer, size_t size)
{
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    strftime(buffer, size, "%H:%M:%S", tm);
}
