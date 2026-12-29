#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


bool string_check (const char *, size_t length);


int main (void) {
    
    size_t capacity = 20;
    size_t length = 0;
    char *str = malloc(capacity);
    int c;

    if (str == NULL) {
        printf ("malloc failed..");
        return 1;
    }

    printf ("Please provide credit card number: ");

    while ((c = getchar()) != '\n' && c != EOF) {
        if (length + 1 >= capacity) {
            break;
        }
        if (isdigit((unsigned char)c)) {
            str[length++] = (char)c;
        }
    }

    if (length < 12) {
        printf ("credit card numbers cannot have a length below 12.");
        free(str);
        return 1;
    }

    str[length] = '\0';
    // run through arithmetic check
    bool valid = string_check (str, length);
    // print result
    if (valid) {
        printf ("the number you provided belongs to a credit card.");
    }
    else {printf ("this number is invalid.");}
    free (str);

    return 0;

}


bool string_check (const char *str, size_t length) {
    bool valid = false;
    size_t i;
    unsigned char *local_str = malloc(length);
    int sum = 0;

    if (local_str == NULL) {
        return false;
    }

    for (i = 0; i < length; i++) {
        unsigned char digit = (unsigned char)(str[i] - '0');
        local_str[i] = digit;
    }
    // lunh algorithm
    for (i = length - 2; ; i -= 2) {
        local_str[i] *= 2; 
        if (local_str[i] > 9) {
            local_str[i] = local_str[i] - 9;
        }
        if (i < 2) {
            break;
        }
    }
    for (i=0; i<length; i++) {
        sum += local_str[i];
    }
    if (sum % 10 == 0) {
        valid = true;
    }
    free (local_str);

    return valid;
}