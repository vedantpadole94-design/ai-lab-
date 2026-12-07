# Problem 10: Automated Warehouse Robot Goal Stack Planning

- **Algorithm Used:** Recursive Goal Stack Planning (`std::stack<std::string>`)
- **Compile Command:**
```bash
g++ -std=c++17 -O2 main.cpp -o main
./main
```
- **Sample Output:**
```text
--- FINAL ACTION SEQUENCE ---
  1. Move(Dock, Storage_A)
  2. Pick_Up(Package, Storage_A)
  3. Move(Storage_A, Loading_Area)
  4. Place_On_Vehicle(Package, Loading_Area)
```
