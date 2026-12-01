/*
** EPITECH PROJECT, 2025
** user_count.c
** File description:
** counting the active users
*/

#include "my.h"

/*
** Getting the user count.
** Returns -1 on error, user count on success
*/
int get_user_count(void)
{
    int fd;
    int rd;
    struct utmp ut;
    int users = 0;

    fd = open("/var/run/utmp", O_RDONLY);
    if (fd < 0)
        return -1;
    rd = read(fd, &ut, sizeof(struct utmp));
    while (rd == sizeof(struct utmp)) {
        if (ut.ut_type == USER_PROCESS)
            users++;
        rd = read(fd, &ut, sizeof(struct utmp));
    }
    close(fd);
    return users;
}
