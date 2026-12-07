# Practical 46: Medical Image Segmentation using PSO (Otsu Thresholding)

## 1. Practical Number
Practical 46

## 2. Practical Title
PSO-Based Medical Image Segmentation System

## 3. Problem Statement
A medical imaging application needs to segment an image into different regions based on pixel intensity. Represent each particle as a set of image segmentation thresholds, define fitness using Otsu's between-class variance, update positions and velocities, and compare the original and segmented images.

## 4. Objective
To compute optimal multi-level intensity thresholds `(T1, T2)` via PSO maximizing Otsu's between-class variance on a PGM grayscale image.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)** + **Multi-Level Otsu Between-Class Variance**

## 6. Simple Explanation
Each particle represents two intensity thresholds `(T1, T2)` splitting pixels into 3 medical regions (background, soft tissue, bright lesion). PSO maximizes Otsu's between-class variance so each region is as homogeneous and well-separated as possible.

## 7. How the Program Works
1. Generates and reads a 20 × 24 synthetic medical grayscale PGM image (`46_original.pgm`).
2. Runs 25 particles for 50 PSO iterations to find optimal thresholds `(T1, T2)`.
3. Segments the image into 3 classes (`0`, `128`, `255`), saves `46_segmented.pgm`, and prints ASCII previews.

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
Optimal Thresholds : T1 = 80, T2 = 170
Otsu Between-Var   : 3442.18
Region Pixel Counts: Background=286, Tissue=159, Lesion=35
```

## 11. Conclusion
PSO optimizes multi-threshold Otsu segmentation effectively in pure C++ using portable PGM image files.
