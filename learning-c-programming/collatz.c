#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

int main (void) {

    unsigned int user_input=1;
    int count=0;
    bool out_of_bounds = false;

    printf ("Please provide integer: ");
    scanf ("%u", &user_input);
    
    while (user_input >= 2) {
        if (user_input%2==0) {
            user_input = user_input/2;
            count++;
        }
        else {
            if (user_input > (UINT_MAX-1)/3) {
                printf ("out of bounds..");
                out_of_bounds = true;
                break;
            }
            user_input = (user_input * 3) + 1;
            count++;
        }
    }

    if (!out_of_bounds) {
        printf ("Problem reached 1 after %d steps..", count);
    }

    return 0;
}