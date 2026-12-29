#include <stdio.h>
#include <string.h>
#include <math.h>

const char* colors[12] = {"black","brown","red","orange","yellow","green","blue","violet","grey","white","gold","silver"};

int main (void) {
    
    int nr_of_bands = 0;
    char input_color[20];
    double res_total=0;
    int band_indices[12];

    while ((nr_of_bands<3) || (nr_of_bands>=7)) {
        printf ("What is the number of resistor bands? (3-6) : ");
        scanf ("%d", &nr_of_bands);
    }

    for (int i=0;i<nr_of_bands;i++) {
        int found = -1;
        while (found == -1) {
            printf ("Please provide the next color: ");
            scanf ("%19s", input_color);
            for (int j=0;j<12;j++){
                if (strcmp(input_color, colors[j])==0) {        // if input is valid
                    band_indices[i] = j;                        // assign color master-index as current index (0 for black, etc)
                    found=j;
                    break;
                } 
            }
            if (found == -1) {
                    printf("Invalid color...\n");
            }
        }
    }

    if ((nr_of_bands==3) || (nr_of_bands==4)) {
        res_total = (band_indices[0] * 10 + band_indices[1]);
        if (band_indices[2] == 10) {
            res_total = res_total * 0.1;
        }
        else if (band_indices[2] == 11) {
            res_total = res_total * 0.01;
        }
        else {
            res_total = res_total * pow(10, band_indices[2]);
        }
    }
    
    if ((nr_of_bands==5) || (nr_of_bands==6)) {
        res_total = (band_indices[0] * 100 + band_indices[1]*10+band_indices[2]);
        if (band_indices[3] == 10) {
            res_total = res_total * 0.1;
        }
        else if (band_indices[3] == 11) {
            res_total = res_total * 0.01;
        }
        else {
            res_total = res_total * pow(10, band_indices[3]);
        }
    }

    if (res_total / 1000000 >= 1) {
        res_total = res_total / 1000000;
        printf ("The resistor value is: %.2f Mohm", res_total);

    }
    else if (res_total / 1000 >= 1) {
        res_total = res_total / 1000;
        printf ("The resistor value is: %.2f Kohm", res_total);

    }
    else {
        printf ("The resistor value is: %.2f ohm", res_total);
    }
    
    return 0;
}