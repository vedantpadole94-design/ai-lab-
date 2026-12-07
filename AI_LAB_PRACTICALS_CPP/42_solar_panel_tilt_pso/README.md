# Practical 42: Solar Panel Tilt Angle Optimization using PSO

## 1. Practical Number
Practical 42

## 2. Practical Title
PSO-Based Solar Panel Tilt Angle Optimization

## 3. Problem Statement
A solar power plant wants to maximize electricity generation by selecting suitable tilt angles for its solar panels under specified sunlight conditions, respecting minimum and maximum tilt constraints. Compare energy generation at initial and optimized angles.

## 4. Objective
To determine the optimal panel tilt angle in `[0°, 90°]` maximizing daily solar energy using PSO.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)**

## 6. Simple Explanation
Each particle represents a candidate tilt angle `theta` in `[0°, 90°]`. The fitness function computes cumulative hourly solar irradiance across daylight hours (6 AM to 6 PM) using solar geometry (`latitude = 23.5°`, `declination = 10°`).

## 7. How the Program Works
1. Evaluates a flat `0°` baseline tilt angle.
2. Runs 20 particles for 40 PSO iterations updating `pBest` and `gBest`.
3. Compares initial vs optimized solar energy output.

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
Initial Tilt (0.00 deg)   : 6.3229 kWh/m^2/day
Optimized Tilt (13.50 deg): 6.5015 kWh/m^2/day (+2.83% gain)
```

## 11. Conclusion
PSO quickly locates the solar tilt angle aligned with sun elevation to maximize daily energy harvest.
