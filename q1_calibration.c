/* Q1: Find the smallest root of ax^2 + bx + c = 0 that lies in [0, 1] */
#include <stdio.h>
#include <math.h>

int main()
{
    int a, b, c;
    double x1, x2, d, answer;
    int found = 0;                      /* 0 = no valid answer yet */

    printf("Enter a, b, c: ");
    scanf("%d %d %d", &a, &b, &c);

    if (a == 0) {
        /* not a quadratic any more: bx + c = 0 */
        if (b == 0) {
            if (c == 0) {               /* 0 = 0, every x works, smallest is 0 */
                answer = 0;
                found = 1;
            }                           /* else c != 0: no solution */
        } else {
            x1 = -(double)c / b;
            if (x1 >= 0 && x1 <= 1) {
                answer = x1;
                found = 1;
            }
        }
    } else {
        d = (double)b * b - 4.0 * a * c;     /* discriminant */
        if (d >= 0) {                        /* d < 0 means no real roots */
            x1 = (-b - sqrt(d)) / (2.0 * a);
            x2 = (-b + sqrt(d)) / (2.0 * a);

            /* check each root: it must be between 0 and 1 */
            if (x1 >= 0 && x1 <= 1) {
                answer = x1;
                found = 1;
            }
            if (x2 >= 0 && x2 <= 1) {
                if (found == 0 || x2 < answer) {
                    answer = x2;
                    found = 1;
                }
            }
        }
    }

    if (found == 1)
        printf("Calibration factor = %.4f\n", answer);
    else
        printf("No valid factor (-1)\n");

    return 0;
}
