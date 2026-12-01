/*
** EPITECH PROJECT, 2025
** main.c
** File description:
** testing main
*/

#include "my.h"

/*
** Updating all the values.
*/
static int update_basic_stats(system_t *sys)
{
    int loadavg = my_getloadavg(sys->loadavg, 3);
    int uptime = get_uptime(sys->uptime, sizeof(sys->uptime));
    int tasks = get_tasks(&sys->tasks);

    if (loadavg == -1) {
        sys->loadavg[0] = 0.0;
        sys->loadavg[1] = 0.0;
        sys->loadavg[2] = 0.0;
    }
    if (uptime == -1)
        snprintf(sys->uptime, sizeof(sys->uptime), "0 min");
    sys->users = get_user_count();
    if (sys->users == -1)
        sys->users = 0;
    if (tasks == -1)
        memset(&sys->tasks, 0, sizeof(sys->tasks));
    return 0;
}

static int update_system(system_t *sys)
{
    int cpu = get_cpu_usage(sys);
    int mem = get_memory_usage(&sys->memory);

    update_basic_stats(sys);
    if (cpu == -1)
        memset(&sys->cpu, 0, sizeof(sys->cpu));
    if (mem == -1)
        memset(&sys->memory, 0, sizeof(sys->memory));
    if (update_process_list(sys) == -1)
        sys->process_list = NULL;
    return 0;
}

/*
** Calling all the drawing functions.
*/
static void draw_screen(system_t *sys, int scroll_offset)
{
    erase();
    draw_system_line1(sys);
    draw_system_line2(sys);
    draw_system_line3_cpu(sys);
    draw_system_line4_and5_mem(sys);
    draw_process_list(scroll_offset, sys);
    refresh();
}

/*
** Handle keyboard input.
*/
static int handle_input(int *scroll_offset)
{
    int ch = getch();

    if (ch == ERR)
        return 0;
    if (ch == 'q' || ch == 'Q')
        return -1;
    if (ch == KEY_UP || ch == KEY_DOWN) {
        handle_scrolling(ch, scroll_offset);
        return 1;
    }
    return ch;
}

static void parse_args(int ac, char **av, system_t *sys)
{
    int value_index;

    for (int i = 1; i < ac; i++) {
        value_index = i + 1;
        if ((strcmp(av[i], "-u") == 0 || strcmp(av[i], "-U") == 0)
            && value_index < ac) {
            snprintf(sys->filter_user, sizeof(sys->filter_user), "%s",
                av[value_index]);
            i = value_index;
        }
        if (strcmp(av[i], "-d") == 0 && value_index < ac) {
            sys->delay_ms = (int)(atof(av[value_index]) * 1000);
            i = value_index;
        }
        if (strcmp(av[i], "-n") == 0 && value_index < ac) {
            sys->max_frames = atoi(av[value_index]);
            i = value_index;
        }
    }
}

static int check_frame_limit(system_t *sys, int frame_count)
{
    if (sys->max_frames <= 0)
        return 0;
    if (frame_count >= sys->max_frames)
        return 1;
    return 0;
}

static int update_frame_count(system_t *sys, int *frame_count)
{
    (*frame_count)++;
    return check_frame_limit(sys, *frame_count);
}

static void handle_sleep_input(system_t *sys, int *scroll_offset)
{
    int sleep_remaining = sys->delay_ms * 1000;
    int input_result;

    while (sleep_remaining > 0) {
        input_result = handle_input(scroll_offset);
        if (input_result == -1) {
            endwin();
            exit(0);
        }
        if (input_result == 1)
            draw_screen(sys, *scroll_offset);
        if (input_result == 'k' || input_result == 'K')
            prompt_kill_process(sys, *scroll_offset);
        usleep(50000);
        sleep_remaining -= 50000;
    }
}

static int main_loop(system_t *sys, int *scroll_offset)
{
    int frame_count = 0;

    while (1) {
        if (update_system(sys) == -1)
            return -1;
        draw_screen(sys, *scroll_offset);
        if (update_frame_count(sys, &frame_count))
            return 0;
        handle_sleep_input(sys, scroll_offset);
    }
}

/*
** Main.
*/
int main(int ac, char **av)
{
    system_t sys = {0};
    int scroll_offset = 0;

    sys.max_frames = -1;
    sys.delay_ms = 3000;
    parse_args(ac, av, &sys);
    init_ncurses();
    if (main_loop(&sys, &scroll_offset) == -1) {
        if (sys.process_list != NULL)
            free_process_list(sys.process_list);
        endwin();
        return 84;
    }
    if (sys.process_list != NULL)
        free_process_list(sys.process_list);
    endwin();
    return 0;
}
