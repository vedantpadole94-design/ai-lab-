# Practical 43: Neural Network Hyperparameter Tuning using PSO

## 1. Practical Number
Practical 43

## 2. Practical Title
PSO-Based Neural Network Hyperparameter Optimization

## 3. Problem Statement
A researcher wants to improve the classification accuracy of a neural network by optimizing its hyperparameters (learning rate, hidden neurons, batch size, and hidden layers) using PSO and comparing model performance before and after optimization.

## 4. Objective
To tune 4 neural network hyperparameters using PSO and evaluate validation accuracy on a sample dataset.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)** + **Lightweight C++ MLP**

## 6. Simple Explanation
Each 4D particle encodes `(learning_rate, hidden_layers, hidden_neurons, batch_size)`. Particles update using `pBest` and `gBest` to maximize validation accuracy of a real C++ Multi-Layer Perceptron trained on a 180-sample 2D ring dataset.

## 7. How the Program Works
1. Evaluates a baseline hyperparameter setup (`LR=0.01, Layers=1, Neurons=6, Batch=40`).
2. Runs 10 particles across 8 PSO iterations.
3. Compares baseline vs optimized validation accuracy.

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
Baseline Accuracy  : 58.33%
Optimized Accuracy : 90.00%
```

## 11. Conclusion
PSO searches continuous and integer hyperparameter combinations effectively to boost neural network accuracy.
