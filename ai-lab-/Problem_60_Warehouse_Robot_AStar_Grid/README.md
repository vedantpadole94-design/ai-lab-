# Problem 60: 6x6 Warehouse Robot Grid Navigation (A*)

- **Algorithm Used:** A* Search (`f(n) = g(n) + h(n)` with Manhattan Distance)
- **Compile Command:**
```bash
g++ -std=c++17 -O2 main.cpp -o main
./main
```
- **Sample Output:**
```text
--- FINAL 6x6 WAREHOUSE GRID (A*) ---
  S * * 1 0 0 
  1 1 * 1 0 1 
  0 0 * * * * 
  0 1 1 1 1 * 
  0 0 0 0 1 * 
  0 1 0 0 0 G 

Total Steps: 10
```
