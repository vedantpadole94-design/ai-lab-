# Practical 12: Technical Symposium Planning using Partial Order Planning

## 1. Practical Number
Practical 12

## 2. Practical Title
University Technical Symposium using Partial Order Planning

## 3. Problem Statement
A university is organizing a technical symposium. Tasks include venue booking, speaker confirmation, invitation distribution, equipment installation, and final event preparation. Implement Partial Order Planning to generate an execution plan.

## 4. Objective
To model symposium tasks with causal links and ordering constraints, and produce a valid execution plan using Partial Order Planning (POP).

## 5. Algorithm Used
**Partial Order Planning (POP)** with Topological Linearization

## 6. Simple Explanation
POP avoids committing to unnecessary sequential constraints. Tasks like `Book_Venue` and `Confirm_Speakers` remain unordered relative to each other (parallelizable), while dependent tasks like `Distribute_Invitations` receive explicit `A < B` ordering constraints.

## 7. How the Program Works
1. Initializes `Start < Finish` and open goal preconditions.
2. Satisfies open preconditions with operators, adding causal links and ordering edges.
3. Topologically sorts the partial order graph to output a valid execution sequence.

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
VALID EXECUTION PLAN
----------------------------------------
  1. Book_Venue
  2. Confirm_Speakers
  3. Distribute_Invitations
  4. Install_Equipment
  5. Final_Event_Preparation
```

## 11. Conclusion
Partial Order Planning cleanly separates true causal dependencies from independent parallel tasks.
