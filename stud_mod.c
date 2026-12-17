#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stud.h"

static int name_matches(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

static void show_match(Student *p)
{
    printf("Roll: %d | Name: %s | Percentage: %.2f\n",
           p->roll, p->name, p->percentage);
}

void stud_mod(void)
{
    char search_choice, field_choice, name[NAME_LEN], line[128], *end;
    int roll, found = 0;
    float percentage, value;
    Student *p, *selected = NULL;

    if (!head) {
        printf("No records to modify.\n");
        return;
    }

    printf("\nSearch Record:\n");
    printf("R/r : Roll Number\nN/n : Name\nP/p : Percentage\n");
    printf("Enter Your Choice: ");
    if (scanf(" %c", &search_choice) != 1) return;
    while (getchar() != '\n') { }

    if (tolower((unsigned char)search_choice) == 'r') {
        printf("Enter Roll Number: ");
        if (scanf("%d", &roll) != 1) {
            printf("Invalid roll number.\n");
            while (getchar() != '\n') { }
            return;
        }
        while (getchar() != '\n') { }
        for (p = head; p; p = p->next)
            if (p->roll == roll) { selected = p; break; }
    } else if (tolower((unsigned char)search_choice) == 'n') {
        printf("Enter Student Name: ");
        if (!fgets(name, sizeof(name), stdin)) return;
        name[strcspn(name, "\n")] = '\0';
        for (p = head; p; p = p->next) {
            if (name_matches(p->name, name)) {
                show_match(p);
                found = 1;
            }
        }
        if (!found) {
            printf("No matching record found.\n");
            return;
        }
        printf("Enter Roll Number to modify: ");
        if (scanf("%d", &roll) != 1) {
            printf("Invalid roll number.\n");
            while (getchar() != '\n') { }
            return;
        }
        while (getchar() != '\n') { }
        for (p = head; p; p = p->next)
            if (p->roll == roll && name_matches(p->name, name)) {
                selected = p; break;
            }
    } else if (tolower((unsigned char)search_choice) == 'p') {
        printf("Enter Percentage to search: ");
        if (!fgets(line, sizeof(line), stdin)) return;
        value = strtof(line, &end);
        if (end == line) {
            printf("Invalid percentage.\n");
            return;
        }
        for (p = head; p; p = p->next) {
            if (p->percentage == value) {
                show_match(p);
                found = 1;
            }
        }
        if (!found) {
            printf("No matching record found.\n");
            return;
        }
        printf("Enter Roll Number to modify: ");
        if (scanf("%d", &roll) != 1) {
            printf("Invalid roll number.\n");
            while (getchar() != '\n') { }
            return;
        }
        while (getchar() != '\n') { }
        for (p = head; p; p = p->next)
            if (p->roll == roll && p->percentage == value) {
                selected = p; break;
            }
    } else {
        printf("Invalid choice.\n");
        return;
    }

    if (!selected) {
        printf("Record not found for the selected search.\n");
        return;
    }

    printf("\nN/n : Modify Name\nP/p : Modify Percentage\n");
    printf("Enter Your Choice: ");
    if (scanf(" %c", &field_choice) != 1) return;
    while (getchar() != '\n') { }

    if (tolower((unsigned char)field_choice) == 'n') {
        printf("Enter New Name: ");
        if (!fgets(selected->name, sizeof(selected->name), stdin)) return;
        selected->name[strcspn(selected->name, "\n")] = '\0';
        if (selected->name[0] == '\0') {
            printf("Name cannot be empty; modification cancelled.\n");
            return;
        }
        printf("Name updated successfully.\n");
    } else if (tolower((unsigned char)field_choice) == 'p') {
        for (;;) {
            printf("Enter New Percentage (0 to 100): ");
            if (!fgets(line, sizeof(line), stdin)) return;
            percentage = strtof(line, &end);
            while (isspace((unsigned char)*end)) end++;
            if (end != line && *end == '\0' &&
                percentage >= 0.0f && percentage <= 100.0f)
                break;
            printf("Invalid percentage.\n");
        }
        selected->percentage = percentage;
        printf("Percentage updated successfully.\n");
    } else {
        printf("Invalid choice.\n");
    }
}
