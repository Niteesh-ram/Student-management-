STUDENT RECORD MANAGEMENT SYSTEM (C)

Files:
  main.c, stud.h, stud_add.c, stud_del.c, stud_show.c,
  stud_mod.c, stud_save.c, stud_sort.c

Compile (GCC):
  gcc -std=c11 -Wall -Wextra -pedantic main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c stud_sort.c -o student

Run:
  ./student          (Linux/macOS)
  student.exe        (Windows)

The program reads/writes student.dat in the current working directory.
The file is created when you choose Save or Save and Exit.
