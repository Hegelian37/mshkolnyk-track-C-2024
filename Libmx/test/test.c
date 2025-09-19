#include <stdio.h>
#include "../inc/libmx.h" // Include the header file for your library

int main(void) {
    // Test 1: mx_strlen
    const char *test_string = "Hello, library!";
    int length = mx_strlen(test_string); // Replace with the actual function from libmx
    printf("Length of '%s': %d\n", test_string, length);

    // Test 2: mx_strcmp
    const char *str1 = "Hello";
    const char *str2 = "World";
    int cmp_result = mx_strcmp(str1, str2); // Replace with the actual function
    printf("\nComparison of '%s' and '%s': %d\n", str1, str2, cmp_result);

    // Test 3: mx_strdup
    char *dup_str = mx_strdup(test_string); // Replace with the actual function
    printf("\nDuplicate of '%s': %s\n", test_string, dup_str);
    free(dup_str); // Assuming mx_strdup returns a dynamically allocated string

    // Test 4: mx_strcpy
    char buffer[50];
    mx_strcpy(buffer, test_string); // Replace with the actual function
    printf("\nCopied string: %s\n", buffer);

    // Test 5: mx_strcat
    char str3[50] = "Hello ";
    mx_strcat(str3, "World!"); // Replace with the actual function
    printf("\nConcatenated string: %s\n", str3);

    // Test 6: mx_strstr
    const char *substr = mx_strstr(test_string, "lib"); // Replace with the actual function
    printf("\nSubstring found: %s\n", substr);

    // Test 7: mx_get_char_index
    int index = mx_get_char_index(test_string, 'l'); // Replace with the actual function
    printf("\nFirst occurrence of 'l' in '%s': %d\n", test_string, index);

    // Test 8: mx_memset
    char mem_buffer[10];
    mx_memset(mem_buffer, 'A', 5); // Replace with the actual function
    mem_buffer[5] = '\0';
    printf("\nMemory set: %s\n", mem_buffer);

    // Test 9: mx_memcpy
    char dest_buffer[50];
    mx_memcpy(dest_buffer, test_string, mx_strlen(test_string)); // Replace with the actual function
    printf("\nMemory copied: %s\n", dest_buffer);

    // Test 10: mx_strnew
    char *new_str = mx_strnew(10); // Replace with the actual function
    if (new_str) {
        printf("\nNew string allocated with length 10\n");
        free(new_str);
    }

    // Test 11: mx_strtrim
    const char *trim_test = "   Hello, World!   ";
    char *trimmed_str = mx_strtrim(trim_test); // Replace with the actual function
    printf("\nTrimmed string: '%s'\n", trimmed_str);
    free(trimmed_str);

    // Test 12: mx_del_extra_spaces
    const char *spaces_test = "   Hello   World!   ";
    char *no_spaces = mx_del_extra_spaces(spaces_test); // Replace with the actual function
    printf("\nString with extra spaces removed: '%s'\n", no_spaces);
    free(no_spaces);

    // Test 13: mx_strsplit
    char **split_result = mx_strsplit(test_string, ' '); // Replace with the actual function
    printf("\nSplit string:\n");
    for (int i = 0; split_result[i] != NULL; i++) {
        printf("  - %s\n", split_result[i]);
        free(split_result[i]); // Free each split part
    }
    free(split_result); // Free the result array

    // Test 14: mx_itoa
    int num = 12345;
    char *itoa_result = mx_itoa(num); // Replace with the actual function
    printf("\nInteger to string conversion of %d: %s\n", num, itoa_result);
    free(itoa_result); // Assuming mx_itoa returns a dynamically allocated string

    // Test 15: mx_replace_substr
    const char *replace_test = "Hello, World!";
    char *replaced_str = mx_replace_substr(replace_test, "World", "Universe"); // Replace with the actual function
    printf("\nReplaced substring: '%s'\n", replaced_str);
    free(replaced_str);

    return 0;
}

