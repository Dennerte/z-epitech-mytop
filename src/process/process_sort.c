/*
** EPITECH PROJECT, 2025
** process_display.c
** File description:
** display process list using ncurses
*/

#include "my.h"

/*
** Inserts process into linked list
** Returns head pointer
*/
process_t *insert_sorted(process_t *head, process_t *new_proc)
{
    process_t *current = NULL;

    if (head == NULL)
        return new_proc;
    current = head;
    while (current->next != NULL)
        current = current->next;
    current->next = new_proc;
    return head;
}

/*
** Sorts process list by CPU percentage (descending) using merge sort
** Returns new head pointer
*/
static process_t *merge_by_cpu(process_t *left, process_t *right)
{
    process_t *result = NULL;

    if (left == NULL)
        return right;
    if (right == NULL)
        return left;
    if (left->cpu_percent >= right->cpu_percent) {
        result = left;
        result->next = merge_by_cpu(left->next, right);
    } else {
        result = right;
        result->next = merge_by_cpu(left, right->next);
    }
    return result;
}

/*
** Splits linked list into two halves for merge sort
** Returns nothing
*/
static void split_list(process_t *head, process_t **left, process_t **right)
{
    process_t *slow = head;
    process_t *fast = head->next;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *left = head;
    *right = slow->next;
    slow->next = NULL;
}

/*
** Sorts process list by CPU percentage (highest first)
** Returns new head pointer
*/
process_t *sort_by_cpu(process_t *head)
{
    process_t *left = NULL;
    process_t *right = NULL;

    if (head == NULL || head->next == NULL)
        return head;
    split_list(head, &left, &right);
    left = sort_by_cpu(left);
    right = sort_by_cpu(right);
    return merge_by_cpu(left, right);
}
