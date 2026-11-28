/* Q3: Rank customers by positive usage (current - previous) using arrays.
   Duplicate policy : the FIRST record of an ID is kept, later ones are rejected.
   Tie policy       : equal usage -> the customer who came first is ranked first. */
#include <stdio.h>

int main()
{
    int id[40], prev[40], curr[40], usage[40], valid[40];
    int order[40];                       /* holds record numbers in ranked order */
    int n, i, j, count = 0, temp;

    printf("How many customers (max 40)? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Customer %d - enter id, previous, current: ", i + 1);
        scanf("%d %d %d", &id[i], &prev[i], &curr[i]);

        usage[i] = curr[i] - prev[i];
        valid[i] = 1;                    /* assume valid */

        if (usage[i] < 0)                /* negative usage is invalid */
            valid[i] = 0;

        for (j = 0; j < i; j++)          /* duplicate id check */
            if (valid[j] == 1 && id[j] == id[i])
                valid[i] = 0;

        /* zero usage is valid but not "positive", so it is not ranked */
        if (valid[i] == 1 && usage[i] > 0) {
            order[count] = i;
            count++;
        }
    }

    if (count == 0) {
        printf("No valid positive usage to rank.\n");
        return 0;
    }

    /* bubble sort on 'order' (highest usage first).
       We swap record numbers, NOT the data, so id/prev/curr stay aligned.
       Swapping only when strictly smaller keeps tied records in input order. */
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (usage[order[j]] < usage[order[j + 1]]) {
                temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    printf("\nRank  ID   Usage\n");
    for (i = 0; i < count; i++)
        printf("%3d  %4d  %5d\n", i + 1, id[order[i]], usage[order[i]]);

    printf("\nRejected records: ");
    for (i = 0; i < n; i++)
        if (valid[i] == 0)
            printf("#%d(id %d) ", i + 1, id[i]);
    printf("\n");
    return 0;
}
