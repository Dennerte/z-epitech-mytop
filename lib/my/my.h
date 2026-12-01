/*
** EPITECH PROJECT, 2025
** Main header - Game template
** File description:
** Central include for all game components
*/

#ifndef MY_H
    #define MY_H

    #include <unistd.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <fcntl.h>
    #include <ncurses.h>
    #include <curses.h>
    #include <sys/types.h>
    #include <string.h>
    #include <dirent.h>
    #include <signal.h>
    #include <time.h>
    #include <utmp.h>

/*
** Structs and enums from Dennis
*/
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

/*
** Structs from Mira
*/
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

/*
** All the functions prototypes
*/
int my_getloadavg(double loadavg[], int nelem);
void init_ncurses(void);
int draw_system_line1(system_t *sys);
int get_uptime(char *buffer, size_t size);
void get_time(char *buffer, size_t size);
int get_user_count(void);
int get_tasks(tasks_t *tasks);
int get_cpu_usage(system_t *sys);
int get_memory_usage(memory_t *mem);
int draw_system_line2(system_t *sys);
int draw_system_line3_cpu(system_t *sys);
int draw_system_line4_and5_mem(system_t *sys);
void draw_process_list(int scroll_offset, system_t *sys);
int update_process_list(system_t *sys);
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
void calculate_process_percentages(process_t *head, double total_mem);
process_t *get_selected_process(system_t *sys, int scroll_offset);
void prompt_kill_process(system_t *sys, int scroll_offset);
void print_process_row(process_t *current, int row, char *time_str);
void title_row(void);
void format_memory(unsigned long value_kb, char *buffer,
    size_t size, int is_virt);

#endif
