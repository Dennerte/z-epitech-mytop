/*
** EPITECH PROJECT, 2025
** get_load_avg.c
** File description:
** getting the load avarage
*/

#include "my.h"

/*
** Read laod average.
** Returns -1 on error
*/
static int read_loadavg(char **line, size_t *len, FILE *fp)
{
    ssize_t ret;

    ret = getline(line, len, fp);
    if (ret == -1)
        return -1;
    return 0;
}

/*
** Parse load average.
** Returns -1 on error
*/
static int parse_loadavg(char *line, double loadavg[], int nelem)
{
    int ret;

    for (int i = 0; i < nelem; i++) {
        ret = sscanf(line, "%lf", &loadavg[i]);
        if (ret != 1)
            return -1;
        while (*line && *line != ' ')
            line++;
        while (*line == ' ')
            line++;
    }
    return 0;
}

/*
** Getting the load avarge.
** Returns -1 on error, 0 on success
*/
int my_getloadavg(double loadavg[], int nelem)
{
    FILE *fp;
    char *line = NULL;
    size_t len = 0;
    int ret;

    if (nelem <= 0)
        return -1;
    fp = fopen("/proc/loadavg", "r");
    if (fp == NULL)
        return -1;
    ret = read_loadavg(&line, &len, fp);
    fclose(fp);
    if (ret == -1)
        return -1;
    ret = parse_loadavg(line, loadavg, nelem);
    free(line);
    if (ret == -1)
        return -1;
    return 0;
}
