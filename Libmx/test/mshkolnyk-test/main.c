#include "inc/libmx.h"
#include <stdio.h>

void print_int(int n) {
    mx_printint(n);
    mx_printchar(' ');
}

int main() {
    // Тест функции mx_printchar
    printf("Testing mx_printchar: ");
    mx_printchar('A');
    mx_printchar('\n');

    // Тест функции mx_print_unicode
    printf("Testing mx_print_unicode: ");
    mx_print_unicode(1176963);  // Вывод символа Ω
    mx_printchar('\n');

    // Тест функции mx_printstr
    printf("Testing mx_printstr: ");
    mx_printstr("Hello, libmx!");
    mx_printchar('\n');

    // Тест функции mx_print_strarr
    printf("Testing mx_print_strarr: ");
    char *arr[] = {"Hello", "world", "!", NULL};
    mx_print_strarr(arr, ", ");
    mx_printchar('\n');

    // Тест функции mx_printint
    printf("Testing mx_printint: ");
    mx_printint(42);
    mx_printchar('\n');

    // Тест функции mx_pow
    printf("Testing mx_pow: ");
    double pow_result = mx_pow(2, 3);  // 2^3 = 8
    mx_printint((int)pow_result);
    mx_printchar('\n');

    // Тест функции mx_sqrt
    printf("Testing mx_sqrt: ");
    int sqrt_result = mx_sqrt(16);  // sqrt(16) = 4
    mx_printint(sqrt_result);
    mx_printchar('\n');

    // Тест функции mx_nbr_to_hex
    printf("Testing mx_nbr_to_hex: ");
    char *hex = mx_nbr_to_hex(255);  // 255 = FF
    mx_printstr(hex);
    mx_printchar('\n');
    free(hex);

    // Тест функции mx_hex_to_nbr
    printf("Testing mx_hex_to_nbr: ");
    unsigned long decimal = mx_hex_to_nbr("FF");  // FF = 255
    mx_printint(decimal);
    mx_printchar('\n');

    // Тест функции mx_itoa
    printf("Testing mx_itoa: ");
    char *itoa_result = mx_itoa(12345);
    mx_printstr(itoa_result);
    mx_printchar('\n');
    free(itoa_result);

    // Тест функции mx_foreach
    printf("Testing mx_foreach: ");
    int arr1[] = {1, 2, 3, 4, 5};
    mx_foreach(arr1, 5, print_int);
    mx_printchar('\n');

    // Тест функции mx_binary_search
    printf("Testing mx_binary_search: ");
    char *binary_arr[] = {"222", "Abcd", "aBc", "ab", "az", "z"};
    int count = 0;
    int index = mx_binary_search(binary_arr, 6, "ab", &count);
    printf("Index: %d, Iterations: %d\n", index, count);

    // Тест функции mx_bubble_sort
    printf("Testing mx_bubble_sort: ");
    char *sort_arr[] = {"abc", "xyz", "ghi", "def", NULL};
    int swaps = mx_bubble_sort(sort_arr, 4);
    printf("Swaps: %d\n", swaps);
    for (int i = 0; sort_arr[i] != NULL; i++) {
        printf("%s ", sort_arr[i]);
    }
    printf("\n");

    // Тест функции mx_quicksort
    printf("Testing mx_quicksort: ");
    char *quick_arr[] = {"Michelangelo", "Donatello", "Leonardo", "Raphael", NULL};
    int quick_swaps = mx_quicksort(quick_arr, 0, 3);
    printf("Quick sort swaps: %d\n", quick_swaps);
    for (int i = 0; quick_arr[i] != NULL; i++) {
        printf("%s ", quick_arr[i]);
    }
    printf("\n");

    // Тест функции mx_strlen
    printf("Testing mx_strlen: ");
    int len = mx_strlen("Hello");
    mx_printint(len);
    mx_printchar('\n');

    // Тест функции mx_swap_char
    printf("Testing mx_swap_char: ");
    char str[] = "ONE";
    mx_swap_char(&str[0], &str[1]);
    mx_printstr(str);  // Output: NOE
    mx_printchar('\n');

    // Тест функции mx_str_reverse
    printf("Testing mx_str_reverse: ");
    char str_rev[] = "game over";
    mx_str_reverse(str_rev);
    mx_printstr(str_rev);  // Output: revo emag
    mx_printchar('\n');

    // Тест функции mx_strdel
    printf("Testing mx_strdel: ");
    char *to_del = mx_strdup("To be deleted");
    mx_strdel(&to_del);
    printf("%s\n", to_del == NULL ? "Deleted" : "Not deleted");

    // Тест функции mx_del_strarr
    printf("Testing mx_del_strarr: ");
    char **strarr = mx_strsplit("hello world", ' ');
    mx_del_strarr(&strarr);
    printf("%s\n", strarr == NULL ? "Deleted" : "Not deleted");

    // Тест функции mx_get_char_index
    printf("Testing mx_get_char_index: ");
    int index_char = mx_get_char_index("hello", 'e');
    mx_printint(index_char);
    mx_printchar('\n');

    // Тест функции mx_strdup (с size_t n)
    printf("Testing mx_strdup: ");
    char *dup_str = mx_strdup("libmx");
    mx_printstr(dup_str);
    mx_printchar('\n');
    free(dup_str);

    // Тест функции mx_strndup
    printf("Testing mx_strndup: ");
    char *ndup_str = mx_strndup("libmx", 3);
    mx_printstr(ndup_str);
    mx_printchar('\n');
    free(ndup_str);

    // Тест функции mx_strnew
    printf("Testing mx_strnew: ");
    char *new_str = mx_strnew(10);
    if (new_str != NULL) {
        printf("New string created with size 10\n");
        free(new_str);
    } else {
        printf("Failed to create string\n");
    }

    // Тест функции mx_strcpy
    printf("Testing mx_strcpy: ");
    char src[] = "Hello, World!";
    char dst[20];
    mx_strcpy(dst, src);
    mx_printstr(dst);
    mx_printchar('\n');

    // Тест функции mx_strcat
    printf("Testing mx_strcat: ");
    char cat_src[] = " concatenated";
    char cat_dst[30] = "String";
    mx_strcat(cat_dst, cat_src);
    mx_printstr(cat_dst);
    mx_printchar('\n');

    // Тест функции mx_memset
    printf("Testing mx_memset: ");
    char mem[10];
    mx_memset(mem, 'A', 5);
    mem[5] = '\0';
    mx_printstr(mem);
    mx_printchar('\n');

    return 0;
}

