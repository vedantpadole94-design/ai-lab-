# Problem 61: 6x6 Warehouse Robot Grid Navigation (Best First Search)

- **Algorithm Used:** Greedy Best First Search (`f(n) = h(n)` with Manhattan Distance)
- **Compile Command:**
```bash
g++ -std=c++17 -O2 main.cpp -o main
./main
```
- **Sample Output:**
```text
--- FINAL 6x6 WAREHOUSE GRID (BEST FIRST) ---
  S * * 1 0 0 
  1 1 * 1 0 1 
  0 0 * * * * 
  0 1 1 1 1 * 
  0 0 0 0 1 * 
  0 1 0 0 0 G 

Total Steps: 10
```
