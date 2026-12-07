# Practical 44: Feature Selection using Binary PSO

## 1. Practical Number
Practical 44

## 2. Practical Title
Binary PSO-Based Feature Selection System (20 Features)

## 3. Problem Statement
A machine learning dataset contains 20 features, some irrelevant or redundant. Represent each particle using a binary vector of length 20, implement Binary PSO using classification accuracy and feature count, and compare performance using all features vs selected features.

## 4. Objective
To select an optimal compact feature subset using **Binary Particle Swarm Optimization (BPSO)**.

## 5. Algorithm Used
**Binary PSO** (`S(v) = 1 / (1 + e^(-v))`) + **Gaussian Naive Bayes Classifier**

## 6. Simple Explanation
In Binary PSO, continuous velocity updates `v` are passed through a sigmoid transfer function `S(v)` to determine the probability of setting bit `pos[d] = 1`.

## 7. How the Program Works
1. Creates a 200-sample, 20-feature classification dataset.
2. Evaluates baseline accuracy using all 20 features.
3. Runs 30 particles for 50 Binary PSO iterations and compares accuracy before vs after selection.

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
All 20 Features  : 86.67% accuracy
BPSO Selected (6): 93.33% accuracy
```

## 11. Conclusion
Binary PSO discards noisy features cleanly using sigmoid bit-flipping and improves classifier accuracy.
