#include "../../inc/libmx.h"

int mx_get_word_length(const char *s, char c, int pos) {
    // sub-function for getting a word length
    int len = 0;

    while (s[pos + len] != c && s[pos + len] != '\0') {
        len++;
    }

    return len;
}

char *mx_copy_word(const char *s, char c, int *pos) {
    // sub-function for copying the word got
    while (s[*pos] == c) {
        (*pos)++;
    }

    int len = mx_get_word_length(s, c, *pos);
    char *word = mx_strnew(len);

    if (word == NULL) {
        return NULL;
    }

    mx_strncpy(word, s + *pos, len);
    *pos += len;

    return word;
}

void mx_free_split_array(char **arr, int size) {
    // sub-function for freeing space of array
    for (int i = 0; i < size; i++) {
        free(arr[i]);
    }
    
    free(arr);
}

char **mx_strsplit(const char *s, char c) {
    // main function
    if (s == NULL) {
        return NULL;
    }
    
    int wordCnt = mx_count_words(s, c);
    char **arr = (char **)malloc((wordCnt + 1) * sizeof(char *));
    
    if (arr == NULL) {
        return NULL;
    }
    
    int pos = 0;
    
    for (int i = 0; i < wordCnt; i++) {
        arr[i] = mx_copy_word(s, c, &pos);

        if (arr[i] == NULL) {
            mx_free_split_array(arr, i);
            return NULL;
        }
    }

    arr[wordCnt] = NULL;
    return arr;
}

