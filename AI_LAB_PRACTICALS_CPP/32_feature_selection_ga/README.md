# Practical 32: Feature Selection using Genetic Algorithm

## 1. Practical Number
Practical 32

## 2. Practical Title
Genetic Algorithm for Optimal Feature Selection (20 Features)

## 3. Problem Statement
A machine learning dataset contains 20 input features where some are irrelevant or redundant. Represent each chromosome as a binary string of length 20 and develop a Genetic Algorithm to maximize classification accuracy while minimizing selected features.

## 4. Objective
To select a compact informative feature subset and compare model accuracy against using all 20 features.

## 5. Algorithm Used
**Binary Genetic Algorithm** + **Gaussian Naive Bayes Classifier**

## 6. Simple Explanation
Each 20-bit binary vector indicates which features are active (`1`) or excluded (`0`). A real Gaussian Naive Bayes classifier evaluates test accuracy on the 140/60 train-test split, and fitness penalizes extra features (`accuracy - 0.006 * count`).

## 7. How the Program Works
1. Generates a reproducible 200-sample, 20-feature dataset (6 informative, 4 redundant, 10 noise).
2. Measures baseline accuracy using all 20 features.
3. Evolves 40 binary chromosomes for 50 generations and compares results.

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
All 20 Features   : 86.67% accuracy
GA Selected (6)   : 93.33% accuracy
```

## 11. Conclusion
Binary GA drops noisy and redundant features while improving classification generalization.
