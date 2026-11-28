/* Q5: Separate functions; results come back through pointer (output)
   parameters. The account total changes ONLY if everything succeeds. */
#include <stdio.h>

/* Function prototypes. Each returns 0 for success, non-zero for failure. */
int get_usage(int prev, int curr, int *usage);
int get_tariff(int usage, double *energy);
int apply_concession(double energy, int eligible, double *final_bill);

/* Main controller: calls the three functions in order */
int process_reading(int prev, int curr, int eligible,
                    double *total, double *charge, char *reason)
{
    int usage;
    double energy, bill;                 /* temporary local results */

    if (get_usage(prev, curr, &usage) != 0) {
        *reason = 'N';                   /* N = negative usage */
        return 1;                        /* total NOT touched */
    }
    get_tariff(usage, &energy);          /* intermediate result computed */

    if (apply_concession(energy, eligible, &bill) != 0) {
        *reason = 'F';                   /* F = bad eligibility flag */
        return 1;                        /* fails AFTER energy computed,
                                            but total is still NOT touched */
    }

    /* everything succeeded: now it is safe to update caller's variables */
    *charge = bill;
    *total = *total + bill;
    *reason = '-';                       /* - = no error */
    return 0;
}

int get_usage(int prev, int curr, int *usage)
{
    if (prev < 0 || curr < prev)
        return 1;                        /* invalid */
    *usage = curr - prev;
    return 0;
}

int get_tariff(int usage, double *energy)
{
    if (usage <= 100)
        *energy = usage * 3;
    else if (usage <= 200)
        *energy = 300 + (usage - 100) * 5;
    else
        *energy = 800 + (usage - 200) * 7;
    return 0;
}

int apply_concession(double energy, int eligible, double *final_bill)
{
    if (eligible != 0 && eligible != 1)
        return 1;                        /* invalid flag */
    if (eligible == 1)
        energy = energy * 0.90;
    *final_bill = energy + 50;
    return 0;
}

int main()
{
    double total = 0, charge = 0;
    char reason;
    int status;

    /* Test 1: valid reading */
    status = process_reading(0, 150, 1, &total, &charge, &reason);
    printf("Test 1: status=%d charge=%.2f total=%.2f reason=%c\n",
           status, charge, total, reason);

    /* Test 2: fails after energy is computed (bad flag 7) */
    status = process_reading(0, 250, 7, &total, &charge, &reason);
    printf("Test 2: status=%d charge=%.2f total=%.2f reason=%c\n",
           status, charge, total, reason);

    /* Test 3: call again after the failure - state is still consistent */
    status = process_reading(150, 300, 0, &total, &charge, &reason);
    printf("Test 3: status=%d charge=%.2f total=%.2f reason=%c\n",
           status, charge, total, reason);
    return 0;
}
