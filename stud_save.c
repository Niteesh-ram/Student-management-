#include <stdio.h>
#include <stdlib.h>
#include "stud.h"

void stud_save(void)
{
    FILE *fp = fopen("student.dat", "wb");
    Student *p;

    if (!fp) {
        perror("Unable to open student.dat for saving");
        return;
    }

    for (p = head; p; p = p->next) {
        /* Save only the data fields, not the in-memory next pointer. */
        if (fwrite(&p->roll, sizeof(p->roll), 1, fp) != 1 ||
            fwrite(p->name, sizeof(p->name), 1, fp) != 1 ||
            fwrite(&p->percentage, sizeof(p->percentage), 1, fp) != 1) {
            printf("Error while writing student records.\n");
            fclose(fp);
            return;
        }
    }

    fclose(fp);
    printf("Records saved successfully to student.dat.\n");
}

void stud_load(void)
{
    FILE *fp = fopen("student.dat", "rb");
    Student temp, *node, *tail = NULL;

    if (!fp) return; /* First run: file may not exist yet. */

    while (fread(&temp.roll, sizeof(temp.roll), 1, fp) == 1) {
        if (fread(temp.name, sizeof(temp.name), 1, fp) != 1 ||
            fread(&temp.percentage, sizeof(temp.percentage), 1, fp) != 1) {
            printf("Warning: incomplete record found in student.dat.\n");
            break;
        }

        temp.name[NAME_LEN - 1] = '\0';
        if (temp.roll <= 0 || temp.percentage < 0.0f ||
            temp.percentage > 100.0f)
            continue;

        node = (Student *)malloc(sizeof(Student));
        if (!node) {
            printf("Memory allocation failed while loading records.\n");
            break;
        }
        node->roll = temp.roll;
        node->percentage = temp.percentage;
        snprintf(node->name, sizeof(node->name), "%s", temp.name);
        node->next = NULL;

        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }

    fclose(fp);
}

void stud_free(void)
{
    Student *p = head;
    while (p) {
        Student *next = p->next;
        free(p);
        p = next;
    }
    head = NULL;
}
