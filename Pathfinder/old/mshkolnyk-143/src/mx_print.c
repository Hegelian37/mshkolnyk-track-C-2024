#include "pathfinder.h"

void mx_print_route(t_graph *graph, int **next, int i, int j) {
    mx_printstr(graph->islands[i]);
    while (i != j) {
        i = next[i][j];
        mx_printstr(" -> ");
        mx_printstr(graph->islands[i]);
    }
}

void mx_print_distance(int **next, int **dist, int i, int j) {
    if (next[i][j] == j) {
        mx_printint(dist[i][j]);
    }
    else {
        int total_distance = dist[i][next[i][j]];
        mx_printint(total_distance);
        
        while (i != j) {
            i = next[i][j];
            
            if (i != j) {
                mx_printstr(" + ");
                mx_printint(dist[i][next[i][j]]);
                total_distance += dist[i][next[i][j]];
            }
        }
        
        mx_printstr(" = ");
        mx_printint(total_distance);
    }
}

void mx_print_error(int line_number) {
    mx_printerr("error: line ");
    mx_printerr(mx_itoa(line_number));
    mx_printerr(" is not valid");
    mx_printerr("\n");
}

