/*
** EPITECH PROJECT, 2025
** process_display.c
** File description:
** display process list using ncurses
*/

#include "my.h"

/*
** Reads all PIDs from /proc and returns sorted linked list
** Returns NULL on error
*/
process_t *read_process(void)
{
    DIR *dir = opendir("/proc");
    struct dirent *entry;
    process_t *head = NULL;

    if (dir == NULL)
        return NULL;
    entry = readdir(dir);
    while (entry != NULL) {
        head = process_dir_entry(entry, head);
        entry = readdir(dir);
    }
    closedir(dir);
    return head;
}

/*
** Frees entire process linked list
** Returns nothing
*/
void free_process_list(process_t *head)
{
    process_t *current = head;
    process_t *next = NULL;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

/*
** Formats time like top (00.00.00)
** Returns nothing
*/
static void format_time(unsigned long total_ticks, char *buffer, size_t size)
{
    long clk_tck = sysconf(_SC_CLK_TCK);
    unsigned long seconds = total_ticks / clk_tck;
    unsigned long centiseconds = ((total_ticks % clk_tck) * 100) / clk_tck;
    unsigned long minutes = seconds / 60;
    unsigned long secs = seconds % 60;

    centiseconds = centiseconds % 100;
    snprintf(buffer, size, "%lu:%02lu.%02lu", minutes, secs, centiseconds);
}

/*
** Formats memory value: show raw kB until it would exceed 7 chars,
** then switch to one-decimal gigabytes with a g
** Returns nothing
*/
void format_memory(unsigned long value_kb, char *buffer,
    size_t size, int is_virt)
{
    double value_gb;
    char tmp[32];
    int len;

    (void)is_virt;
    len = snprintf(tmp, sizeof(tmp), "%lu", value_kb);
    if (len > 0 && len <= 7) {
        snprintf(buffer, size, "%s", tmp);
        return;
    }
    value_gb = (double)value_kb / (1024.0 * 1024.0);
    snprintf(buffer, size, "%.1fg", value_gb);
}

/*
** Filters process by username if filter is set
** Returns 1 if process should be shown, 0 otherwise
*/
static int user_matches_filter(process_t *proc, system_t *sys)
{
    if (sys->filter_user[0] == '\0')
        return 1;
    return strcmp(proc->user, sys->filter_user) == 0;
}

/*
** Skips filtered processes for scrolling
** Returns current process after skip
*/
static process_t *skip_filtered(process_t *current, int offset, system_t *sys)
{
    while (current != NULL && offset > 0) {
        if (user_matches_filter(current, sys))
            offset--;
        current = current->next;
    }
    return current;
}

/*
** Draws filtered processes
** Returns nothing
*/
static void draw_filtered(process_t *current, system_t *sys)
{
    int row = POS_Y;
    char time_str[16];
    unsigned long total_ticks;

    while (current != NULL) {
        if (user_matches_filter(current, sys)) {
            total_ticks = current->utime + current->stime;
            format_time(total_ticks, time_str, sizeof(time_str));
            print_process_row(current, row, time_str);
            row++;
        }
        current = current->next;
    }
}

/*
** Displays the process list with scrolling support
** Returns nothing
*/
void draw_process_list(int scroll_offset, system_t *sys)
{
    process_t *current = sys->process_list;

    if (current == NULL) {
        printw("Error reading process information");
        return;
    }
    title_row();
    current = skip_filtered(current, scroll_offset, sys);
    draw_filtered(current, sys);
}
