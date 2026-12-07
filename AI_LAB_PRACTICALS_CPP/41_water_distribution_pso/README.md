# Practical 41: Municipal Water Distribution Optimization using PSO

## 1. Practical Number
Practical 41

## 2. Practical Title
PSO-Based Water Distribution Pumping Energy Optimization

## 3. Problem Statement
A municipality supplies water to five residential areas through pipelines and pumps. Each area has a water demand and pumping water incurs energy costs. Develop a PSO-based optimization system to minimize total pumping energy while satisfying pipeline capacities and minimum water demands.

## 4. Objective
To optimize pipeline flow allocations to 5 residential zones at minimum pumping energy using PSO.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)**

## 6. Simple Explanation
Each particle encodes 10 pipeline flow rates (primary and secondary pipelines for each of the 5 areas). PSO bounds flows within pipeline capacities and minimizes total pumping energy while penalizing any unmet residential demand.

## 7. How the Program Works
1. Defines 5 area demands, 10 pipeline capacities, and per-kL pumping energy costs.
2. Runs 35 particles for 100 PSO iterations.
3. Displays per-area flow allocation and total pumping energy.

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
Area          Demand    Primary     Secondary   Total Sent
----------------------------------------------------------
Area_North    120.0     90.0        30.0        120.0
...
Total Pumping Energy : 1072.55 kWh
```

## 11. Conclusion
PSO prioritizes lower-energy primary pipelines up to capacity and uses secondary pumps only as needed to satisfy residential demand.
