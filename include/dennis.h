/*
** EPITECH PROJECT, 2025
** Main header - Game template
** File description:
** Central include for all game components
*/

#ifndef DENNIS_H
    #define DENNIS_H

    #include <unistd.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <fcntl.h>
    #include <ncurses.h>
    #include <sys/types.h>
    #include <string.h>
    #include <dirent.h>
    #include "mira.h"

typedef enum e_position {
    POS_Y = 7,
    POS_X = 0
} position_t;

typedef struct process_s {
    int pid;
    char user[256];
    char state;
    long priority;
    long nice;
    unsigned long vsize;
    unsigned long res;
    unsigned long shr;
    unsigned long utime;
    unsigned long stime;
    char command[256];
    double cpu_percent;
    double mem_percent;
    struct process_s *next;
} process_t;

process_t *read_process(void);
void free_process_list(process_t *head);
int my_str_isnum(char const *str);
process_t *process_dir_entry(struct dirent *entry, process_t *head);
void handle_scrolling(int ch, int *scroll_offset);
int get_process_user(int pid, char *user, size_t size);
process_t *insert_sorted(process_t *head, process_t *new_proc);
process_t *sort_by_cpu(process_t *head);
int parse_file_generic(const char *path, void *data,
    int (*parse_func)(char *, void *));
void calculate_process_percentages(process_t *proc, double total_mem);
process_t *get_selected_process(system_t *sys, int scroll_offset);
void prompt_kill_process(system_t *sys, int scroll_offset);

#endif
