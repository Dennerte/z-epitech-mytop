/*
** EPITECH PROJECT, 2025
** memory.c
** File description:
** retrieve system memory usage
*/

#include "my.h"

/*
** Reading the "/proc/meminfo" file.
** Returns -1 on error
*/
static int read_mem_info(char *buf, size_t size)
{
    int fd = open("/proc/meminfo", O_RDONLY);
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
** Parsing the memory info.
** Returns nothing
*/
static void parse_mem_info(char *buf, memory_t *mem,
    double *buffers, double *cached)
{
    char *line = strtok(buf, "\n");

    while (line) {
        sscanf(line, "MemTotal: %lf kB", &mem->total);
        sscanf(line, "MemFree: %lf kB", &mem->free);
        sscanf(line, "Buffer: %lf kB", buffers);
        sscanf(line, "Cached: %lf kB", cached);
        sscanf(line, "SwapTotal: %lf kB", &mem->swap.total);
        sscanf(line, "SwapFree: %lf kB", &mem->swap.free);
        sscanf(line, "MemAvailable: %lf kB", &mem->swap.avail);
        line = strtok(NULL, "\n");
    }
}

/*
** Calculating all the memory values.
** Returns nothing
*/
static void calculate_memory(memory_t *mem,
    double buffers, double cached)
{
    mem->buff_cache = buffers + cached;
    mem->used = mem->total - mem->free - mem->buff_cache;
    mem->total /= 1024.0;
    mem->free /= 1024.0;
    mem->used /= 1024.0;
    mem->buff_cache /= 1024.0;
    mem->swap.used = mem->swap.total - mem->swap.free;
    mem->swap.total /= 1024.0;
    mem->swap.free /= 1024.0;
    mem->swap.used /= 1024.0;
    mem->swap.avail /= 1024.0;
}

/*
** Getting the memory usages.
** Returns -1 on error, 0 on success
*/
int get_memory_usage(memory_t *mem)
{
    char buf[1000];
    double buffers = 0;
    double cached = 0;

    if (read_mem_info(buf, sizeof(buf)) == -1)
        return -1;
    parse_mem_info(buf, mem, &buffers, &cached);
    calculate_memory(mem, buffers, cached);
    return 0;
}
