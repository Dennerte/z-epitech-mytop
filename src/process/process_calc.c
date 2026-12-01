/*
** EPITECH PROJECT, 2025
** process_calc.c
** File description:
** calculate process CPU and memory percentages
*/

#include "my.h"

/*
** Reads system uptime in seconds from /proc/uptime
** Returns uptime on success, -1 on error
*/
static double get_system_uptime(void)
{
    FILE *fp = fopen("/proc/uptime", "r");
    double uptime;

    if (fp == NULL)
        return -1.0;
    if (fscanf(fp, "%lf", &uptime) != 1) {
        fclose(fp);
        return -1.0;
    }
    fclose(fp);
    return uptime;
}

/*
** Calculates CPU percentage
** %CPU = (total_process_time / uptime) * 100
** Returns nothing
*/
static void calculate_cpu_percent(process_t *proc, double uptime)
{
    unsigned long total_time = proc->utime + proc->stime;
    double seconds = (double)total_time / sysconf(_SC_CLK_TCK);

    if (uptime > 0)
        proc->cpu_percent = (seconds / uptime) * 100.0;
    else
        proc->cpu_percent = 0.0;
}

/*
** Calculates memory percentage
** %MEM = (resident_memory / total_memory) * 100
** Returns nothing
*/
static void calculate_mem_percent(process_t *proc, double total_mem_kb)
{
    if (total_mem_kb > 0)
        proc->mem_percent = ((double)proc->res / total_mem_kb) * 100.0;
    else
        proc->mem_percent = 0.0;
}

/*
** Calculates CPU and MEM percentages for all processes
** Gives total system memory
** Returns nothing
*/
void calculate_process_percentages(process_t *head, double total_mem_mib)
{
    process_t *current = head;
    double uptime = get_system_uptime();
    double total_mem_kb = total_mem_mib * 1024.0;

    if (uptime < 0) {
        while (current != NULL) {
            current->cpu_percent = 0.0;
            current->mem_percent = 0.0;
            current = current->next;
        }
        return;
    }
    while (current != NULL) {
        calculate_cpu_percent(current, uptime);
        calculate_mem_percent(current, total_mem_kb);
        current = current->next;
    }
}

/*
** Updates the process list in the struct system_t
** Returns 0 on success, -1 on error
*/
int update_process_list(system_t *sys)
{
    process_t *head = read_process();

    if (head == NULL)
        return -1;
    if (sys->process_list != NULL)
        free_process_list(sys->process_list);
    calculate_process_percentages(head, sys->memory.total);
    sys->process_list = sort_by_cpu(head);
    return 0;
}
