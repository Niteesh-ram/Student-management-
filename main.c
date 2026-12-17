#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "stud.h"

static void clear_input(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

int main(void)
{
    char choice;

    stud_load();

    for (;;) {
       /* printf("\n+--------------------------------+\n");
        printf("|**** STUDENT RECORD MENU ****\n");
	printf("+---------------------------------------------+\n");
printf("|  Name : Niteesh ram.V   Vector_Id:v26ce3v2 |\n");
printf("+---------------------------------------------+\n");
        printf("A/a : Add New Record\n");
        printf("D/d : Delete a Record\n");
        printf("S/s : Show the List\n");
        printf("M/m : Modify a Record\n");
        printf("V/v : Save\n");
        printf("T/t : Sort the List\n");
        printf("E/e : Exit\n");
        printf("Enter Your Choice: ");*/
printf("\n+--------------------------------+\n");
printf("|  **** STUDENT RECORD MENU **** |\n");
printf("+--------------------------------+\n");
printf("|Name:Niteesh.V Vect_Id:v26ce3v2 |\n");
printf("+--------------------------------+\n");
printf("|  A/a : Add New Record          |\n");
printf("|  D/d : Delete a Record         |\n");
printf("|  S/s : Show the List           |\n");
printf("|  M/m : Modify a Record         |\n");
printf("|  V/v : Save                    |\n");
printf("|  T/t : Sort the List           |\n");
printf("|  E/e : Exit                    |\n");
printf("+--------------------------------+\n");
printf("Enter Your Choice: ");

        if (scanf(" %c", &choice) != 1)
            break;
        clear_input();

        switch (tolower((unsigned char)choice)) {
            case 'a': stud_add(); break;
            case 'd': stud_del(); break;
            case 's': stud_show(); break;
            case 'm': stud_mod(); break;
            case 'v': stud_save(); break;
            case 't': stud_sort(); break;
            case 'e': {
                char exit_choice;
                printf("\nS/s : Save and Exit\n");
                printf("E/e : Exit Without Saving\n");
                printf("Enter Your Choice: ");
                if (scanf(" %c", &exit_choice) != 1) {
                    stud_free();
                    return 0;
                }
                clear_input();
                if (tolower((unsigned char)exit_choice) == 's')
                    stud_save();
                else if (tolower((unsigned char)exit_choice) != 'e') {
                    printf("Invalid choice. Returning to main menu.\n");
                    break;
                }
                stud_free();
                printf("Program closed.\n");
                return 0;
            }
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    stud_free();
    return 0;
}
