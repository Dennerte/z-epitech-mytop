/*
** EPITECH PROJECT, 2025
** process_display.c
** File description:
** display process list using ncurses
*/

#include "my.h"

/*
** Reads UID from /proc/[pid]/status file
** Returns UID on success, -1 on error
*/
static int get_process_uid(int pid)
{
    char filepath[256];
    char line[512];
    FILE *fs = NULL;
    int uid = -1;

    snprintf(filepath, sizeof(filepath), "/proc/%d/status", pid);
    fs = fopen(filepath, "r");
    if (fs == NULL)
        return -1;
    while (fgets(line, sizeof(line), fs) != NULL) {
        if (strncmp(line, "Uid:", 4) == 0) {
            sscanf(line + 4, "%d", &uid);
            break;
        }
    }
    fclose(fs);
    return uid;
}

/*
** Checks if line matches UID and extracts username
** Returns 1 if match found, 0 otherwise
*/
static int match_uid_line(char *line, int uid, char *user, size_t size)
{
    char username[256];
    int file_uid;

    if (sscanf(line, "%[^:]:%*[^:]:%d", username, &file_uid) == 2) {
        if (file_uid == uid) {
            strncpy(user, username, size - 1);
            user[size - 1] = '\0';
            return 1;
        }
    }
    return 0;
}

/*
** Converts UID to username by reading /etc/passwd
** Returns 0 on success, -1 on error
*/
static int uid_to_username(int uid, char *user, size_t size)
{
    FILE *fs = fopen("/etc/passwd", "r");
    char line[512];

    if (fs == NULL)
        return -1;
    while (fgets(line, sizeof(line), fs) != NULL) {
        if (match_uid_line(line, uid, user, size)) {
            fclose(fs);
            return 0;
        }
    }
    fclose(fs);
    snprintf(user, size, "%d", uid);
    return 0;
}

/*
** Gets the username of the process owner by PID
** Returns 0 on success, -1 on error
*/
int get_process_user(int pid, char *user, size_t size)
{
    int uid = get_process_uid(pid);

    if (uid < 0)
        return -1;
    return uid_to_username(uid, user, size);
}
