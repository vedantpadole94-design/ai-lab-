# Problem 01: Emergency Ambulance Dispatch using Heuristic Search

- **Algorithm Used:** A* Search (`f(n) = g(n) + h(n)` with Euclidean GPS heuristic)
- **Compile Command:**
```bash
g++ -std=c++17 -O2 main.cpp -o main
./main
```
- **Sample Output:**
```text
Iteration 1 (Expanded S, g=0.00, f=9.22):
  OPEN   : [A, B]
  CLOSED : [S]
...
Optimal Dispatch Path : S -> A -> C -> E -> G
Total Travel Time     : 14.00 minutes
```
