#ifndef PATHFINDER_H
#define PATHFINDER_H

#include "../libmx/inc/libmx.h"
#include <limits.h>

#define MAX_NUM_ISLANDS 100

typedef struct {
    int length;
    int distance;    
    int *route;
} s_Route;

typedef struct {
    s_Route *routes;
    int capacity;
    int count;
} s_SetRoute;

enum e_TypeError {
    UsageError,
    ExistError,
    EmptyError,
    LineError,
    NumberError,
    DuplicateError,
    LengthsError,
    UnknownError
};

void mx_parse_process(int *num_islands, char *file_content, size_t *total_distance, int *unique_num_islands);
void mx_error_handling(enum e_TypeError error, const char *filename, char *file_content, int line, int num_islands, void *routes);
void mx_find_all_shortest_paths(int num_islands, int distance_mx[num_islands][num_islands], s_SetRoute routes[num_islands][num_islands]);
void mx_print_routes(int num_islands, s_SetRoute routes[num_islands][num_islands], int distance_mx[num_islands][num_islands], char *island_names[]);
void mx_free_total(char *file_content, int num_islands, s_SetRoute routes[num_islands][num_islands]);

char *helper_err_placeholder(const char *format, const char *replacement, int line_num);
char *mx_extract_data(char **ptr, char del, int *remaining_bridge_length);
int mx_find_island_name(int size, char *islands[size], char *island_name, int *unique_num_islands);
short mx_add_bridge(int num_islands, int island1_idx, int island2_idx, int distance_mx[num_islands][num_islands], char *bridge_length_str, size_t *total_distance);

int mx_mod_strtoi(const char *str);
void mx_init_mx(int size, int mx[size][size]);
void mx_init_str_arr(int size, char *arr[size]);
bool mx_island_name_validation(const char *name);

#endif

