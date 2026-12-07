# AI Lab Practicals in C++17 (`AI_LAB_PRACTICALS_CPP`)

Complete, beginner-friendly C++17 implementations of **all 62 Artificial Intelligence laboratory practical problems** from `Practice_Lab_problem_Statements.pdf`, organized numerically in independent folders for study, lab execution, and viva preparation.

---

## Project Overview

- **Language:** Standard C++17 (`g++` / `clang++`)
- **Portability:** Compatible with macOS (Apple Clang / Homebrew Clang), Linux (`g++`), and Windows (MinGW / MSVC)
- **Zero External Dependencies:** Uses only the C++17 Standard Library (`<iostream>`, `<vector>`, `<queue>`, `<stack>`, `<map>`, `<set>`, `<algorithm>`, `<cmath>`, `<cstdlib>`, `<fstream>`, `<string>`, `<iomanip>`, etc.)
- **Self-Contained Outputs:** Convergence charts (`.svg`) and grayscale segmentation images (`.pgm`) are generated directly by C++ into `outputs/`.
- **Reproducibility:** Fixed random seeds (`srand(42)`) are used in all randomized algorithms (GA, PSO, ACO).

---

## Compiler Requirements & Setup

Ensure a C++17 compiler is installed:
- **macOS:** `xcode-select --install` (provides `clang++` / `g++`)
- **Ubuntu / Debian Linux:** `sudo apt install g++`
- **Windows:** Install MinGW-w64 (`g++`) via MSYS2 or WinLibs, or use CLion / VS Code.

Check compiler version:
```bash
g++ --version
```

---

## Compilation & Execution Instructions

Every practical compiles and runs completely independently:

```bash
cd 01_emergency_ambulance_dispatch
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program
./program
```

On macOS with Apple Clang / Homebrew Clang, you can also use:
```bash
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program
./program
```

> **Interactive Game Tip:** Practicals `02_connect_3_game` and `13_tic_tac_toe_minimax` run an automated step-by-step demonstration by default (`./program`), and also support live interactive human play via `./program --play`.

---

## Folder Navigation

- `AI_LAB_PRACTICALS_CPP/01_...` through `62_...`: Individual practical folders, each containing `main.cpp` and `README.md`.
- `AI_LAB_PRACTICALS_CPP/outputs/`: Generated SVG plots (`23`, `35`, `47`) and PGM medical images (`46`, `56`).

---

## Complete Practical Index (All 62 Practicals)

