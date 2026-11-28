/* Q4: Read meter IDs safely (spaces and hyphens allowed), compare them
   exactly, and build a bill reference that fits in 32 bytes. */
#include <stdio.h>
#include <string.h>

int main()
{
    char id1[32], id2[32], ref[32];
    int len;

    printf("Enter meter ID 1: ");
    fgets(id1, 32, stdin);               /* reads a whole line, even with spaces */
    printf("Enter meter ID 2: ");
    fgets(id2, 32, stdin);

    /* remove the '\n' that fgets keeps at the end */
    id1[strcspn(id1, "\n")] = '\0';
    id2[strcspn(id2, "\n")] = '\0';

    /* empty-line policy: an empty ID is rejected */
    if (strlen(id1) == 0 || strlen(id2) == 0) {
        printf("Error: empty ID is not allowed\n");
        return 1;
    }

    /* strcmp compares the WHOLE string, so it is the correct equality test.
       (strncmp would match equal prefixes, strstr would match substrings.) */
    if (strcmp(id1, id2) == 0)
        printf("IDs are the same\n");
    else
        printf("IDs are different\n");

    /* bill reference = "BILL-" + id1; total must fit in 31 chars + '\0'.
       We reject instead of cutting, so the last character (check digit)
       is never lost. */
    len = strlen("BILL-") + strlen(id1);
    if (len > 31) {
        printf("Error: bill reference too long\n");
    } else {
        strcpy(ref, "BILL-");
        strcat(ref, id1);
        printf("Bill reference: %s\n", ref);
        printf("Check digit: %c\n", id1[strlen(id1) - 1]);
    }
    return 0;
}
