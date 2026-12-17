#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stud.h"

static int roll_exists(int roll)
{
    Student *p;
    for (p = head; p; p = p->next) {
        if (p->roll == roll)
            return 1;
    }
    return 0;
}

void stud_add(void)
{
    char again = 'y';

    while (tolower((unsigned char)again) == 'y') {
        Student *node, *p;
        int roll = 1;
        char line[128];
        char *end;
        float percentage;

        node = (Student *)malloc(sizeof(Student));
        if (node == NULL) {
            printf("Memory allocation failed.\n");
            return;
        }

        /* Assign the smallest available positive roll number. */
        while (roll_exists(roll))
            roll++;
        node->roll = roll;

        printf("\nEnter Student Name: ");
        if (fgets(node->name, sizeof(node->name), stdin) == NULL) {
            free(node);
            return;
        }
        node->name[strcspn(node->name, "\n")] = '\0';

        if (node->name[0] == '\0') {
            printf("Name cannot be empty. Record not added.\n");
            free(node);
            return;
        }

        for (;;) {
            printf("Enter Percentage (0 to 100): ");
            if (fgets(line, sizeof(line), stdin) == NULL) {
                free(node);
                return;
            }

            percentage = strtof(line, &end);
            while (isspace((unsigned char)*end))
                end++;

            if (end != line && *end == '\0' &&
                percentage >= 0.0f && percentage <= 100.0f) {
                break;
            }
            printf("Invalid percentage. Enter a value from 0 to 100.\n");
        }

        node->percentage = percentage;
        node->next = NULL;

        if (head == NULL) {
            head = node;
        } else {
            for (p = head; p->next != NULL; p = p->next) {
                /* Move to the last node. */
            }
            p->next = node;
        }

        printf("Record added successfully. Assigned Roll Number: %d\n",
               node->roll);

        for (;;) {
            printf("Do you want to add another record? (y/n): ");
            if (scanf(" %c", &again) != 1) {
                return;
            }
            /* Remove the rest of the input line before the next fgets(). */
            {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {
                    /* Discard remaining characters. */
                }
            }

            again = (char)tolower((unsigned char)again);
            if (again == 'y' || again == 'n')
                break;
            printf("Please enter y or n.\n");
        }
    }
}
