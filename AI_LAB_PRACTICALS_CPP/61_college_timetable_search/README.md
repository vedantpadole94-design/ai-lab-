# Practical 61: College Timetable Generator using Search Algorithm

## 1. Practical Number
Practical 61

## 2. Practical Title
College Timetable Generator using Search Algorithm

## 3. Problem Statement
A department must schedule five courses (`AI` [Faculty A, Group 1], `CN` [Faculty B, Group 1], `DBMS` [Faculty A, Group 2], `OS` [Faculty C, Group 2], `ML` [Faculty B, Group 3]) across four available time slots and three classrooms. The same faculty member or student group cannot attend two courses simultaneously. Implement a search algorithm to generate a valid timetable.

## 4. Objective
To generate a valid college timetable using **Breadth-First Search (BFS)** over partial schedule states.

## 5. Algorithm Used
**Breadth-First Search (State-Space Search)**

## 6. Simple Explanation
Each search state assigns `(slot, classroom)` to the first `k` courses. Starting from an empty schedule, BFS expands valid partial schedules level by level using a `queue` until all 5 courses are scheduled without clashes.

## 7. How the Program Works
1. Stores the 5 courses with their faculty and student group.
2. Uses a `queue<SearchState>` to explore valid `(slot, room)` additions.
3. Prints the generated timetable and number of search states explored.

## 8. Compilation Command
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program
```

## 9. Execution Command
```bash
./program
```

## 10. Sample Output
```text
Course  Faculty     Group       Slot      Classroom
-----------------------------------------------------
AI      Faculty A   Group 1     Slot 1    Room 101
CN      Faculty B   Group 1     Slot 2    Room 101
...
```

## 11. Conclusion
State-space BFS finds a valid college timetable meeting all faculty, student group, and classroom constraints.
