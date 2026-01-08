#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

/* Перевіряє, чи є рядок коректним числом */
bool is_valid_number(const char *str) {
    if (*str == '+' || *str == '-') str++;
    if (*str == '\0') return false;
    
    bool has_digit = false;
    bool has_dot = false;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '.') {
            if (has_dot) return false;
            has_dot = true;
        } else if (isdigit((unsigned char)str[i])) {
            has_digit = true;
        } else {
            return false;
        }
    }
    
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '.') {
        return false;
    }
    
    return has_digit;
}

/* Перевіряє, чи є число додатнім */
bool is_positive(const char *str) {
    if (*str == '-') return false;
    
    char *endptr;
    double num = strtod(str, &endptr);
    
    if (*endptr != '\0' && !isspace((unsigned char)*endptr)) {
        return false;
    }
    
    return num > 0.0;
}

int main(int argc, char *argv[]) {
    bool positive_only = false;
    
    /* Обробка аргументів - ТІЛЬКИ мовчки */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--positive-only") == 0) {
            positive_only = true;
        }
        /* Видаляємо --help для простоти */
    }
    
    char buffer[1024];
    
    /* ТІЛЬКИ читання та вивід чисел - НІЯКИХ повідомлень */
    while (fgets(buffer, sizeof(buffer), stdin)) {
        int i = 0;
        while (buffer[i] != '\0') {
            while (buffer[i] != '\0' && 
                   (buffer[i] == ' ' || buffer[i] == '\t' || 
                    buffer[i] == '\n' || buffer[i] == '\r')) {
                i++;
            }
            
            if (buffer[i] == '\0') break;
            
            int start = i;
            
            while (buffer[i] != '\0' && 
                   buffer[i] != ' ' && buffer[i] != '\t' && 
                   buffer[i] != '\n' && buffer[i] != '\r') {
                i++;
            }
            
            char word[256];
            int word_len = i - start;
            if (word_len >= (int)sizeof(word)) word_len = sizeof(word) - 1;
            
            strncpy(word, &buffer[start], word_len);
            word[word_len] = '\0';
            
            if (is_valid_number(word)) {
                if (!positive_only || is_positive(word)) {
                    /* ТІЛЬКИ числа, по одному на рядок */
                    printf("%s\n", word);
                }
            }
        }
    }
    
    return 0;
}