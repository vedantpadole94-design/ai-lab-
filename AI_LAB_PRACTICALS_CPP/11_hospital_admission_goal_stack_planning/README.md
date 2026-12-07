# Practical 11: Hospital Patient Admission using Goal Stack Planning

## 1. Practical Number
Practical 11

## 2. Practical Title
Hospital Patient Admission Planning using Goal Stack Planning

## 3. Problem Statement
A hospital needs to plan the admission of a patient. The patient must undergo registration, medical examination, bed allocation, and admission confirmation. Design and implement a planning system using Goal Stack Planning to generate a valid sequence of activities.

## 4. Objective
To determine the exact precondition-respecting sequence of hospital admission activities.

## 5. Algorithm Used
**Goal Stack Planning**

## 6. Simple Explanation
Registration is a prerequisite for medical examination; both are prerequisites for bed allocation; and all three are required for admission confirmation. Goal Stack Planning enforces this dependency chain automatically.

## 7. How the Program Works
1. Defines the 4 admission operators with preconditions and effects.
2. Uses a goal stack to expand subgoals and execute ready actions.
3. Outputs the valid sequential admission workflow.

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
VALID PATIENT ADMISSION SEQUENCE
----------------------------------------
  1. Patient_Registration()
  2. Medical_Examination()
  3. Bed_Allocation()
  4. Admission_Confirmation()
```

## 11. Conclusion
Goal Stack Planning reliably produces a valid patient admission plan satisfying all clinical prerequisites.
