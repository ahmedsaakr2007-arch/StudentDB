# StudentDB

Student records for one class: add a student with their grades, list the class as a table, search by id, remove a student. Written as a small C++17 exercise in structures, sorting and formatted output.

## Build and run

```
g++ -std=c++17 -O2 -o studentdb studentdb.cpp
./studentdb help
```

Single source file, no dependencies.

## Commands

| Command | Arguments | What it does |
|---|---|---|
| `add` | `<id> <name> <grades>` | Adds a student; grades comma separated, for example `90,85,95`. A duplicate id is refused |
| `list` | - | The class as an aligned table: id, name, grades, GPA, then the class average |
| `search` | `<id>` | One student with grades and GPA |
| `remove` | `<id>` | Removes a student |
| `help` | - | The command list |

## Worked example

Real output of the build above, run in an empty folder:

```
$ ./studentdb add 1001 "Ahmed Sakr" 90,85,95
Added [1001] Ahmed Sakr
$ ./studentdb add 1002 "Mona Ali" 78,88,84
Added [1002] Mona Ali
$ ./studentdb add 1001 "Duplicate Id" 50
Refused: id 1001 already exists
$ ./studentdb list
ID    Name                Grades           GPA
--------------------------------------------------
1001  Ahmed Sakr          90 85 95       90.00
1002  Mona Ali            78 88 84       83.33
--------------------------------------------------
Students: 2   Class average: 86.67
$ ./studentdb search 1002
[1002] Mona Ali  grades: 78 88 84  GPA: 83.33
$ ./studentdb remove 1001
Removed [1001]
```

## Data

Saved to `studentdb.db` next to the program, one line per student: id, name, grades. Delete the file to start clean.

## What it does not do

No terms or semesters, no weighted categories, no import or export beyond the plain file, and one class per file.

## Author

Ahmed Sakr - [GitHub](https://github.com/ahmedsaakr2007-arch) - [LinkedIn](https://www.linkedin.com/in/ahmed-sakr-b8b1473a2)
