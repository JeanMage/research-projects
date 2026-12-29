#include <stdio.h>
# include <math.h>

int score_calc (double x, double y, double radius);

int main (void) {
    double x, y;
    int throw_score;
    
    printf ("Provide x coordinate: ");
    scanf ("%lf", &x);
    printf ("Provide y coordinate: ");
    scanf ("%lf", &y);

    double radius = sqrt(x * x + y * y);

    if ((x == 0.0) || (y == 0.0)) {
        throw_score = 0;
    }
    else if (radius <= 6.35) {
        throw_score = 50;
    }
    else if ((radius > 6.35) && (radius <= 16.00)) {
        throw_score = 25;
    }
    else if (radius > 170.00) {
        throw_score = 0;
    }
    else {
        throw_score = score_calc (x, y, radius);
    }
    printf ("Congrats! you threw %d!", throw_score);
    return 0;
}


int score_calc (double x, double y, double radius) {
    int score = 0;
    int i;
    // 1st quadrant
    if ((y > 0) && (x > 0)) { 
        double array[6][2] = {
            {  0.158384,  6 }, // 0°–9°
            {  0.509525, 13 }, // 9°–27°
            {  1.000000,  4 }, // 27°–45°
            {  1.962611, 18 }, // 45°–63°
            {  6.313752,  1 }, // 63°–81°
            {  INFINITY,      20 }}; // 81°–90° (approaching +∞ at 90°)
        for (i=0;i<6;i++) {
                if (y/x < array[i][0]) {
                    score = array[i][1];
                    break;
                }
        }
    }
    // 2nd quadrant
    if ((y > 0) && (x < 0)){
        double array[6][2] = {
            { -6.313752, 20 }, // 90°–99° (from -∞ at 90° to tan(99°))
            { -1.962611,  5 }, // 99°–117°
            { -1.000000, 12 }, // 117°–135°
            { -0.509525,  9 }, // 135°–153°
            { -0.158384, 14 }, // 153°–171°
            {  0.000000, 11 }}; // 171°–180°
            for (i=0;i<6;i++) {
                if (y/x < array[i][0]) {
                    score = array[i][1];
                    break;
                }
            }
    }
    // 3rd quadrant
    if ((y < 0) && (x < 0)) {
        double array[6][2] = {
            {  0.158384, 11 }, // 180°–189°
            {  0.509525,  8 }, // 189°–207°
            {  1.000000, 16 }, // 207°–225°
            {  1.962611,  7 }, // 225°–243°
            {  6.313752, 19 }, // 243°–261°
            {  INFINITY,       3 }}; // 261°–270° (approaching +∞ at 270°)
            for (i=0;i<6;i++) {
                if (y/x < array[i][0]) {
                    score = array[i][1];
                    break;
                }
            }
    }
    // 4th quadrant
    if ((y < 0) && (x > 0)) {
        double array[6][2] = {
            { -6.313752,  3 }, // 270°–279° (from -∞ at 270° to tan(279°))
            { -1.962611, 17 }, // 279°–297°
            { -1.000000,  2 }, // 297°–315°
            { -0.509525, 15 }, // 315°–333°
            { -0.158384, 10 }, // 333°–351°
            {  0.000000,  6 }}; // 351°–360°
            for (i=0;i<6;i++) {
                if (y/x < array[i][0]) {
                    score = array[i][1];
                    break;
                }
            }
    }
    // calculate dual and triple score
    if (radius > 99.00 && radius < 107.00) {
        score  *= 3;
    }
    if ((radius > 162.00) && (radius < 170.00)) {
        score *= 2;
    }
    return score;
}