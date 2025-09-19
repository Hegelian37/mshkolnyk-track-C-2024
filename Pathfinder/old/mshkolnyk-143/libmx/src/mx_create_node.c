#include "../../inc/libmx.h"

t_list *mx_create_node(void *data) {
    t_list *node = (t_list *)malloc(1 * 8);
    
    if (!node) {
        return NULL;
    }

    node->data = data;
    node->next = NULL;
    return node;
}

