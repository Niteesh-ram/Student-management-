#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "stud.h"

Student *head = NULL;

static int compare_name(const char *a, const char *b)
{
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++; b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

void stud_sort(void)
{
    char choice;
    Student *i, *j;
    int swap;
    int temp_roll;
    float temp_percentage;
    char temp_name[NAME_LEN];

    if (!head || !head->next) {
        printf("Not enough records to sort.\n");
        return;
    }

    printf("\nN/n : Sort by Name\nP/p : Sort by Percentage\n");
    printf("Enter Your Choice: ");
    if (scanf(" %c", &choice) != 1) return;
    while (getchar() != '\n') { }

    if (tolower((unsigned char)choice) != 'n' &&
        tolower((unsigned char)choice) != 'p') {
        printf("Invalid choice.\n");
        return;
    }

    /* Bubble sort the record data; node links remain unchanged. */
    for (i = head; i; i = i->next) {
        for (j = i->next; j; j = j->next) {
            if (tolower((unsigned char)choice) == 'n')
                swap = compare_name(i->name, j->name) > 0;
            else
                swap = i->percentage > j->percentage;

            if (swap) {
                temp_roll = i->roll;
                i->roll = j->roll;
                j->roll = temp_roll;

                temp_percentage = i->percentage;
                i->percentage = j->percentage;
                j->percentage = temp_percentage;

                strcpy(temp_name, i->name);
                strcpy(i->name, j->name);
                strcpy(j->name, temp_name);
            }
        }
    }

    printf("Records sorted successfully.\n");
    stud_show();
}
