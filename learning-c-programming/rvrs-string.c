#include <stdio.h>
#include <stdlib.h>

int main(void) {

    int i = 0;
    size_t capacity = 16;           // set initial cap
    size_t length = 0;
    char *str = malloc(capacity);
    int c;                          // must be `int`, not `char`, so it can hold EOF

    if (str == NULL) {
        perror("malloc failed");
        return 1;
    }

    printf("Enter your text: ");

    while ((c = getchar()) != '\n' && c != EOF) {
        // reserve 1 extra byte for the null terminator '\0'
        if (length + 1 >= capacity) {
            capacity *= 2;
            char *temp = realloc(str, capacity);
            if (temp == NULL) {
                perror("realloc failed");
                free(str);
                return 1;
            }
            str = temp;
        }
        str[length++] = (char)c;
    }

    str[length] = '\0';     // Cap the string

    for (i=length-1; i>=0; i--) {
        printf ("%c", str[i]);
    }

    free(str);
    
    return 0;
}

