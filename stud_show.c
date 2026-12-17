/*#include <stdio.h>
#include "stud.h"

void stud_show(void)
{
    Student *p;

    if (!head) {
        printf("\nNo student records found.\n");
        return;
    }

  //  printf("\n------------------------------------------------------\n");
    printf("\n+------------+--------------------------------+------------+\n");
   // printf("%-10s %-30s %s\n", "Roll No", "Name", "Percentage");
   // printf("------------------------------------------------------\n");
    printf("| %-10s | %-30s | %-10s |\n", "Roll No", "Name", "Percentage");
    printf("+------------+--------------------------------+------------+\n");
    for (p = head; p; p = p->next)
   //     printf("%-10d %-30s %.2f\n", p->roll, p->name, p->percentage);
   // printf("------------------------------------------------------\n");
    printf("| %-10d | %-30s | %-10.2f |\n", p->roll, p->name,p->percentage);
    printf("+------------+--------------------------------+------------+\n");
}*/
#include <stdio.h>
#include "stud.h"

void stud_show(void)
{
    Student *p;

    if (!head) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n+------------+--------------------------------+------------+\n");
    printf("|  Roll No   | Name                           | Percentage |\n");
    printf("+------------+--------------------------------+------------+\n");

    for (p = head; p; p = p->next) {
        printf("|   %3d      | %-30s |  %6.2f    |\n", p->roll, p->name, p->percentage);
        printf("+------------+--------------------------------+------------+\n");
    }
}
