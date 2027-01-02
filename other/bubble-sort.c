#include <stdio.h>

#define N 8

int array[N];
bool sorted = false;

int main (void) {

    int i=0;
    int cycle_counter;

    for (i=0; i<N; i++) {
        printf ("Please provide the next int: ");
        scanf ("%d", &array[i]);
    }

    int temp = 0;
    
    while (sorted == false) {
            cycle_counter = 0;
        for (i=0; i<N-1; i++) {
            if (array[i] > array[i+1]) {
                temp = array[i];
                array[i] = array[i+1];
                array[i+1] = temp;
                cycle_counter++;
            }
        }
        if (cycle_counter == 0){
            sorted = true;
        }
    }

    printf ("Here's your list, sorted: ");
    for (i=0;i<N-1;i++) {
        printf ("%d, ", array[i]);
    }
    printf ("%d", array[N-1]);
    return 0;
}