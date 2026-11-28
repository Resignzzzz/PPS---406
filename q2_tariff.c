/* Q2: Slab tariff + fixed fee + 10% concession for many readings */
#include <stdio.h>

int main()
{
    int n, i, reading, eligible;
    int accepted = 0, rejected = 0;     /* counters */
    double energy, bill, total = 0;

    printf("How many records? ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++) {
        printf("Record %d - enter reading and eligible (1=yes, 0=no): ", i);
        scanf("%d %d", &reading, &eligible);

        /* Step 1: reject a negative reading BEFORE any calculation */
        if (reading < 0) {
            printf("  Rejected: negative reading\n");
            rejected++;
            continue;                   /* skip to next record */
        }

        /* Step 2: progressive (slab) energy charge */
        if (reading <= 100)
            energy = reading * 3;
        else if (reading <= 200)
            energy = 100 * 3 + (reading - 100) * 5;
        else
            energy = 100 * 3 + 100 * 5 + (reading - 200) * 7;

        /* Step 3: 10% discount on energy only, if eligible */
        if (eligible == 1)
            energy = energy * 0.90;

        /* Step 4: add fixed fee of 50 */
        bill = energy + 50;

        printf("  Bill = %.2f\n", bill);
        total = total + bill;           /* only valid records reach here */
        accepted++;
    }

    printf("Accepted = %d, Rejected = %d, Total = %.2f\n",
           accepted, rejected, total);
    return 0;
}
