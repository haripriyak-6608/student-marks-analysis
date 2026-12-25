# Student Marks Analysis System using Arrays

Mini project for **26GE005 Problem Solving Using C** (Module 1), Department of CSE,
Bannari Amman Institute of Technology. Team number **02**.

## Description
A menu-driven C program that stores the marks of up to 60 students in five subjects
using arrays. It can:

- add a student (with checks for duplicate register numbers and invalid marks)
- display every student's total, average, result and grade
- search a student by register number
- show subject-wise average, highest, lowest and pass count, and the class pass percentage
- print a rank list of the students who passed

Pass mark is 50 in each subject. Grades from the average: O (91+), A+ (81+), A (71+),
B+ (61+), B (56+), C (50+), RA if any subject is failed.
Records are kept in memory only, so they are cleared when the program exits.

## How to compile and run
Requires GCC (MinGW on Windows).

```
gcc -std=c99 -Wall -Wextra marks_analysis.c -o marks
./marks          (Linux / macOS)
marks.exe        (Windows)
```

## Output
![Add student](screenshots/1_add_student.png)
![Display all](screenshots/2_display_all.png)
![Search](screenshots/3_search_student.png)
![Subject analysis](screenshots/4_subject_analysis.png)
![Rank list](screenshots/5_rank_list.png)
![Error handling](screenshots/6_error_handling.png)

## Team members
| Register number | Name |
|---|---|
| 7376261CS202 | Haripriya K |
| 7376261CS207 | Harshidha B |
| 7376261CS220 | Janavarshini S |

Faculty mentor: Sangeetha S N
