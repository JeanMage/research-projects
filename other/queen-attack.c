#include <stdio.h>

char rows[8] = {'1','2','3','4','5','6','7','8'};
char columns[8] = {'a','b','c','d','e','f','g','h'};


int main (void) {
    char white_queen[3];
    char black_queen[3];
    bool hit = false;
    bool bad_input = true;
    int i,j;

    //user input and satanization
    while (bad_input == true) {
        bool white_ok = false;
        printf ("Provide white queen position: ");
        scanf ("%2s", white_queen);
        printf ("Provide black queen position: ");
        scanf ("%2s", black_queen);

        
        for (i=0;i<8;i++) {
            if (white_queen[0] == columns[i]) {
                for (j=0;j<8;j++) {
                    if (white_queen[1] == rows[j]) {
                        white_ok = true;
                    }
                }
            }
        }
        if (white_ok) {
            for (i=0;i<8;i++) {
                if (black_queen[0] == columns[i]) {
                    for (j=0;j<8;j++) {
                        if (black_queen[1] == rows[j]) {
                            bad_input = false;    
                        }
                    }
                }
            }
        }
        if ((white_queen[0] == black_queen[0]) && (white_queen[1] == black_queen[1])) {
            printf("Invalid input..\n");
            bad_input = true;
        } else if (bad_input) {
            printf("Invalid input...\n");
        }
    }

    // hit conditions
    if ((white_queen[0] - black_queen[0]) == (white_queen[1] - black_queen[1])) {
        hit = true;
    }
    if ((white_queen[0] - black_queen[0]) == -(white_queen[1] - black_queen[1])) {
    hit = true;
}
    if ((white_queen[0] == black_queen[0]) || (white_queen[1] == black_queen[1])) {
        hit = true;
    }

    // print result
    if (hit == true) {printf ("We have a hit!");}
    else {printf("We have no hit..");}
}