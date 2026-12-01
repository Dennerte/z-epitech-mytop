/*
** EPITECH PROJECT, 2025
** uptime.c
** File description:
** retrieve system uptime
*/

#include "my.h"

/*
** Opens the file and parse it.
** Returns -1 on error, 0 on success
*/
static int open_and_parse(uptime_t *uptime)
{
    FILE *fp;
    int fp_seconds;

    fp = fopen("/proc/uptime", "r");
    if (!fp)
        return -1;
    fp_seconds = fscanf(fp, "%lf", &uptime->seconds);
    if (fp_seconds != 1) {
        fclose(fp);
        return -1;
    }
    fclose(fp);
    return 0;
}

/*
** Converting the seconds into days, seconds into hours,
** and seconds into minutes.
** Returns nothing
*/
static int convert(uptime_t *uptime)
{
    uptime->days = uptime->seconds / 86400;
    uptime->hours = ((int)uptime->seconds % 86400) / 3600;
    uptime->minutes = ((int)uptime->seconds % 3600) / 60;
    return 0;
}

/*
** The fortmatting depending on how long it's been up.
** Returns nothing
*/
static int formatting(uptime_t *uptime, char *buffer, size_t size)
{
    if (uptime->days > 0)
        snprintf(buffer, size, "%d days, %d:%02d",
            uptime->days,
            uptime->hours,
            uptime->minutes);
    else if (uptime->hours > 0)
        snprintf(buffer, size, "%d:%02d", uptime->hours, uptime->minutes);
    else
        snprintf(buffer, size, "%d min", uptime->minutes);
    return 0;
}

/*
** Getting the uptime.
** Returns -1 on error, 0 on success
*/
int get_uptime(char *buffer, size_t size)
{
    uptime_t uptime;

    if (open_and_parse(&uptime) == -1)
        return -1;
    convert(&uptime);
    formatting(&uptime, buffer, size);
    return 0;
}
