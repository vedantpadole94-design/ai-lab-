# Practical 56: Medical Image Segmentation using ACO

## 1. Practical Number
Practical 56

## 2. Practical Title
ACO-Based Medical Image Segmentation System

## 3. Problem Statement
A medical imaging application needs to segment an image into multiple intensity regions. Develop an ACO-based segmentation system where ants construct threshold combinations, update pheromones using segmentation quality, and compare original and segmented images.

## 4. Objective
To find optimal intensity thresholds `(T1, T2)` maximizing Otsu's between-class variance via ACO on a PGM image.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)** + **Otsu's Between-Class Variance**

## 6. Simple Explanation
Ants probabilistically choose threshold pairs `(T1, T2)` from candidate intensity levels and reinforce thresholds yielding the highest Otsu between-class variance.

## 7. How the Program Works
1. Generates and reads a 20 × 24 synthetic medical PGM image (`56_original.pgm`).
2. Runs 25 ants over 35 iterations optimizing thresholds `(T1, T2)`.
3. Saves `56_segmented.pgm` and displays ASCII previews of both images.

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
Optimized Thresholds: T1 = 80, T2 = 170
Otsu Between-Var    : 3442.18
Region Pixels       : Bg=286, Tissue=159, Lesion=35
```

## 11. Conclusion
ACO locates multi-level segmentation thresholds accurately, separating background, tissue, and bright lesion regions.
