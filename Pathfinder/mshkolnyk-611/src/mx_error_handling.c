#include "../inc/pathfinder.h"

// Helper function to format error messages with placeholders
static char *mx_format_error_message(const char *error_format, int line, const char *replacement) {
    char *error_message_result = NULL;
    const char *error_placeholder = mx_strstr(error_format, replacement ? "%s" : "%d");
    size_t len_format = mx_strlen(error_format);
    size_t len_replace = replacement ? mx_strlen(replacement) : 0;
    
    // Allocate memory for the formatted message
    error_message_result = (char *)malloc(len_format - 2 + (replacement ? len_replace : 11) + 1);  // +11 to handle int to string conversion
    
    if (!error_message_result) return NULL;

    if (error_placeholder) {
        // Copy prefix, replacement, and suffix based on the type of placeholder
        size_t len_prefix = error_placeholder - error_format;
        mx_strncpy(error_message_result, error_format, len_prefix);
        mx_strcpy(error_message_result + len_prefix, replacement ? replacement : mx_int_to_str(line));
        mx_strcpy(error_message_result + len_prefix + (replacement ? len_replace : mx_strlen(mx_int_to_str(line))), error_placeholder + 2);
    }
    else {
        // Copy the format if no placeholder is found
        mx_strcpy(error_message_result, error_format);
    }

    if (!replacement) free(mx_int_to_str(line));  // Only free if we allocated for line number
    
    return error_message_result;
}

// Main error handling function
void mx_error_handling(enum e_TypeError error, const char *filename, char *file_content, int line, int island_count, void *routes) {
    // Release dynamically allocated file_content and routes if they exist
    if (file_content) {
        free(file_content);
    }
    
    // Freeing routes if needed
    if (routes) {
        s_SetRoute (*route_array)[island_count] = (s_SetRoute (*)[island_count])routes;
    
        int i = 0;

        while (i < island_count) {
            int j = 0;
            
            while (j < island_count) {
                s_SetRoute *current_cell = &route_array[i][j];
                
                if (current_cell->routes) {
                    int k = 0;
                    
                    while (k < current_cell->count) {
                        free(current_cell->routes[k].route);  // Release each route
                        current_cell->routes[k].route = NULL; // Clear pointer for safety
                        ++k;
                    }
        
                    free(current_cell->routes);  // Release the routes array
                    current_cell->routes = NULL; // Clear pointer to avoid dangling references
                }
                
                ++j;
            }

            ++i;
        }
    }

    // Array of error messages
    static const char *errors[] = {
        [UsageError] = "usage: ./pathfinder [filename]\n",
        [ExistError] = "error: file %s does not exist\n",
        [EmptyError] = "error: file %s is empty\n",
        [LineError] = "error: line %d is not valid\n",
        [NumberError] = "error: invalid number of islands\n",
        [DuplicateError] = "error: duplicate bridges\n",
        [LengthsError] = "error: sum of bridges lengths is too big\n",
        [UnknownError] = "error: unknown error\n"
    };

    // Construct and print error message
    char *error_message = filename && (error == ExistError || error == EmptyError) ?
        mx_format_error_message(errors[error], 0, filename) :
        mx_format_error_message(errors[error], line, NULL);

    // Print error message and exit if present
    if (error_message != NULL) {
        mx_printerr(error_message);
        free(error_message);
        error_message = NULL;  // Set to NULL to avoid accidental reuse
    }
    
    exit(EXIT_FAILURE);
}

