/*
** EPITECH PROJECT, 2025
** process_input.c
** File description:
** handle process list input helpers
*/

#include "my.h"

/*
** Reads all PIDs from /proc and returns sorted linked list
** Returns NULL on error
*/
void handle_scrolling(int key, int *scroll_offset)
{
    if (key == KEY_UP) {
        if (*scroll_offset > 0)
            (*scroll_offset)--;
    } else if (key == KEY_DOWN) {
        (*scroll_offset)++;
    }
}

/*
** Checks if process user matches filter
** Returns 1 if matches or no filter set, 0 otherwise
*/
static int user_matches_filter(process_t *proc, system_t *sys)
{
    if (sys->filter_user[0] == '\0')
        return 1;
    return strcmp(proc->user, sys->filter_user) == 0;
}

/*
** Gets the selected process based on scroll offset and filter
** Returns pointer to selected process or NULL if none
*/
process_t *get_selected_process(system_t *sys, int scroll_offset)
{
    process_t *current = sys->process_list;
    int to_skip = scroll_offset;

    while (current != NULL) {
        if (!user_matches_filter(current, sys)) {
            current = current->next;
            continue;
        }
        if (to_skip == 0)
            return current;
        to_skip--;
        current = current->next;
    }
    return NULL;
}

/*
** Prompts user to kill selected process
** Sends SIGTERM if confirmed
** Returns nothing
*/
void prompt_kill_process(system_t *sys, int scroll_offset)
{
    process_t *target = get_selected_process(sys, scroll_offset);
    int response;
    int height;
    int width_unused;

    if (target == NULL)
        return;
    getmaxyx(stdscr, height, width_unused);
    (void)width_unused;
    nodelay(stdscr, FALSE);
    echo();
    mvprintw(height - 1, 0, "Send SIGTERM to PID %d (%s)? (y/N): ",
        target->pid, target->command);
    clrtoeol();
    refresh();
    response = getch();
    noecho();
    nodelay(stdscr, TRUE);
    if (response == 'y' || response == 'Y')
        kill(target->pid, SIGTERM);
}
