# Student Manager

A console-based student management system in C++17. It manages student records in memory (add, view, search, update marks, delete, class statistics). Saving to a file is the second milestone and is not done yet.

## Build and run

```
g++ -std=c++17 -Wall -Wextra -O2 *.cpp -o student_manager
./student_manager
```

## Files

| File | Purpose |
|---|---|
| `student.hpp` | `Student` struct and the range constants `MIN_ID`, `MAX_ID`, `MIN_MARK`, `MAX_MARK` |
| `input_utils.hpp/.cpp` | Validated input helpers |
| `student_manager.hpp/.cpp` | Menu and the six student operations |
| `file_storage.hpp/.cpp` | Save/load (milestone 2) |
| `main.cpp` | Load, menu loop, exit |

**student.hpp**
- `Student` (struct): `id`, `firstName`, `surname`, `age`, `subjects`, `marks`
- `MIN_ID`, `MAX_ID`, `MIN_MARK`, `MAX_MARK`: valid ranges for input

**input_utils.hpp / .cpp**
- `readNumber<T>`: asks until the user enters a number in range (works for `int` and `double`)
- `readLine`: asks until the user enters non-empty text, with spaces trimmed
- `readYesNo`: asks until the user enters y or n
- `handleClosedInput`: exits cleanly when the input ends (Ctrl+D)

**student_manager.hpp / .cpp**
- `findStudentIndex`: position of a student by ID, or -1
- `calculateAverage`, `displayStudent`, `displayMenu`
- `addStudent`, `viewAllStudents`, `searchStudent`
- `updateStudentMarks`, `deleteStudent`, `showClassStatistics`

**file_storage.hpp / .cpp**
- `saveStudents`, `loadStudents`: stubs for milestone 2

**main.cpp**: owns the `students` vector and runs the menu loop

## Acceptance checklist

- [X] Add multiple students
- [X] Duplicate IDs rejected
- [X] View all students
- [X] Search for a student
- [X] Update marks
- [X] Delete students
- [X] Class statistics correct
- [X] Empty records handled
- [X] Invalid menu input handled
- [X] Program stays running after each operation
- [ ] Data saved to a file
- [ ] Data loaded on startup
- [ ] Updates and deletions persist after restart
- [X] Program exits cleanly

## Build order

Compile, run and try to break the program after each step before moving on.

- [X] 1. Input helpers: `readNumber`, `readLine`, `readYesNo`
- [X] 2. Menu loop in `main` with `displayMenu` and Exit only
      → test: invalid menu input, clean exit
- [X] 3. `calculateAverage` and `displayStudent`
- [X] 4. `addStudent`
- [X] 5. `viewAllStudents`
      → test: add several students, view them, view with none added
- [X] 6. `findStudentIndex`, then add the duplicate ID check to `addStudent`
      → test: duplicate IDs rejected
- [X] 7. `searchStudent`
- [X] 8. `updateStudentMarks`
- [X] 9. `deleteStudent`
      → test: each one with an existing ID, a missing ID and an empty list
- [X] 10. `showClassStatistics`
      → test: several students, one student, no students
- [ ] 11. `saveStudents` and `loadStudents`
- [ ] 12. Decide in `main` when to load and when to save
      → test: add, update and delete, then restart and check everything persisted

## Known limitations

- Typing `5abc` where a number is expected is read as `5`; the rest of the line is ignored.
- Each student has their own list of subjects (1 to 100), so averages compared across the class can come from different numbers of subjects.
- Records are not saved between runs yet (milestone 2). Ending the input with Ctrl+D exits immediately, so revisit that once saving exists.
