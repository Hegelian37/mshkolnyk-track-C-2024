#ifndef PATHFINDER_H
#define PATHFINDER_H

#include "libmx.h"
#include <limits.h>
#include <stdbool.h>

void mx_free_matrix(int **matrix, int size);
int **mx_copy_matrix(int **matrix, int size);
bool mx_isdigit(int c);
bool mx_isspace(char c);
int mx_atoi(const char *str);
char *mx_strchr(const char *s, int c);
void mx_printerr(const char *s);
int **mx_copy_matrix(int **matrix, int size);
void mx_free_matrix(int **matrix, int size);

typedef struct s_graph {
    int island_count; // current count of islands
    int max_island_count; // maximum allowed islands based on input
    char **islands; // array of island names
    int **adj_matrix; // adjacency matrix
} t_graph;

t_graph *mx_parse_file(const char *file_content);
t_graph *mx_create_graph(int island_count);

void mx_free_graph(t_graph *graph);
void mx_parse_process(char *file_content);
void mx_add_bridge(t_graph *graph, char *island1, char *island2, int length);
void mx_find_all_shortest_paths(t_graph *graph);

bool mx_validate_bridge_data(char **bridge_data);
bool mx_validate_format(const char *line);

void mx_print_shortest_paths(t_graph *graph, int **dist);
void mx_print_route(t_graph *graph, int **next, int i, int j);
void mx_print_distance(int **next, int **dist, int i, int j);
void mx_print_error(int line_number);

int mx_get_island_index(t_graph *graph, const char *island);
int mx_add_island(t_graph *graph, const char *island);

#endif

