# Practical 10: Smart Home Assistant using Goal Stack Planning

## 1. Practical Number
Practical 10

## 2. Practical Title
Smart Home Assistant Preparation using Goal Stack Planning

## 3. Problem Statement
A smart home assistant must prepare a house for a resident's arrival: lights ON, air conditioning ON, main door unlocked, and curtains opened. Design and implement a planning system using Goal Stack Planning.

## 4. Objective
To order smart home device actions using preconditions and effects via Goal Stack Planning.

## 5. Algorithm Used
**Goal Stack Planning**

## 6. Simple Explanation
Power must be enabled before lights, AC, or motorized curtains operate, and the door alarm must be disarmed before unlocking the main door. Goal Stack Planning resolves these prerequisites automatically.

## 7. How the Program Works
1. Defines initial standby predicates and 4 arrival goals.
2. Resolves unsatisfied goals backward on a stack and executes actions forward.
3. Prints the complete valid sequence of actions.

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
SMART HOME ACTION PLAN
----------------------------------------
  1. Enable_Main_Power()
  2. Switch_On_Lights()
  3. Switch_On_AC()
  4. Disarm_Door_Alarm()
  5. Unlock_Main_Door()
  6. Open_Curtains()
```

## 11. Conclusion
Goal Stack Planning cleanly generates a safe, precondition-verified smart home preparation plan.
