/*
** EPITECH PROJECT, 2025
** cpu.c
** File description:
** retrieve system cpu usage
*/

#include "my.h"

/*
** Reads cpu from "/proc/stat".
** Returns -1 on error, 0 on success
*/
static int read_cpu(char *buf, size_t size)
{
    int fd = open("/proc/stat", O_RDONLY);
    int rd;

    if (fd < 0)
        return -1;
    rd = read(fd, buf, size - 1);
    close(fd);
    if (rd <= 0)
        return -1;
    buf[rd] = '\0';
    return 0;
}

/*
** Parsing out the cpu values;
** user, nice, system time, idle,
** iowait, irq, softirq, steal.
** Returns nothing
*/
static void scan_cpu(char *buf, cpu_t *cpu)
{
    sscanf(buf, "cpu %f %f %f %f %f %f %f %f",
        &cpu->user,
        &cpu->nice,
        &cpu->sys_time,
        &cpu->idle,
        &cpu->iowait,
        &cpu->irq,
        &cpu->softirq,
        &cpu->steal);
}

/*
** Calculating the current total and the previous
** total with the help of the cpu values.
** Returns the delta total.
*/
static int calculate_total(cpu_t *curr, cpu_t *prev)
{
    unsigned long prev_total;
    unsigned long curr_total;

    curr_total = curr->user + curr->nice + curr->sys_time +
        curr->idle + curr->iowait + curr->irq +
        curr->softirq + curr->steal;
    prev_total = prev->user + prev->nice + prev->sys_time +
        prev->idle + prev->iowait + prev->irq +
        prev->softirq + prev->steal;
    if (curr_total <= prev_total)
        return 0;
    return curr_total - prev_total;
}

/*
** Calculating all the cpu values by subtracting
** the prevous values with the current values,
** then times a hundred and divaded by the total delta.
** The total delta we get from the previous function by
** subtracting the previous total with the current total.
** Returns nothing
*/
static void calculate_cpu(cpu_t *curr, cpu_t *prev,
    cpu_t *out, unsigned long total_delta)
{
    out->user = (double)(curr->user - prev->user) * 100 / total_delta;
    out->nice = (double)(curr->nice - prev->nice) * 100 / total_delta;
    out->sys_time =
        (double)(curr->sys_time - prev->sys_time)
        * 100.0 / total_delta;
    out->idle = (double)(curr->idle - prev->idle) * 100 / total_delta;
    out->iowait = (double)(curr->iowait - prev->iowait) * 100 / total_delta;
    out->irq = (double)(curr->irq - prev->irq) * 100 / total_delta;
    out->softirq = (double)(curr->softirq - prev->softirq) * 100 / total_delta;
    out->steal = (double)(curr->steal - prev->steal) * 100 / total_delta;
}

/*
** Getting the cpu usages.
** Returns -1 on error, 0 on success
*/
int get_cpu_usage(system_t *sys)
{
    cpu_t curr;
    char buf[500];
    unsigned long total;

    if (read_cpu(buf, sizeof(buf)) == -1)
        return -1;
    scan_cpu(buf, &curr);
    total = calculate_total(&curr, &sys->prev_cpu);
    if (total == 0)
        return -1;
    calculate_cpu(&curr, &sys->prev_cpu, &sys->cpu, total);
    sys->prev_cpu = curr;
    return 0;
}
