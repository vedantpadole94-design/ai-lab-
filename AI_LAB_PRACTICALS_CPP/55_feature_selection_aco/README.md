# Practical 55: Feature Selection using Ant Colony Optimization

## 1. Practical Number
Practical 55

## 2. Practical Title
ACO-Based Feature Selection System (20 Features)

## 3. Problem Statement
A machine learning dataset contains 20 features, some irrelevant or redundant. Represent features as nodes, allow each ant to construct a candidate feature subset, define fitness using accuracy and subset size, update pheromones, and compare all features vs selected features.

## 4. Objective
To select an optimal compact feature subset using ACO and Gaussian Naive Bayes evaluation.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)** + **Gaussian Naive Bayes Classifier**

## 6. Simple Explanation
Each feature `0..19` acts as a node with pheromone and single-feature accuracy heuristic. Ants construct subsets probabilistically and deposit pheromone on features belonging to high-accuracy compact subsets.

## 7. How the Program Works
1. Generates a reproducible 200-sample, 20-feature classification dataset.
2. Evaluates all-20-feature baseline accuracy.
3. Runs 25 ants for 35 iterations and compares performance.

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
ACO Selected (6) : 95.00% accuracy
```

## 11. Conclusion
ACO feature selection removes irrelevant features and achieves higher test accuracy with fewer dimensions.
