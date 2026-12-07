# Practical 50: Tourist Route Recommendation using ACO

## 1. Practical Number
Practical 50

## 2. Practical Title
ACO-Based Tourist Route Recommendation System (8 Attractions)

## 3. Problem Statement
A tourist wants to visit eight tourist attractions in a city, starting and ending at the hotel. Develop an ACO-based recommendation system using a distance matrix, pheromone-based selection, evaporation, and deposition to find the shortest visiting sequence.

## 4. Objective
To determine the shortest round-trip itinerary across 8 city attractions starting and ending at the hotel using ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)**

## 6. Simple Explanation
Ants start at `Hotel`, probabilistically select unvisited attractions using pheromone and `1/distance` heuristic, and return to `Hotel`. Shorter itineraries reinforce their edges with higher pheromone.

## 7. How the Program Works
1. Defines 9 locations (Hotel + 8 attractions) and builds the pairwise distance matrix.
2. Runs 20 ants for 50 ACO iterations.
3. Prints the stop-by-stop tourist itinerary and total distance.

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
OPTIMIZED TOURIST ITINERARY
----------------------------------------
  Stop 0: Hotel
  Stop 1: City_Museum
  ...
  Stop 9: Hotel
Minimum Total Distance: 50.85 km
```

## 11. Conclusion
ACO produces compact, practical sightseeing itineraries minimizing total tourist travel distance.
