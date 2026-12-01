/*
** EPITECH PROJECT, 2025
** ncurses_draw.c
** File description:
** drawing ncurses
*/

#include "my.h"

/*
** Getting the time and then writing the first system line;
** the uptime, users, and the loadaverage.
** Returns nothing
*/
int draw_system_line1(system_t *sys)
{
    char time_str[16];

    get_time(time_str, sizeof(time_str));
    mvprintw(0, 0,
        "top - %s up %s, %d users, load average: %.2f, %.2f, %.2f\n",
        time_str,
        sys->uptime,
        sys->users,
        sys->loadavg[0],
        sys->loadavg[1],
        sys->loadavg[2]
    );
    return 0;
}

/*
** Writing the second system line; tasks;
** total task, tasks running, tasks sleeping,
** tasks stopped, and zombie tasks.
** Returns nothing
*/
int draw_system_line2(system_t *sys)
{
    mvprintw(1, 0,
        "Tasks: %d total, %d running, %d sleeping, %d stopped, %d zombie\n",
        sys->tasks.total,
        sys->tasks.running,
        sys->tasks.sleeping,
        sys->tasks.stopped,
        sys->tasks.zombie
    );
    return 0;
}

/*
** Writing system line 3; Cpu;
** cpu user, cpu system time,
** cpu nice, cpu idle, cpu iowait,
** cpu irq, cpu softirq, and cpu steal.
** Returns nothing
*/
int draw_system_line3_cpu(system_t *sys)
{
    mvprintw(2, 0,
        "%%Cpu(s): %.1f us, %.1f sy, %.1f ni, %.1f id, "
        "%.1f wa, %.1f hi, %.1f si, %.1f st\n",
        sys->cpu.user,
        sys->cpu.sys_time,
        sys->cpu.nice,
        sys->cpu.idle,
        sys->cpu.iowait,
        sys->cpu.irq,
        sys->cpu.softirq,
        sys->cpu.steal
    );
    return 0;
}

/*
** Writing system line 4 and 5;
** 4; memory;
** total memory, freed memory, used,
** memory, and buff cache memory.
** 5; swap memory;
** total swap, freed swap, used swap,
** and available swap.
** Returns nothing
*/
int draw_system_line4_and5_mem(system_t *sys)
{
    mvprintw(3, 0,
        "MiB Mem : %.1f total, %.1f free, %.1f used, %.1f buff/cache\n",
        sys->memory.total,
        sys->memory.free,
        sys->memory.used,
        sys->memory.buff_cache
    );
    mvprintw(4, 0,
        "MiB Swap: %.1f total, %.1f free, %.1f used. %.1f avail Mem\n\n",
        sys->memory.swap.total,
        sys->memory.swap.free,
        sys->memory.swap.used,
        sys->memory.swap.avail
    );
    return 0;
}
