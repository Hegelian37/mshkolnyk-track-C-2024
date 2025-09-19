#include "../../inc/libmx.h"

void mx_pop_back(t_list **head) {
    if (!head
        || !(*head)) {
        return;
    }

    if (!(*head)->next) {
        free(*head);
        *head = NULL;
    }
    else {
        t_list *current = *head;

        while (current->next && current->next->next) {
            current = current->next;
        }
        
        free(current->next);
        current->next = NULL;
    }
}

