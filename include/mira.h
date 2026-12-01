/*
** EPITECH PROJECT, 2025
** Main header - Game template
** File description:
** Central include for all game components
*/

#ifndef MIRA_H
    #define MIRA_H

    #include <unistd.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <fcntl.h>
    #include <ncurses.h>
    #include <sys/types.h>
    #include <string.h>

typedef struct tasks_s {
    int total;
    int running;
    int sleeping;
    int stopped;
    int zombie;
} tasks_t;

typedef struct cpu_s {
    float user;
    float nice;
    float sys_time;
    float idle;
    float iowait;
    float irq;
    float softirq;
    float steal;
} cpu_t;

typedef struct swap_s {
    double total;
    double free;
    double used;
    double avail;
} swap_t;

typedef struct memory_s {
    double total;
    double free;
    double used;
    double buff_cache;
    swap_t swap;
} memory_t;

typedef struct process_s process_t;

typedef struct system_s {
    double loadavg[3];
    char uptime[64];
    int users;
    tasks_t tasks;
    cpu_t cpu;
    cpu_t prev_cpu;
    memory_t memory;
    process_t *process_list;
    char filter_user[256];
    int delay_ms;
    int max_frames;
} system_t;

typedef struct uptime_s {
    double seconds;
    int days;
    int hours;
    int minutes;
} uptime_t;

#endif
