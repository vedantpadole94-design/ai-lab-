# Practical 48: Ambulance Route Optimization using ACO

## 1. Practical Number
Practical 48

## 2. Practical Title
ACO-Based Emergency Ambulance Route Optimization

## 3. Problem Statement
An ambulance service must transport patients from a hospital to an emergency location across city intersections with varying road travel times. Develop an ACO-based route optimization system to identify the shortest-time path.

## 4. Objective
To find the minimum travel-time route from `Hospital` to `Emergency_Site` using ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)**

## 6. Simple Explanation
Ants explore intersection paths from `Hospital` to `Emergency_Site` using `tau^alpha * (1/time)^beta` transition probabilities. Faster routes receive heavier pheromone deposits.

## 7. How the Program Works
1. Models 8 city intersections with travel times in minutes.
2. Runs 20 ants across 40 iterations with pheromone evaporation and deposition.
3. Prints the fastest ambulance route and travel time.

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
Route: Hospital -> Int_1 -> Int_3 -> Int_4 -> Emergency_Site
Estimated Travelling Time: 16.0 minutes
```

## 11. Conclusion
ACO converges quickly to the minimum-time ambulance dispatch path across city intersections.
