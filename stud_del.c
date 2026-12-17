#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stud.h"

static int same_name(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

static void delete_roll(int roll)
{
    Student *p = head, *prev = NULL;

    while (p && p->roll != roll) {
        prev = p;
        p = p->next;
    }
    if (!p) {
        printf("Roll number %d not found.\n", roll);
        return;
    }
    if (prev) prev->next = p->next;
    else head = p->next;

    free(p);
    printf("Record deleted successfully.\n");
}

void stud_del(void)
{
    char choice, name[NAME_LEN];
    int roll, found = 0;
    Student *p;

    if (!head) {
        printf("No records to delete.\n");
        return;
    }

    printf("\nR/r : Delete using Roll Number\n");
    printf("N/n : Delete using Name\n");
    printf("Enter Your Choice: ");
    if (scanf(" %c", &choice) != 1) return;
    while (getchar() != '\n') { }

    if (tolower((unsigned char)choice) == 'r') {
        printf("Enter Roll Number: ");
        if (scanf("%d", &roll) != 1) {
            printf("Invalid roll number.\n");
            while (getchar() != '\n') { }
            return;
        }
        while (getchar() != '\n') { }
        delete_roll(roll);
    } else if (tolower((unsigned char)choice) == 'n') {
        printf("Enter Student Name: ");
        if (!fgets(name, sizeof(name), stdin)) return;
        name[strcspn(name, "\n")] = '\0';

        for (p = head; p; p = p->next) {
            if (same_name(p->name, name)) {
                printf("Roll: %d | Name: %s | Percentage: %.2f\n",
                       p->roll, p->name, p->percentage);
                found = 1;
            }
        }
        if (!found) {
            printf("No matching student name found.\n");
            return;
        }
        printf("Enter the Roll Number to delete: ");
        if (scanf("%d", &roll) != 1) {
            printf("Invalid roll number.\n");
            while (getchar() != '\n') { }
            return;
        }
        while (getchar() != '\n') { }
        delete_roll(roll);
    } else {
        printf("Invalid choice.\n");
    }
}