| No. | Practical Title | Algorithm | Folder | Status |
|---|---|---|---|---|
| 01 | Emergency Ambulance Dispatch using Heuristic Search | A* Search | `01_emergency_ambulance_dispatch` | Completed & Verified |
| 02 | 4 × 4 Connect-3 Game | Minimax (Zero-Sum Game) | `02_connect_3_game` | Completed & Verified |
| 03 | University Campus Evacuation Route Finder | BFS & DFS | `03_campus_evacuation_bfs_dfs` | Completed & Verified |
| 04 | Hospital Medicine Delivery Robot | BFS & DFS | `04_hospital_delivery_robot` | Completed & Verified |
| 05 | Municipal Water Supply Network Connectivity | DFS & BFS | `05_water_supply_connectivity` | Completed & Verified |
| 06 | Smart City Navigation System | A* Search | `06_smart_city_navigation_astar` | Completed & Verified |
| 07 | Tourist Route Recommendation System (A*) | A* Search | `07_tourist_route_astar` | Completed & Verified |
| 08 | Tourist Route Recommendation System (GBFS) | Greedy Best First Search | `08_tourist_route_best_first_search` | Completed & Verified |
| 09 | Automated Warehouse Robot Planning | Goal Stack Planning | `09_warehouse_robot_goal_stack_planning` | Completed & Verified |
| 10 | Smart Home Assistant Preparation | Goal Stack Planning | `10_smart_home_goal_stack_planning` | Completed & Verified |
| 11 | Hospital Patient Admission Planning | Goal Stack Planning | `11_hospital_admission_goal_stack_planning` | Completed & Verified |
| 12 | University Technical Symposium Planning | Partial Order Planning | `12_symposium_partial_order_planning` | Completed & Verified |
| 13 | Intelligent Tic-Tac-Toe Game | Minimax Algorithm | `13_tic_tac_toe_minimax` | Completed & Verified |
| 14 | Examination Timetable Scheduling (5 Subjects) | CSP Backtracking | `14_exam_timetable_csp` | Completed & Verified |
| 15 | University Classroom Allocation (5 Rooms, 6 Courses) | CSP Backtracking | `15_classroom_allocation_csp` | Completed & Verified |
| 16 | Hospital Employee Shift Scheduling | CSP Backtracking | `16_employee_shift_scheduling_csp` | Completed & Verified |
| 17 | Map Coloring of Seven Neighboring States | CSP Backtracking | `17_map_coloring_csp` | Completed & Verified |
| 18 | Airline Crew Assignment | CSP Backtracking | `18_airline_crew_assignment_csp` | Completed & Verified |
| 19 | Manufacturing Job Shop Scheduling | CSP Backtracking | `19_job_shop_scheduling_csp` | Completed & Verified |
| 20 | Logistics Delivery Assignment (5 Vehicles, 10 Locations) | CSP Backtracking | `20_delivery_assignment_csp` | Completed & Verified |
| 21 | Student Project Group Allocation | CSP Backtracking | `21_student_project_allocation_csp` | Completed & Verified |
| 22 | N-Queens Problem | CSP Backtracking | `22_n_queens_csp` | Completed & Verified |
| 23 | Optimal Delivery Route (10 Customers + Warehouse) | Genetic Algorithm (OX1) | `23_delivery_route_ga` | Completed & Verified |
| 24 | Optimal Employee-Task Assignment (8 Employees, 8 Tasks) | Genetic Algorithm (OX1) | `24_employee_task_assignment_ga` | Completed & Verified |
| 25 | Examination Timetable Optimization (10 Subjects) | Genetic Algorithm | `25_exam_timetable_ga` | Completed & Verified |
| 26 | Electric Vehicle Fleet Delivery Optimization (10 EVs, 30 Customers) | Genetic Algorithm | `26_ev_delivery_routing_ga` | Completed & Verified |
| 27 | Manufacturing Production Scheduling (5 Products, 3 Machines) | Genetic Algorithm (POX) | `27_production_scheduling_ga` | Completed & Verified |
| 28 | Cloud Task-to-VM Allocation (10 VMs, 20 Tasks) | Genetic Algorithm | `28_cloud_task_allocation_ga` | Completed & Verified |
| 29 | Traffic Signal Green Duration Optimization (4 Signals) | Genetic Algorithm | `29_traffic_signal_timing_ga` | Completed & Verified |
| 30 | Economic Load Dispatch (5 Generators) | Genetic Algorithm | `30_economic_load_dispatch_ga` | Completed & Verified |
| 31 | Communication Network Routing (10 Routers) | Genetic Algorithm | `31_network_routing_ga` | Completed & Verified |
| 32 | ML Dataset Feature Selection (20 Features) | Binary GA + Gaussian NB | `32_feature_selection_ga` | Completed & Verified |
| 33 | Neural Network Hyperparameter Optimization | Genetic Algorithm + C++ MLP | `33_nn_hyperparameter_tuning_ga` | Completed & Verified |
| 34 | Wireless Sensor Network Placement | Genetic Algorithm | `34_wsn_sensor_placement_ga` | Completed & Verified |
| 35 | Traffic Signal Green Duration Optimization (4 Signals) | Particle Swarm Optimization | `35_traffic_signal_timing_pso` | Completed & Verified |
| 36 | Electric Vehicle Fleet Delivery Optimization (10 EVs, 30 Customers) | Particle Swarm Optimization | `36_ev_delivery_routing_pso` | Completed & Verified |
| 37 | Cloud VM Resource Allocation (10 VMs, 20 Tasks) | Particle Swarm Optimization | `37_cloud_vm_allocation_pso` | Completed & Verified |
| 38 | Wireless Sensor Network Placement | Particle Swarm Optimization | `38_wsn_sensor_placement_pso` | Completed & Verified |
| 39 | Economic Load Dispatch (5 Generators) | Particle Swarm Optimization | `39_economic_load_dispatch_pso` | Completed & Verified |
| 40 | Manufacturing Production Allocation | Particle Swarm Optimization | `40_manufacturing_allocation_pso` | Completed & Verified |
| 41 | Municipal Water Distribution Optimization (5 Areas) | Particle Swarm Optimization | `41_water_distribution_pso` | Completed & Verified |
| 42 | Solar Panel Tilt Angle Optimization | Particle Swarm Optimization | `42_solar_panel_tilt_pso` | Completed & Verified |
| 43 | Neural Network Hyperparameter Optimization | PSO + C++ MLP | `43_nn_hyperparameter_tuning_pso` | Completed & Verified |
| 44 | ML Dataset Feature Selection (20 Features) | Binary PSO + Gaussian NB | `44_feature_selection_binary_pso` | Completed & Verified |
| 45 | Computer Network Routing (10 Routers) | Particle Swarm Optimization | `45_network_routing_pso` | Completed & Verified |
| 46 | Medical Image Segmentation (Otsu Thresholding) | PSO + Otsu Variance (PGM) | `46_image_segmentation_pso` | Completed & Verified |
| 47 | Optimal Delivery Route (10 Customers + Warehouse) | Ant Colony Optimization | `47_delivery_route_aco` | Completed & Verified |
| 48 | Ambulance Route Optimization | Ant Colony Optimization | `48_ambulance_routing_aco` | Completed & Verified |
| 49 | Communication Network Routing (10 Routers) | Ant Colony Optimization | `49_network_routing_aco` | Completed & Verified |
| 50 | Tourist Route Recommendation (8 Attractions) | Ant Colony Optimization | `50_tourist_itinerary_aco` | Completed & Verified |
| 51 | Manufacturing Job Scheduling (5 Machines, 10 Jobs) | Ant Colony Optimization | `51_manufacturing_scheduling_aco` | Completed & Verified |
| 52 | Warehouse Robot Grid Pathfinding | Ant Colony Optimization | `52_warehouse_robot_path_aco` | Completed & Verified |
| 53 | Electric Vehicle Route Planning with Charging Stations | Ant Colony Optimization | `53_ev_route_charging_aco` | Completed & Verified |
| 54 | Municipal Water Distribution Network Design | Ant Colony Optimization | `54_water_network_design_aco` | Completed & Verified |
| 55 | ML Dataset Feature Selection (20 Features) | ACO + Gaussian NB | `55_feature_selection_aco` | Completed & Verified |
| 56 | Medical Image Segmentation (Otsu Thresholding) | ACO + Otsu Variance (PGM) | `56_image_segmentation_aco` | Completed & Verified |
| 57 | Telecom Communication Tower Placement | Ant Colony Optimization | `57_telecom_tower_placement_aco` | Completed & Verified |
| 58 | Examination Timetable Optimization | Ant Colony Optimization | `58_exam_timetable_aco` | Completed & Verified |
| 59 | 6 × 6 Warehouse Robot Grid Navigation (A*) | A* Search (Manhattan) | `59_warehouse_grid_astar` | Completed & Verified |
| 60 | 6 × 6 Warehouse Robot Grid Navigation (Best First Search) | Greedy Best First Search | `60_warehouse_grid_best_first_search` | Completed & Verified |
| 61 | College Timetable Generator (5 Courses, 4 Slots, 3 Rooms) | BFS State-Space Search | `61_college_timetable_search` | Completed & Verified |
| 62 | College Timetable Generator (5 Courses, 4 Slots, 3 Rooms) | CSP Backtracking | `62_college_timetable_csp` | Completed & Verified |

