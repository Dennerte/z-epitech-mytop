/*
** EPITECH PROJECT, 2025
** process_parse.c
** File description:
** parse process statistics
*/

#include "my.h"

/*
** Extracts command name from /proc/[pid]/stat line
** Returns 0 on success, -1 on error
*/
static int extract_comm(char *line, process_t *proc)
{
    char *comm_start = strchr(line, '(');
    char *comm_end = strrchr(line, ')');
    char comm[256];
    size_t len;

    if (comm_start == NULL || comm_end == NULL || comm_end <= comm_start)
        return -1;
    len = comm_end - comm_start - 1;
    if (len >= sizeof(comm))
        len = sizeof(comm) - 1;
    strncpy(comm, comm_start + 1, len);
    comm[len] = '\0';
    strncpy(proc->command, comm, sizeof(proc->command) - 1);
    proc->command[sizeof(proc->command) - 1] = '\0';
    return 0;
}

/*
** Parses /proc/[pid]/stat line
** Returns number of fields parsed
*/
static int parse_stat_helper(char *line, process_t *proc)
{
    char *comm_end = strrchr(line, ')');

    if (extract_comm(line, proc) != 0)
        return -1;
    sscanf(line, "%d", &proc->pid);
    sscanf(comm_end + 1, " %c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u"
        " %lu %lu %*d %*d %ld %ld %*d %*d %*u %lu %lu",
        &proc->state, &proc->utime, &proc->stime,
        &proc->priority, &proc->nice, &proc->vsize, &proc->res);
    proc->vsize = proc->vsize / 1024;
    proc->res = proc->res * sysconf(_SC_PAGESIZE) / 1024;
    return 23;
}

/*
** Parses /proc/[pid]/stat file and extracts process information
** Only reads: PID, Priority, Nice value, Virtual memory size
** Returns 0 on success, -1 on error
*/
static int parse_stat_file(int pid, process_t *proc)
{
    char filepath[256];
    char line[512];
    FILE *fs = NULL;
    int field_count;

    snprintf(filepath, sizeof(filepath), "/proc/%d/stat", pid);
    fs = fopen(filepath, "r");
    if (fs == NULL)
        return -1;
    if (fgets(line, sizeof(line), fs) == NULL) {
        fclose(fs);
        return -1;
    }
    fclose(fs);
    field_count = parse_stat_helper(line, proc);
    return (field_count >= 23) ? 0 : -1;
}

/*
** Reads shared memory from /proc/[pid]/statm
** Returns 0 on success, -1 on error
*/
static int read_shr_memory(int pid, process_t *proc)
{
    char filepath[256];
    FILE *fs = NULL;
    unsigned long size;
    unsigned long resident;
    unsigned long shared;

    snprintf(filepath, sizeof(filepath), "/proc/%d/statm", pid);
    fs = fopen(filepath, "r");
    if (fs == NULL)
        return -1;
    if (fscanf(fs, "%lu %lu %lu", &size, &resident, &shared) != 3) {
        fclose(fs);
        return -1;
    }
    fclose(fs);
    proc->shr = shared * sysconf(_SC_PAGESIZE) / 1024;
    return 0;
}

/*
** Reads /proc/[pid]/stat and /proc/[pid] owner to return a process_t
** PID, USER, Priority, Nice value, Virtual memory size
** Returns NULL on error
*/
static process_t *read_process_stat(int pid)
{
    process_t *proc = NULL;

    proc = malloc(sizeof(process_t));
    if (proc == NULL)
        return NULL;
    if (parse_stat_file(pid, proc) != 0) {
        free(proc);
        return NULL;
    }
    if (read_shr_memory(pid, proc) != 0) {
        free(proc);
        return NULL;
    }
    if (get_process_user(pid, proc->user, sizeof(proc->user)) != 0) {
        free(proc);
        return NULL;
    }
    return proc;
}

/*
** Processes a directory entry and adds to list if valid PID
** Returns updated head pointer
*/
process_t *process_dir_entry(struct dirent *entry, process_t *head)
{
    process_t *proc = NULL;
    int pid;

    if (!my_str_isnum(entry->d_name))
        return head;
    pid = atoi(entry->d_name);
    proc = read_process_stat(pid);
    if (proc != NULL) {
        proc->next = NULL;
        head = insert_sorted(head, proc);
    }
    return head;
}
