/*
** EPITECH PROJECT, 2025
** tasks.c
** File description:
** tasks
*/

#include "my.h"

/*
** Initializing the tasks.
** Returns nothing
*/
static void init_tasks(tasks_t *tasks)
{
    tasks->total = 0;
    tasks->running = 0;
    tasks->sleeping = 0;
    tasks->stopped = 0;
    tasks->zombie = 0;
}

/*
** Opening the directory and reading it.
** Returns -1 on error, 0 on success
*/
static int read_open(DIR **dir, struct dirent **entry)
{
    *dir = opendir("/proc");
    if (!*dir)
        return -1;
    *entry = readdir(*dir);
    return 0;
}

/*
** Counting all of the tasks.
** Returns nothing
*/
void count_state(char state, tasks_t *tasks)
{
    switch (state) {
        case 'R':
            tasks->running++;
            break;
        case 'S':
        case 'D':
            tasks->sleeping++;
            break;
        case 'T':
        case 't':
            tasks->stopped++;
            break;
        case 'Z':
            tasks->zombie++;
            break;
        default:
            break;
    }
}

/*
** Counting the total tasks.
** Returns nothing
*/
static void count_total(int fd, char *buf, tasks_t *tasks)
{
    ssize_t rd;
    char *p;

    if (fd < 0)
        return;
    rd = read(fd, buf, 511);
    close(fd);
    if (rd <= 0)
        return;
    buf[rd] = '\0';
    p = strchr(buf, ')');
    if (!p || !p[2])
        return;
    count_state(p[2], tasks);
    tasks->total++;
}

/*
** Handle entry to the file.
** Returns nothing
*/
static void handle_entry(struct dirent *entry, char *buf, tasks_t *tasks)
{
    char path[300];
    int fd;

    if (entry->d_name[0] < '0' || entry->d_name[0] > '9')
        return;
    snprintf(path, sizeof(path),
        "/proc/%s/stat", entry->d_name);
    fd = open(path, O_RDONLY);
    count_total(fd, buf, tasks);
}

/*
** Getting the tasks values.
** Returns -1 on error, 0 on success
*/
int get_tasks(tasks_t *tasks)
{
    DIR *dir;
    struct dirent *entry;
    char buf[550];

    init_tasks(tasks);
    if (read_open(&dir, &entry) == -1)
        return -1;
    while (entry) {
        handle_entry(entry, buf, tasks);
        entry = readdir(dir);
    }
    closedir(dir);
    return 0;
}
