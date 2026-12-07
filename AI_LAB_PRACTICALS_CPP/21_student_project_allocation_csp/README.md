# Practical 21: Student Project Group Allocation using CSP

## 1. Practical Number
Practical 21

## 2. Practical Title
CSP-Based Student Project Allocation System

## 3. Problem Statement
A university needs to form student project groups based on students' skills and project requirements. Each project requires specific skills, and students can participate in only one project. Define projects as variables, eligible student groups as domains, and generate a valid allocation.

## 4. Objective
To assign disjoint student teams to projects such that every project receives all required skills.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
Eligible 2-student pairs covering each project's required skills form that project's domain. Backtracking assigns pairs sequentially while marking assigned students as unavailable for other projects.

## 7. How the Program Works
1. Pre-computes eligible student pairs per project.
2. Runs recursive backtracking with a `usedStudent` boolean array.
3. Prints the verified team assignments.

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
--- ALLOCATED PROJECT GROUPS ---
  Project_1_AI_Chatbot -> (S1_Aarav, S2_Bhavna)
  Project_2_ECommerce -> (S3_Chetan, S6_Farah)
  ...
```

## 11. Conclusion
Domain filtering plus CSP backtracking cleanly forms skill-complete, non-overlapping project groups.
