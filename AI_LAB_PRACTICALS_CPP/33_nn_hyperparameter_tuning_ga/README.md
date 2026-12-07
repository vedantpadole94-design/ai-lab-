# Practical 33: Neural Network Hyperparameter Tuning using GA

## 1. Practical Number
Practical 33

## 2. Practical Title
Genetic Algorithm for Neural Network Hyperparameter Optimization

## 3. Problem Statement
A researcher wants to optimize the hyperparameters of a neural network (learning rate, number of hidden layers, number of neurons, and batch size) to improve classification performance using a Genetic Algorithm.

## 4. Objective
To tune 4 neural network hyperparameters using GA and evaluate validation accuracy on a sample non-linear dataset.

## 5. Algorithm Used
**Genetic Algorithm** + **Multi-Layer Perceptron (C++ Feedforward Backprop)**

## 6. Simple Explanation
Each chromosome encodes `(learning_rate, hidden_layers, neurons, batch_size)`. Every candidate configuration trains a lightweight C++ Multi-Layer Perceptron (ReLU hidden layers + Sigmoid output) on a 180-sample 2D concentric-ring dataset and measures validation accuracy.

## 7. How the Program Works
1. Generates a 180-sample non-linear 2D dataset (`120` train / `60` validation).
2. Evaluates a baseline hyperparameter set.
3. Evolves 10 hyperparameter combinations over 8 generations.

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
Baseline Val Accuracy: 58.33%
...
Optimized Accuracy: 86.67%
```

## 11. Conclusion
Genetic Algorithm hyperparameter search discovers effective depth, width, learning rate, and batch size combinations automatically.