---

## Algorithm-Wise Practical Index

- **Uninformed & Heuristic Graph/Grid Search:**
  - BFS & DFS: `03`, `04`, `05`, `61` (BFS state-space)
  - A* Search: `01`, `06`, `07`, `59`
  - Greedy Best First Search: `08`, `60`
- **Adversarial Search / Game Playing:**
  - Connect-3 (4 × 4): `02`
  - Tic-Tac-Toe (Minimax): `13`
- **AI Planning:**
  - Goal Stack Planning: `09`, `10`, `11`
  - Partial Order Planning: `12`
- **Constraint Satisfaction Problems (CSP):**
  - `14`, `15`, `16`, `17`, `18`, `19`, `20`, `21`, `22`, `62`
- **Genetic Algorithms (GA):**
  - `23`, `24`, `25`, `26`, `27`, `28`, `29`, `30`, `31`, `32`, `33`, `34`
- **Particle Swarm Optimization (PSO):**
  - `35`, `36`, `37`, `38`, `39`, `40`, `41`, `42`, `43`, `44`, `45`, `46`
- **Ant Colony Optimization (ACO):**
  - `47`, `48`, `49`, `50`, `51`, `52`, `53`, `54`, `55`, `56`, `57`, `58`

---

## Verification Checklist (All 62 Compiled with `-std=c++17 -Wall -Wextra -pedantic` & Executed)

- [x] Practical 01
- [x] Practical 02
- [x] Practical 03
- [x] Practical 04
- [x] Practical 05
- [x] Practical 06
- [x] Practical 07
- [x] Practical 08
- [x] Practical 09
- [x] Practical 10
- [x] Practical 11
- [x] Practical 12
- [x] Practical 13
- [x] Practical 14
- [x] Practical 15
- [x] Practical 16
- [x] Practical 17
- [x] Practical 18
- [x] Practical 19
- [x] Practical 20
- [x] Practical 21
- [x] Practical 22
- [x] Practical 23
- [x] Practical 24
- [x] Practical 25
- [x] Practical 26
- [x] Practical 27
- [x] Practical 28
- [x] Practical 29
- [x] Practical 30
- [x] Practical 31
- [x] Practical 32
- [x] Practical 33
- [x] Practical 34
- [x] Practical 35
- [x] Practical 36
- [x] Practical 37
- [x] Practical 38
- [x] Practical 39
- [x] Practical 40
- [x] Practical 41
- [x] Practical 42
- [x] Practical 43
- [x] Practical 44
- [x] Practical 45
- [x] Practical 46
- [x] Practical 47
- [x] Practical 48
- [x] Practical 49
- [x] Practical 50
- [x] Practical 51
- [x] Practical 52
- [x] Practical 53
- [x] Practical 54
- [x] Practical 55
- [x] Practical 56
- [x] Practical 57
- [x] Practical 58
- [x] Practical 59
- [x] Practical 60
- [x] Practical 61
- [x] Practical 62
