# Practical 09: Warehouse Robot Planning using Goal Stack Planning

## 1. Practical Number
Practical 09

## 2. Practical Title
Automated Warehouse Robot using Goal Stack Planning

## 3. Problem Statement
An automated warehouse robot must collect a package from Storage Area A, move it to the loading area, and place it on a delivery vehicle. Develop an AI planning system using Goal Stack Planning.

## 4. Objective
To generate a valid sequence of warehouse robot actions using STRIPS preconditions, add/delete effects, and a goal stack.

## 5. Algorithm Used
**Goal Stack Planning**

## 6. Simple Explanation
Goal Stack Planning pushes the goal predicates onto a stack. Whenever a predicate is unsatisfied, it pushes an operator that achieves it along with the operator's preconditions. When an operator's preconditions are satisfied in the current state, it executes and updates the world state.

## 7. How the Program Works
1. Defines 4 STRIPS actions (`Move`, `Pick_Up`, `Move`, `Place_On_Vehicle`).
2. Maintains world predicates in `set<string>` and planning stack in `stack<StackItem>`.
3. Prints the step-by-step stack trace and final action sequence.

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
FINAL ACTION SEQUENCE
----------------------------------------
  1. Move(Dock, Storage_A)
  2. Pick_Up(Package, Storage_A)
  3. Move(Storage_A, Loading_Area)
  4. Place_On_Vehicle(Package, Loading_Area)
```

## 11. Conclusion
Goal Stack Planning resolves preconditions backward to generate a valid robot execution plan.
