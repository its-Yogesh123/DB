# 🤖 AI / ML — Complete Interview Guide

> Classical ML Algorithms + Embeddings + Generative AI + RAG

---

## 📌 Table of Contents

- [The ML Landscape](#the-ml-landscape)
- [Core ML Concepts](#core-ml-concepts)
  - [Types of Learning](#types-of-learning)
  - [Bias-Variance Tradeoff](#bias-variance-tradeoff)
  - [Overfitting & Underfitting](#overfitting--underfitting)
  - [Model Evaluation Metrics](#model-evaluation-metrics)
- [Classical ML Algorithms](#classical-ml-algorithms)
  - [Linear Regression](#1-linear-regression)
  - [Logistic Regression](#2-logistic-regression)
  - [Decision Tree](#3-decision-tree)
  - [Random Forest](#4-random-forest)
  - [Support Vector Machine (SVM)](#5-support-vector-machine-svm)
  - [K-Nearest Neighbors (KNN)](#6-k-nearest-neighbors-knn)
  - [Naive Bayes](#7-naive-bayes)
  - [Gradient Boosting / XGBoost](#8-gradient-boosting--xgboost)
  - [K-Means Clustering](#9-k-means-clustering)
  - [PCA (Dimensionality Reduction)](#10-pca-principal-component-analysis)
- [Algorithm Comparison & Selection](#algorithm-comparison--selection)
- [Embedding Models](#embedding-models)
  - [What is an Embedding?](#what-is-an-embedding)
  - [Word2Vec](#word2vec)
  - [Sentence Transformers (SBERT)](#sentence-transformers-sbert)
  - [Vector Similarity](#vector-similarity)
  - [Embedding Use Cases](#embedding-use-cases)
- [Generative AI (GenAI)](#generative-ai-genai)
  - [What is GenAI?](#what-is-genai)
  - [Large Language Models (LLMs)](#large-language-models-llms)
  - [Transformer Architecture](#transformer-architecture)
  - [Attention Mechanism](#attention-mechanism)
  - [Prompting Techniques](#prompting-techniques)
  - [Hallucination](#hallucination)
  - [Fine-tuning vs RAG](#fine-tuning-vs-rag)
- [RAG (Retrieval-Augmented Generation)](#rag-retrieval-augmented-generation)
  - [What is RAG?](#what-is-rag)
  - [Why RAG?](#why-rag)
  - [RAG Architecture](#rag-architecture)
  - [Chunking Strategies](#chunking-strategies)
  - [Vector Databases](#vector-databases)
  - [Retrieval Methods](#retrieval-methods)
  - [Advanced RAG Patterns](#advanced-rag-patterns)
  - [RAG Evaluation](#rag-evaluation)
- [Key Interview Questions](#key-interview-questions)
- [Master Cheat Sheet](#master-cheat-sheet)

---

## The ML Landscape

```
Artificial Intelligence
└── Machine Learning
    ├── Supervised Learning       ← labeled data, predict output
    │   ├── Regression            (predict a number)
    │   └── Classification        (predict a category)
    ├── Unsupervised Learning     ← no labels, find structure
    │   ├── Clustering
    │   └── Dimensionality Reduction
    ├── Semi-Supervised Learning  ← some labeled, mostly unlabeled
    ├── Reinforcement Learning    ← agent learns via rewards
    └── Deep Learning             ← neural networks (separate guide)
        └── Generative AI         ← LLMs, diffusion models, etc.
```

---

## Core ML Concepts

### Types of Learning

| Type | Labels? | Goal | Examples |
|---|---|---|---|
| **Supervised** | Yes | Learn input→output mapping | Linear/Logistic Regression, SVM, RF |
| **Unsupervised** | No | Find hidden structure | K-Means, PCA, Autoencoders |
| **Semi-Supervised** | Some | Leverage unlabeled data | Self-training, pseudo-labeling |
| **Reinforcement** | Rewards | Maximize cumulative reward | Q-Learning, PPO, AlphaGo |
| **Self-Supervised** | Auto-generated | Learn representations | BERT (mask prediction), GPT (next token) |

---

### Bias-Variance Tradeoff

```
Total Error = Bias² + Variance + Irreducible Noise

Bias:     Error from wrong assumptions (model too simple)
          → Underfitting, consistently wrong
          
Variance: Error from sensitivity to training data (model too complex)
          → Overfitting, great on train, bad on test

High Bias    │ Low Bias
Low Variance │ High Variance
─────────────┼─────────────
  Simple     │   Complex
  model      │   model
  Underfit   │   Overfit

Sweet spot: balance both → good generalization
```

```
         Bias²              Variance
           │                  │
    ───────┼──────────   ─────┼──────────
    Simple │ Complex     Simple│ Complex
    ←──────┼──────►      ←─────┼──────►
           │ Total Error = Bias² + Variance
           │         ╲   ╱
           │          ╲ ╱
           │        Optimal
           │        Complexity
```

---

### Overfitting & Underfitting

**Underfitting (High Bias):**
- Model too simple to capture patterns
- Poor performance on both train and test data
- Fix: More features, more complex model, less regularization

**Overfitting (High Variance):**
- Model memorizes training data, fails to generalize
- Great train accuracy, poor test accuracy
- Fix: More data, regularization (L1/L2), dropout, pruning, cross-validation

**Regularization:**
```
L1 (Lasso):  Adds |weights| penalty → drives some weights to exactly 0
             → Feature selection, sparse models

L2 (Ridge):  Adds weights² penalty → shrinks all weights toward 0
             → Handles multicollinearity, keeps all features

ElasticNet:  Combination of L1 + L2

λ (lambda) = regularization strength (hyperparameter)
Higher λ → more regularization → simpler model → less overfitting
```

---

### Model Evaluation Metrics

#### Classification Metrics

```
Confusion Matrix:
                 Predicted Positive  Predicted Negative
Actual Positive │      TP           │       FN          │
Actual Negative │      FP           │       TN          │

TP = True Positive   FP = False Positive (Type I Error)
FN = False Negative  TN = True Negative  (Type II Error)
```

**Key Metrics:**
```
Accuracy    = (TP + TN) / Total
              → Overall correctness (misleading on imbalanced data!)

Precision   = TP / (TP + FP)
              → Of all predicted positives, how many were actually positive?
              → Minimize FP (e.g., spam detection — don't flag good email)

Recall      = TP / (TP + FN)     [also called Sensitivity / TPR]
              → Of all actual positives, how many did we find?
              → Minimize FN (e.g., cancer detection — don't miss cases)

F1 Score    = 2 × (Precision × Recall) / (Precision + Recall)
              → Harmonic mean, balances precision and recall

Specificity = TN / (TN + FP)    [True Negative Rate]

AUC-ROC     = Area under ROC curve (TPR vs FPR at different thresholds)
              → 0.5 = random, 1.0 = perfect, > 0.8 = good
```

> **Precision vs Recall tradeoff:** Lowering the decision threshold → more positives predicted → higher recall, lower precision. Choose based on cost of FP vs FN.

#### Regression Metrics
```
MAE  = Mean Absolute Error      = avg|actual - predicted|
       → Robust to outliers, easy to interpret

MSE  = Mean Squared Error       = avg(actual - predicted)²
       → Penalizes large errors more, sensitive to outliers

RMSE = Root Mean Squared Error  = √MSE
       → Same units as target variable

R²   = 1 - (SS_residual / SS_total)
       → How much variance the model explains
       → 1.0 = perfect, 0 = as good as predicting mean, can be negative
```

#### Cross-Validation
```
K-Fold Cross-Validation:
Split data into K folds
For each fold: train on K-1 folds, validate on 1 fold
Average performance across K runs

Benefits: Every sample used for training AND validation
Typical K: 5 or 10

Stratified K-Fold: Maintains class distribution in each fold
                   → Essential for imbalanced datasets
```

---

## Classical ML Algorithms

---

### 1. Linear Regression

**What:** Predicts a **continuous output** by fitting a straight line (hyperplane) to the data.

**Why:** Simplest regression model. Interpretable, fast, good baseline.

**How:**
```
Model: ŷ = w₀ + w₁x₁ + w₂x₂ + ... + wₙxₙ
           = w₀ + Σ(wᵢxᵢ)

Objective: Minimize MSE = (1/n) Σ(yᵢ - ŷᵢ)²

Solutions:
  Closed-form: w = (XᵀX)⁻¹ Xᵀy   ← exact, O(n³) so slow for large n
  Gradient Descent: iteratively update weights
                    w := w - α × ∂MSE/∂w
                    α = learning rate
```

**Assumptions:**
- Linear relationship between features and target
- Features are independent (no multicollinearity)
- Residuals are normally distributed with constant variance (homoscedasticity)
- No autocorrelation

**Variants:**
| Variant | Regularization | Effect |
|---|---|---|
| Linear Regression | None | Can overfit |
| Ridge Regression | L2 | Shrinks all coefficients |
| Lasso Regression | L1 | Some coefficients → 0 (feature selection) |
| Elastic Net | L1 + L2 | Combination |

---

### 2. Logistic Regression

**What:** Predicts **probability of a class** (binary or multiclass) using the sigmoid function.

**Why:** Despite the name, it's a classification algorithm. Interpretable, fast, probabilistic output.

**How:**
```
Linear combination: z = w₀ + w₁x₁ + ... + wₙxₙ

Sigmoid function: σ(z) = 1 / (1 + e⁻ᶻ)
                  → Maps any real number to (0, 1)
                  → Output = probability of class 1

Decision boundary: predict 1 if σ(z) ≥ 0.5 (i.e., z ≥ 0)

Loss function: Binary Cross-Entropy (Log Loss)
               L = -[y log(ŷ) + (1-y) log(1-ŷ)]
               
Optimization: Gradient descent on log loss
```

```
Sigmoid curve:
    1 ─────────────────────────────────╮
    │                             ╭────╯
  0.5 ─────────────────────╮─────╯
    │                   ╭──╯
    0 ──────────────────╯
         -∞        0        +∞   → z value
```

**Multiclass Extensions:**
- **One-vs-Rest (OvR):** Train K binary classifiers (one per class)
- **Softmax (Multinomial):** Single model, softmax activation, outputs probability for each class

---

### 3. Decision Tree

**What:** A tree structure where each internal node tests a feature, each branch represents an outcome, and each leaf is a prediction.

**Why:** Highly interpretable (you can visualize the rules), handles mixed data types, no scaling needed.

**How:**
```
Algorithm (CART — Classification and Regression Trees):

1. Start with all data at root
2. For each feature, find the best split threshold:
   - Classification: Minimize Gini Impurity or Entropy (Information Gain)
   - Regression:     Minimize MSE or MAE
3. Split data into two branches
4. Recurse on each branch until stopping condition
   (max depth, min samples per leaf, min impurity decrease)

Gini Impurity = 1 - Σ pᵢ²
                (0 = pure node, 0.5 = maximally impure for binary)

Entropy = -Σ pᵢ log₂(pᵢ)
Information Gain = Entropy(parent) - weighted avg Entropy(children)
```

**Example Tree:**
```
Is Age > 30?
    ├── Yes: Is Income > 50K?
    │         ├── Yes: → Approve Loan ✅
    │         └── No:  → Reject Loan ❌
    └── No:  Is Credit Score > 700?
              ├── Yes: → Approve Loan ✅
              └── No:  → Reject Loan ❌
```

**Pros:** Interpretable, no scaling, handles categoricals
**Cons:** Overfits easily (deep trees), unstable (small data changes → different tree)

---

### 4. Random Forest

**What:** An **ensemble** of many decision trees. Predictions are made by majority vote (classification) or average (regression).

**Why:** Fixes decision tree's overfitting by combining many diverse trees. State-of-the-art for tabular data.

**How — Two Key Ideas:**

```
1. Bagging (Bootstrap Aggregating):
   Each tree trained on a random SAMPLE of training data (with replacement)
   → Different trees see different subsets → diversity

2. Feature Randomness:
   At each split, only a RANDOM SUBSET of features is considered
   → sqrt(n_features) for classification, n_features/3 for regression
   → Decorrelates trees → reduces variance

Final Prediction:
   Classification: majority vote across all trees
   Regression:     average prediction across all trees
```

```
Training Data
     │
     ├── Sample 1 → Tree 1 → Prediction 1
     ├── Sample 2 → Tree 2 → Prediction 2   →  Vote/Average → Final
     ├── Sample 3 → Tree 3 → Prediction 3
     └── ...     → ...    → ...
```

**Feature Importance:**
```
Importance of feature X = total reduction in impurity caused by splits on X
                          across all trees (weighted by samples)
```

**Out-of-Bag (OOB) Error:**
> Each tree is trained on ~63% of data. The remaining ~37% (OOB samples) can be used as a built-in validation set — no need for a separate validation split!

**Pros:** Robust, good default performance, handles missing values, built-in feature importance
**Cons:** Less interpretable than a single tree, slow to train with many trees

---

### 5. Support Vector Machine (SVM)

**What:** Finds the **optimal hyperplane** that maximally separates classes. The "support vectors" are the data points closest to the hyperplane.

**Why:** Excellent for high-dimensional spaces, effective when classes are clearly separable, works well with limited data.

**How:**
```
Goal: Find hyperplane w·x + b = 0 that maximizes the margin

Margin = 2 / ||w||    (distance between the two support vector planes)
         Maximizing margin = Minimizing ||w||

Support Vectors: Points that lie on the margin boundaries
                 w·x + b = +1  (positive class boundary)
                 w·x + b = -1  (negative class boundary)

Hard Margin SVM:  Must perfectly separate classes (no slack)
Soft Margin SVM:  Allows some misclassification (slack variable ξ)
                  Controlled by C (cost parameter):
                  High C → small margin, fewer errors (risk overfit)
                  Low C  → large margin, more errors (risk underfit)
```

**The Kernel Trick:**
```
Problem: Data may not be linearly separable in original space
Solution: Map to higher-dimensional space where it IS separable

Kernel function K(x, y) computes dot product in high-dim space
WITHOUT explicitly computing the transformation (computationally efficient)

Common Kernels:
Linear:      K(x,y) = xᵀy               (no transformation)
Polynomial:  K(x,y) = (xᵀy + c)ᵈ
RBF/Gaussian: K(x,y) = exp(-γ||x-y||²) (most common, maps to ∞ dimensions)
Sigmoid:     K(x,y) = tanh(αxᵀy + c)
```

```
Original space (not separable):     After RBF kernel (separable):
     ○ ○ ● ○                              ●●●
    ○ ● ● ● ○         ──────►         ○○○○○○○○
     ○ ○ ● ○                         ─────────
                                       hyperplane
```

**SVR (SVM for Regression):** Finds a tube of width 2ε around the function. Points inside the tube don't contribute to the loss.

---

### 6. K-Nearest Neighbors (KNN)

**What:** Predicts by looking at the **K closest training examples** in feature space. "Lazy learning" — no training, all work at inference.

**Why:** Simple, no assumptions about data distribution, naturally handles multi-class, intuitive.

**How:**
```
Classification:
1. Given a new point x
2. Find K nearest training points (by distance)
3. Majority vote among K neighbors → predicted class

Regression:
3. Average of K neighbors' values → predicted value

Distance Metrics:
  Euclidean: √(Σ(xᵢ - yᵢ)²)          ← default, good for continuous
  Manhattan: Σ|xᵢ - yᵢ|               ← robust to outliers
  Minkowski: (Σ|xᵢ - yᵢ|ᵖ)^(1/p)     ← generalization (p=2: Euclidean, p=1: Manhattan)
  Cosine:    1 - (x·y)/(||x||·||y||)  ← for high-dimensional, text data
```

**Choosing K:**
```
K too small (K=1): Overfits, sensitive to noise
K too large (K=N): Underfits, predicts global majority class
Rule of thumb: K = √(n), use cross-validation to tune
```

**The Curse of Dimensionality:**
> In high-dimensional spaces, all points become roughly equidistant from each other. KNN breaks down as dimensions increase. **Feature scaling is REQUIRED** (distance is meaningless if features have different scales).

**Pros:** Simple, no training time, naturally handles non-linear boundaries
**Cons:** Slow at inference O(n × d), requires feature scaling, curse of dimensionality, large memory footprint

---

### 7. Naive Bayes

**What:** Probabilistic classifier based on **Bayes' theorem** with the "naive" assumption that features are **conditionally independent** given the class.

**Why:** Extremely fast, works great for text classification (spam, sentiment), works well with small training data.

**How:**
```
Bayes' Theorem:
P(class | features) = P(features | class) × P(class) / P(features)

"Naive" assumption: features are independent given class
P(f₁, f₂, ..., fₙ | class) = P(f₁|class) × P(f₂|class) × ... × P(fₙ|class)

Prediction: argmax over classes of P(class) × Π P(fᵢ|class)

Example — Spam Detection:
P(spam | "free money win") ∝ P(spam) × P("free"|spam) × P("money"|spam) × P("win"|spam)
P(ham  | "free money win") ∝ P(ham)  × P("free"|ham)  × P("money"|ham)  × P("win"|ham)
→ Pick whichever is higher
```

**Variants:**

| Variant | Feature Type | Use Case |
|---|---|---|
| **Gaussian NB** | Continuous (assume Gaussian) | General classification |
| **Multinomial NB** | Count data | Text (word counts) |
| **Bernoulli NB** | Binary | Text (word present/absent) |
| **Complement NB** | Count data | Imbalanced text classification |

**Laplace Smoothing:** If a word never appears in training for a class, P = 0 → whole product = 0. Add 1 (or α) to all counts to avoid zero probabilities.

**Pros:** Fast, simple, works with tiny data, handles high dimensions
**Cons:** "Naive" assumption often violated in practice (correlated features hurt), poor probability calibration

---

### 8. Gradient Boosting / XGBoost

**What:** An **ensemble method** that builds trees **sequentially**, where each tree corrects the errors of the previous ones.

**Why:** Best performance on structured/tabular data. XGBoost won countless Kaggle competitions.

**How — Boosting Intuition:**
```
Step 1: Fit Tree₁ to training data → makes predictions (badly)
Step 2: Compute residuals (errors from Tree₁)
Step 3: Fit Tree₂ to the RESIDUALS (learn what Tree₁ got wrong)
Step 4: Add Tree₂ predictions × learning rate to Tree₁ predictions
Step 5: Compute new residuals
Step 6: Repeat...

Final model: F(x) = Tree₁(x) + α×Tree₂(x) + α×Tree₃(x) + ...
             α = learning rate (shrinkage) — prevents overfitting
```

```
Actual:  [5,  3,  8,  2]
Tree₁:   [4,  4,  6,  3]   → residuals: [1, -1, 2, -1]
Tree₂ trains on residuals and predicts: [0.9, -0.8, 1.9, -0.9]
Combined: [4.9, 3.2, 7.9, 2.1] → much closer!
```

**XGBoost vs GBM:**

| Feature | GBM (sklearn) | XGBoost | LightGBM | CatBoost |
|---|---|---|---|---|
| Speed | Slow | Fast | Very Fast | Fast |
| Regularization | L2 | L1+L2 | L1+L2 | Built-in |
| Missing values | Manual | Built-in | Built-in | Built-in |
| Categorical | Manual encode | Manual | Built-in | Built-in |
| Memory | High | Moderate | Low | Moderate |

**Key Hyperparameters:**
```
n_estimators    → number of trees (more = better + slower)
learning_rate   → shrinkage (lower = more trees needed, less overfit)
max_depth       → tree depth (3-8 typical)
subsample       → fraction of samples per tree (0.8 typical)
colsample_bytree→ fraction of features per tree (0.8 typical)
min_child_weight→ minimum sum of instance weights per leaf
gamma           → minimum loss reduction to split (XGBoost)
```

---

### 9. K-Means Clustering

**What:** Unsupervised algorithm that partitions data into **K clusters** by minimizing intra-cluster distance.

**Why:** Discover natural groups in data without labels (customer segmentation, image compression, anomaly detection).

**How:**
```
1. Initialize K centroids (random or K-means++)
2. Assign each point to nearest centroid
3. Recalculate centroids as mean of assigned points
4. Repeat 2-3 until convergence (centroids don't move)

Objective: Minimize Within-Cluster Sum of Squares (WCSS)
           WCSS = Σ Σ ||xᵢ - μₖ||²
                  k  xᵢ∈Cₖ
```

```
Iteration 1:        Iteration 2:        Converged:
  ★ ·  ☆            ★    ☆             ★    ☆
  · · ·  · ·        ·· ★  ·            ·· ★  ·
  · ·    · ·         ·    · ·           ·    · ·
(random centroids) (updated centroids)  (stable)
```

**Choosing K — The Elbow Method:**
```
Plot WCSS vs K:
WCSS
│
│\
│ \
│  \
│   ╲___________   ← Elbow point = optimal K
│
└──────────────── K
```

**K-Means++ Initialization:**
> Instead of random init, choose centroids probabilistically — each new centroid is chosen with probability proportional to its distance² from existing centroids. Much better convergence.

**Limitations:**
- Must specify K in advance
- Assumes spherical, equal-size clusters
- Sensitive to outliers and scale (always normalize!)
- Gets stuck in local minima (run multiple times)

**Alternatives:** DBSCAN (density-based, finds arbitrary shapes, detects outliers), Hierarchical Clustering, GMM (Gaussian Mixture Models — soft cluster assignments)

---

### 10. PCA (Principal Component Analysis)

**What:** **Unsupervised** dimensionality reduction technique that finds directions of maximum variance in data.

**Why:** Reduce noise, speed up ML models, visualize high-dimensional data, remove multicollinearity.

**How:**
```
1. Standardize data (zero mean, unit variance)
2. Compute covariance matrix: C = (1/n) XᵀX
3. Compute eigenvectors and eigenvalues of C
4. Sort eigenvectors by eigenvalue (descending)
   → Eigenvectors = Principal Components (directions of max variance)
   → Eigenvalues = amount of variance explained by each PC
5. Select top K eigenvectors
6. Project data: X_reduced = X × W  (W = matrix of top K eigenvectors)

Explained Variance Ratio:
Choose K such that cumulative explained variance ≥ 95% (or 99%)
```

```
Original 2D:          After PCA → 1D:
  ·  ·                   ·    ·     ·    ·
·  ·  ·    ──────►    ───────────────────── PC1 (max variance direction)
  ·  ·
(high correlation)    (projected onto PC1)
```

**PCA vs t-SNE vs UMAP:**

| Method | Type | Good For | Speed |
|---|---|---|---|
| **PCA** | Linear | Preprocessing, multicollinearity | Fast |
| **t-SNE** | Non-linear | 2D/3D visualization, cluster discovery | Slow |
| **UMAP** | Non-linear | Visualization, preserves global structure | Faster than t-SNE |

---

## Algorithm Comparison & Selection

```
Problem Type?
├── Regression (predict a number)
│   ├── Linear relationship, few features → Linear Regression (start here)
│   ├── Non-linear, tabular data          → XGBoost / LightGBM
│   └── Many features, regularization     → Ridge / Lasso
│
├── Classification (predict a category)
│   ├── Small dataset, interpretability   → Logistic Regression
│   ├── Text, NLP                         → Naive Bayes, Logistic Regression
│   ├── Non-linear, tabular               → Random Forest / XGBoost
│   ├── High-dimensional, clear boundary  → SVM (RBF kernel)
│   └── Simple, instance-based            → KNN
│
└── Clustering (no labels)
    ├── Know number of clusters           → K-Means
    ├── Unknown clusters, noise/outliers  → DBSCAN
    └── Hierarchical relationships        → Hierarchical Clustering
```

| Algorithm | Training Speed | Inference Speed | Interpretability | Feature Scaling? |
|---|---|---|---|---|
| Linear Regression | Fast | Fast | High | Yes |
| Logistic Regression | Fast | Fast | High | Yes |
| Decision Tree | Fast | Fast | Very High | No |
| Random Forest | Moderate | Moderate | Low | No |
| SVM | Slow (large n) | Moderate | Low | **Required** |
| KNN | None (lazy) | Slow | Medium | **Required** |
| Naive Bayes | Very Fast | Very Fast | Medium | No |
| XGBoost | Moderate | Fast | Low | No |
| K-Means | Fast | Fast | Medium | **Required** |

---

## Embedding Models

### What is an Embedding?

**An embedding is a dense, fixed-size vector representation of data (text, image, audio) that captures semantic meaning.**

```
"king"    → [0.25, -0.82,  0.64, ..., 0.11]  (300 dimensions)
"queen"   → [0.23, -0.78,  0.61, ..., 0.14]  ← similar vector!
"apple"   → [-0.91, 0.22, -0.43, ..., 0.67]  ← very different
"dog"     → [-0.33, 0.55, -0.21, ..., 0.88]

Semantic similarity = geometric closeness in vector space

Famous property:
  vector("king") - vector("man") + vector("woman") ≈ vector("queen")
```

**Why Embeddings?**
- Machines can't process raw text — numbers only
- One-hot encoding: no semantic meaning, sparse, huge
- Embeddings: dense, capture meaning, transferable

---

### Word2Vec

**What:** Neural network model that learns word embeddings from large text corpora.

**Two Architectures:**

```
1. CBOW (Continuous Bag of Words):
   Context words → predict center word
   Input: ["The", "cat", ___, "on", "mat"]  → Predict: "sat"
   
2. Skip-gram:
   Center word → predict context words
   Input: "sat" → Predict: ["The", "cat", "on", "mat"]
   (Better for rare words, more commonly used)
```

**How Skip-gram learns:**
```
1. Sliding window over text corpus (window size W)
2. For each (center, context) pair: train network to predict context from center
3. Hidden layer (embedding layer) = the embeddings we want
4. After training: weights of hidden layer = word embeddings

Vocabulary → One-hot → [W × d] embedding matrix → d-dim dense vector

Negative Sampling: Instead of full softmax (expensive),
                   sample K "negative" (random) words and push them apart
                   while pulling the real context word closer
```

**GloVe (Global Vectors):** Alternative to Word2Vec. Uses global word co-occurrence statistics (not local windows). Often slightly better quality.

**Limitations of Word2Vec:**
```
- One embedding per word regardless of context
- "Bank" (river bank) and "Bank" (financial bank) → same vector!
- No subword information (can't handle "running" vs "run" well)
```

---

### Sentence Transformers (SBERT)

**What:** Produces **sentence-level embeddings** where semantically similar sentences are close in vector space.

**Why Word2Vec isn't enough:**
```
Word2Vec: "The cat sat on the mat" 
          → average word vectors (loses order, context)
          → poor sentence representation

SBERT: Entire sentence → single 768-dim vector
       Captures meaning, order, context
```

**How SBERT Works:**
```
1. Start with a pre-trained transformer (BERT/RoBERTa)
2. Fine-tune using Siamese/Triplet network structure:

   Sentence A → BERT → Pool → Embedding A ─────────┐
                                                     ├── Cosine Similarity Loss
   Sentence B → BERT → Pool → Embedding B ─────────┘

3. Training pairs: (similar pair, label=1) or (dissimilar, label=0)
4. Model learns to place similar sentences near each other

Pooling strategies:
  CLS token:  Use [CLS] token embedding
  Mean pool:  Average of all token embeddings (usually best)
  Max pool:   Element-wise max of token embeddings
```

**Popular Embedding Models:**

| Model | Dimensions | Context | Best For |
|---|---|---|---|
| `text-embedding-ada-002` (OpenAI) | 1536 | 8191 tokens | General purpose |
| `text-embedding-3-small` (OpenAI) | 1536 | 8191 tokens | Cost-efficient |
| `text-embedding-3-large` (OpenAI) | 3072 | 8191 tokens | High accuracy |
| `all-MiniLM-L6-v2` (SBERT) | 384 | 256 tokens | Fast, lightweight |
| `all-mpnet-base-v2` (SBERT) | 768 | 384 tokens | Best quality SBERT |
| `e5-large-v2` (Microsoft) | 1024 | 512 tokens | Strong retrieval |
| `bge-large-en-v1.5` (BAAI) | 1024 | 512 tokens | Strong RAG |
| `nomic-embed-text` (Nomic) | 768 | 8192 tokens | Long context |

---

### Vector Similarity

**How to measure closeness between embeddings:**

```
Cosine Similarity:
  cos(θ) = (A · B) / (||A|| × ||B||)
  Range: -1 (opposite) to 1 (identical)
  ✅ Angle between vectors (ignores magnitude)
  ✅ Best for text embeddings (length-invariant)

Dot Product:
  A · B = Σ AᵢBᵢ
  ✅ Fast, combines magnitude and direction
  Used when embeddings are normalized (= cosine similarity then)

Euclidean Distance (L2):
  d = √(Σ(Aᵢ - Bᵢ)²)
  Range: 0 (same) to ∞
  ✅ Good for spatial data
  ⚠️ Affected by vector magnitude

Manhattan Distance (L1):
  d = Σ|Aᵢ - Bᵢ|
  ✅ Robust to outliers in dimensions
```

> **Rule of thumb for RAG:** Use **cosine similarity** (or dot product on normalized vectors) for text embedding similarity.

---

### Embedding Use Cases

```
Semantic Search:      Query → embedding → find similar document embeddings
RAG:                  Chunk documents → embed → retrieve relevant chunks for LLM
Recommendation:       "Users who liked X" → embed X → find similar items
Clustering:           Embed documents → K-Means → discover topic clusters
Classification:       Embed text → train classifier on embeddings
Duplicate Detection:  Embed content → high similarity → likely duplicate
Anomaly Detection:    Embed → far from cluster → anomaly
```

---

## Generative AI (GenAI)

### What is GenAI?

**Generative AI** refers to AI models that can **generate new content** — text, images, audio, code, video — that resembles the training data.

```
Discriminative AI:   Input → Label/Decision     (classify, detect)
                     "Is this spam?" → Yes/No

Generative AI:       Input (prompt) → New Content
                     "Write a poem about stars" → [poem]

Types:
  LLMs (Large Language Models):  Text generation (GPT, Claude, Gemini)
  Diffusion Models:              Image generation (DALL-E, Stable Diffusion)
  GANs:                          Image, video generation
  VAEs:                          Image generation, compression
  Voice Models:                  Speech synthesis (ElevenLabs, Whisper)
```

---

### Large Language Models (LLMs)

**What:** Neural networks trained on massive text datasets to predict the next token. Emergent capabilities arise at scale.

**How LLMs are built:**

```
Stage 1: Pre-training
  Dataset: Trillion tokens from internet, books, code
  Task: Predict next token (Causal Language Modeling)
  Result: Base model that knows language, facts, reasoning patterns

Stage 2: Supervised Fine-Tuning (SFT)
  Dataset: High-quality instruction-response pairs
  Task: Learn to follow instructions
  Result: Model that behaves like an assistant

Stage 3: RLHF (Reinforcement Learning from Human Feedback)
  Human raters rank model responses
  Reward model trained on rankings
  LLM fine-tuned with PPO to maximize reward
  Result: Helpful, harmless, honest model
```

**Autoregressive Generation:**
```
Input:  "The sky is"
→ model predicts token probabilities for next word
→ sample: "blue"
→ input becomes "The sky is blue"
→ model predicts next: "and"
→ ...repeat until [EOS] token

Temperature:
  Low (0.1):  More deterministic, picks highest probability token
  High (1.0): More random, creative, diverse
  Very High:  Incoherent

Top-K sampling:  Only sample from top K most likely tokens
Top-P (nucleus): Only sample from tokens that make up top P% of probability mass
```

**Key LLM Metrics:**
```
Parameters:    Number of weights (GPT-4: ~1.7T, Llama 3: 8B-70B)
Context Window: Max tokens input+output can handle (GPT-4: 128K, Gemini: 1M+)
Tokens:        Subword units (roughly 1 token ≈ 0.75 words in English)
Latency:       Time to first token (TTFT) + tokens per second
```

---

### Transformer Architecture

**What:** The neural network architecture behind all modern LLMs. Introduced in "Attention is All You Need" (Vaswani et al., 2017).

**Key Components:**
```
Input Text
    │
    ▼
[Token Embeddings + Positional Encodings]
    │
    ▼
┌─────────────────────────────────┐
│     Transformer Block × N      │
│  ┌─────────────────────────┐   │
│  │ Multi-Head Self-Attention│   │
│  └─────────────────────────┘   │
│            │ + residual        │
│  ┌─────────────────────────┐   │
│  │   Layer Normalization   │   │
│  └─────────────────────────┘   │
│  ┌─────────────────────────┐   │
│  │  Feed-Forward Network   │   │
│  └─────────────────────────┘   │
│            │ + residual        │
│  ┌─────────────────────────┐   │
│  │   Layer Normalization   │   │
│  └─────────────────────────┘   │
└─────────────────────────────────┘
    │
    ▼
[Output Head — Logits over Vocabulary]
    │
    ▼
Softmax → Token Probabilities
```

**Positional Encoding:**
> Transformers have no built-in sense of order (unlike RNNs). Positional encodings add position information to token embeddings using sine/cosine functions (or learned embeddings in modern models).

---

### Attention Mechanism

**The core innovation** — allows each token to "attend" to every other token in the sequence and weight their importance.

**How Self-Attention Works:**
```
For each token, compute 3 vectors:
  Q (Query):  "What am I looking for?"
  K (Key):    "What do I contain?"
  V (Value):  "What do I share if selected?"

All from learned linear projections of the input embedding.

Attention(Q, K, V) = softmax(QKᵀ / √dₖ) × V

Step by step:
1. QKᵀ = compatibility score of each query with all keys
2. / √dₖ = scale (prevents vanishing gradients in softmax)
3. softmax = convert to probabilities (attention weights)
4. × V = weighted sum of value vectors

Result: Each token gets a new representation that mixes information
        from all relevant tokens in the sequence
```

```
"The animal didn't cross the street because IT was tired"

Attention on "it":
  "it" attends to "animal" with high weight (0.8)
  "it" attends to "street" with low weight (0.05)
  → Model resolves the pronoun correctly
```

**Multi-Head Attention:**
```
Run attention H times in parallel with different learned Q, K, V matrices
Each "head" can capture different relationships (syntax, coreference, semantics)
Concatenate all heads → linear projection
```

---

### Prompting Techniques

| Technique | Description | Example |
|---|---|---|
| **Zero-shot** | No examples given | "Classify this review as positive or negative: ..." |
| **One-shot** | 1 example given | "Positive: Great! Negative: Terrible! Now: ..." |
| **Few-shot** | Multiple examples | 3-5 examples before the actual query |
| **Chain-of-Thought (CoT)** | Ask model to show reasoning | "Think step by step..." |
| **ReAct** | Reasoning + Acting (tool use) | Model reasons, takes actions, observes |
| **System Prompt** | Set model behavior/role | "You are a helpful SQL expert..." |
| **Self-Consistency** | Sample multiple CoT paths, majority vote | Run 5 times, pick most common answer |
| **Role Prompting** | Assign a persona | "Act as a senior software engineer..." |

**Chain-of-Thought Example:**
```
WITHOUT CoT:
Q: "If a dozen eggs costs $3, how much do 18 eggs cost?"
A: "$4.50"  ← might be wrong

WITH CoT:
Q: "...Think step by step"
A: "1 dozen = 12 eggs cost $3. So 1 egg costs $3/12 = $0.25.
    18 eggs = 18 × $0.25 = $4.50. Answer: $4.50"  ← more reliable
```

---

### Hallucination

**What:** LLMs sometimes generate confident, fluent, but **factually incorrect** information.

**Types:**
```
Factual Hallucination: States false facts ("Einstein failed math in school")
Entity Hallucination:  Invents non-existent people, papers, URLs
Reasoning Error:       Wrong logical conclusions
Context Contradiction: Contradicts the provided context
```

**Why it happens:**
```
LLMs predict the MOST LIKELY next token, not the MOST TRUE next token
Training optimizes for fluency + human preference, not factual accuracy
No access to real-time information (training cutoff)
```

**Mitigations:**
```
1. RAG: Ground responses in retrieved documents
2. Citations: Require model to cite sources
3. Fact-checking: Post-process with verification
4. Temperature: Lower = less creative = fewer hallucinations
5. Self-consistency: Multiple runs, check agreement
6. Grounding: Provide context in the prompt
7. Fine-tuning: On high-quality factual data
```

---

### Fine-tuning vs RAG

| Aspect | Fine-tuning | RAG |
|---|---|---|
| **When to use** | Teach new skills, style, format | Inject new/changing knowledge |
| **Data needed** | Thousands of labeled examples | Documents only |
| **Compute cost** | High (GPU training) | Low (inference only) |
| **Knowledge update** | Retrain required | Update vector DB only |
| **Hallucination** | Still possible | Reduced (grounded in docs) |
| **Interpretability** | Low (opaque) | High (can show sources) |
| **Latency** | Low (no retrieval) | Higher (retrieval step) |
| **Best for** | Style/behavior change | Dynamic knowledge bases |

---

## RAG (Retrieval-Augmented Generation)

### What is RAG?

**RAG = Retrieval-Augmented Generation.** A technique that enhances LLMs by **retrieving relevant external knowledge** at inference time and including it in the prompt.

```
Without RAG:
User: "What is our company's refund policy?"
LLM:  "I don't have that information" OR hallucinates an answer

With RAG:
User query → Retrieve relevant policy docs → LLM reads docs + answers
LLM:  "Based on our policy document: Refunds are accepted within 30 days..."
```

---

### Why RAG?

```
Problems RAG Solves:
✅ Knowledge cutoff:  LLM trained in 2023, but you have 2025 documents
✅ Private data:      LLM doesn't know your company's internal docs
✅ Hallucination:     Grounding in retrieved text reduces false claims
✅ Citability:        Can show which documents were used
✅ Cost:              Cheaper than fine-tuning, no GPU required
✅ Freshness:         Update knowledge by updating the vector DB
```

---

### RAG Architecture

```
INDEXING PIPELINE (offline, one-time):
─────────────────────────────────────────────────────────────────
Documents (PDF, Word, Web, DB)
    │
    ▼
[Document Loader]      ← LangChain, LlamaIndex loaders
    │
    ▼
[Text Splitter / Chunker]    ← split into chunks (500-1000 tokens)
    │
    ▼
[Embedding Model]      ← converts each chunk to vector
    │
    ▼
[Vector Database]      ← stores vectors + original text
    (Pinecone, Weaviate, Chroma, Qdrant, pgvector)


QUERY PIPELINE (online, per request):
─────────────────────────────────────────────────────────────────
User Query
    │
    ▼
[Query Embedding Model]    ← same model used for indexing!
    │
    ▼
[Vector DB Similarity Search]  ← find top-K similar chunks
    │
    ▼
[Retrieved Chunks]
    │
    ▼
[Prompt Assembly]      ← "Context: {chunks}\nQuestion: {query}\nAnswer:"
    │
    ▼
[LLM]                  ← generates grounded answer
    │
    ▼
[Response + Citations]
```

---

### Chunking Strategies

**Chunking = splitting documents into pieces that get embedded separately.**

| Strategy | How | Best For |
|---|---|---|
| **Fixed Size** | Split every N tokens, overlap M tokens | Simple, works for most cases |
| **Sentence** | Split at sentence boundaries | Preserves semantic units |
| **Paragraph** | Split at paragraph/newline boundaries | Articles, documentation |
| **Recursive** | Try splitting by `\n\n`, `\n`, `.`, ` ` in order | General purpose (LangChain default) |
| **Semantic** | Split when embedding similarity drops | Dense heterogeneous docs |
| **Document Structure** | Respect headers, sections (Markdown, HTML) | Structured documents |
| **Sliding Window** | Fixed chunks with overlap | Prevent boundary issues |

**Key Parameters:**
```
chunk_size:     Target tokens per chunk (500-1000 typical)
chunk_overlap:  Tokens shared between adjacent chunks (50-200)
                → Prevents splitting context across boundaries

Too small chunks: Lack context, poor retrieval relevance
Too large chunks: Include irrelevant information, hit context limits
```

---

### Vector Databases

**What:** Databases optimized for storing and querying high-dimensional vectors using Approximate Nearest Neighbor (ANN) algorithms.

**Popular Vector DBs:**

| Database | Type | Notes |
|---|---|---|
| **Pinecone** | Managed cloud | Easiest to use, serverless |
| **Weaviate** | Open source + cloud | GraphQL API, multi-modal |
| **Qdrant** | Open source + cloud | Rust-based, fast, payload filtering |
| **Chroma** | Open source | Great for development, in-memory |
| **Milvus** | Open source | Highly scalable |
| **pgvector** | PostgreSQL extension | Use existing Postgres infra |
| **Redis** | Extension (RedisVSS) | In-memory, low latency |
| **FAISS** | Library (Meta) | Not a DB, in-memory library |

**ANN Algorithms:**

| Algorithm | Idea | Speed | Accuracy |
|---|---|---|---|
| **HNSW** | Hierarchical navigable small world graph | Very fast | High |
| **IVF** | Inverted File (cluster-based) | Fast | Configurable |
| **PQ** | Product Quantization (compress vectors) | Fast | Moderate |
| **LSH** | Locality Sensitive Hashing | Fast | Moderate |

> **HNSW** is the most popular choice in modern vector DBs (used by Pinecone, Qdrant, Weaviate).

---

### Retrieval Methods

**1. Dense Retrieval (Semantic Search):**
```
Query → embedding → cosine similarity with all chunk embeddings → top-K
✅ Captures semantic meaning
✅ Works even if exact words differ
❌ Misses exact keyword matches
```

**2. Sparse Retrieval (Keyword Search / BM25):**
```
Query → TF-IDF/BM25 → inverted index lookup → top-K by keyword match
✅ Exact keyword matching
✅ Fast, no embedding model needed
❌ Misses synonyms and semantics
```

**3. Hybrid Search (Best of Both):**
```
Dense Score + Sparse Score → combined ranking (Reciprocal Rank Fusion)
✅ Best of both worlds — most used in production RAG
```

**4. Re-ranking:**
```
Retrieve top 20 chunks → Cross-Encoder re-ranks → return top 5
Cross-Encoder: takes (query, chunk) pair → relevance score 0-1
More accurate than bi-encoder (cosine sim) but slower (runs per pair)
```

---

### Advanced RAG Patterns

**Basic RAG Problems:**
```
❌ Retrieved chunks don't contain the actual answer
❌ Query is ambiguous or poorly worded
❌ Important context split across multiple chunks
❌ Retrieval is good, but LLM ignores the context
```

**Solutions — Advanced RAG:**

```
1. Query Rewriting
   Original: "how do I fix it" → Rewrite: "how to fix database connection timeout error in Python"
   Use LLM to rewrite query before retrieval

2. HyDE (Hypothetical Document Embeddings)
   Generate a hypothetical answer → embed it → use for retrieval
   "What would the answer look like?" → embed that → find similar docs

3. Multi-Query Retrieval
   Generate 3-5 variations of the query
   Retrieve for each → deduplicate → combine results
   Covers different phrasings of the same question

4. Parent-Child Chunking
   Index small chunks (child) for precise retrieval
   Return the parent (larger chunk) to LLM for more context
   Best of both: precise retrieval + rich context

5. Contextual Compression
   Retrieve chunks → LLM extracts only relevant sentences
   Reduces noise in context window

6. Metadata Filtering
   Add metadata to chunks: date, author, document type, category
   Filter before vector search: "only search docs from 2024"

7. Self-RAG
   LLM decides WHEN to retrieve (not every query needs retrieval)
   LLM critiques its own answer and re-retrieves if needed

8. RAPTOR (Recursive Abstractive Processing for Tree-Organized Retrieval)
   Build a tree of summaries of summaries
   Query at multiple abstraction levels
```

---

### RAG Evaluation

**Key Metrics (RAGAS Framework):**

| Metric | Measures | How |
|---|---|---|
| **Faithfulness** | Is the answer supported by the context? | LLM checks answer vs retrieved chunks |
| **Answer Relevance** | Does the answer address the question? | Embed answer → cosine sim to question |
| **Context Precision** | Are retrieved chunks relevant? | Signal-to-noise of retrieved context |
| **Context Recall** | Were all relevant docs retrieved? | Compare to ground truth |
| **Answer Correctness** | Is the answer factually correct? | Compare to ground truth answer |

---

## Key Interview Questions

### Q1: What is the bias-variance tradeoff?
> Bias is error from oversimplified models (underfitting). Variance is error from over-sensitivity to training data (overfitting). Total error = Bias² + Variance + noise. The goal is to find the sweet spot — complex enough to capture patterns, simple enough to generalize.

### Q2: Why does Random Forest outperform a single Decision Tree?
> By combining many decorrelated trees (via bagging + random feature selection), Random Forest reduces variance while keeping bias low. Individual trees overfit but in different ways; averaging their predictions cancels out the noise. The key is **diversity** between trees.

### Q3: What is the kernel trick in SVM?
> Instead of explicitly transforming data to a higher-dimensional space (computationally expensive), the kernel function computes the dot product in that high-dimensional space implicitly. This allows SVM to find non-linear decision boundaries without ever computing the high-dimensional coordinates.

### Q4: When would you use L1 vs L2 regularization?
> L1 (Lasso) produces sparse models — drives some weights to exactly zero, performing implicit feature selection. Use when you suspect only a few features matter. L2 (Ridge) shrinks all weights smoothly, handles multicollinearity better. Use when all features contribute. ElasticNet combines both.

### Q5: How do embeddings capture semantic meaning?
> Word embeddings are learned by training on the distributional hypothesis: "words that appear in similar contexts have similar meanings." The model learns to predict surrounding words from a center word (Skip-gram). Over millions of training examples, words with similar usage patterns end up with similar weight vectors — which we call embeddings.

### Q6: What is the difference between Cosine Similarity and Dot Product?
> Cosine similarity measures the angle between vectors, ignoring magnitude. Dot product measures both angle and magnitude. When vectors are L2-normalized (unit length), cosine similarity == dot product. For text embeddings, cosine similarity is preferred as it's invariant to vector length.

### Q7: Why does attention in transformers scale by √dₖ?
> Without scaling, the dot products QKᵀ grow large as dₖ (key dimension) increases, pushing softmax into regions of very small gradients (vanishing gradients). Dividing by √dₖ keeps the variance stable at ~1, allowing gradients to flow well during training.

### Q8: What is RAG and when would you use it over fine-tuning?
> RAG retrieves relevant documents at inference time and includes them in the LLM's context. Use RAG when: knowledge changes frequently, you have private documents, you need citability, or you want to avoid retraining. Use fine-tuning when: you need to change the model's style/format/behavior, teach domain-specific reasoning patterns, or need very low latency (no retrieval step).

### Q9: What are common failure modes of RAG systems?
> (1) **Retrieval failure** — the right chunks aren't retrieved (fix: hybrid search, query rewriting, better chunking). (2) **Lost in the middle** — LLM ignores context in the middle of long inputs. (3) **Hallucination despite context** — LLM contradicts or ignores retrieved facts. (4) **Chunk boundary issues** — key context split across chunks (fix: overlap, parent-child chunking). (5) **Query-document mismatch** — query phrasing differs from document phrasing (fix: HyDE, query expansion).

### Q10: What is the difference between HNSW and IVF for vector search?
> **HNSW** (Hierarchical Navigable Small World) builds a layered graph connecting similar vectors. Queries traverse the graph from sparse (top) to dense (bottom) layers for efficient ANN search. **IVF** (Inverted File Index) clusters vectors, then at query time searches only the closest clusters. HNSW generally has better recall and query speed. IVF is more memory efficient and faster to build for very large datasets.

---

## Master Cheat Sheet

```
CLASSICAL ML QUICK REFERENCE
════════════════════════════════════════════════════════════════════
LINEAR REGRESSION:  ŷ = w₀ + Σwᵢxᵢ  |  Minimize MSE  |  Closed-form or GD
LOGISTIC REGRESS:   σ(z) = 1/(1+e⁻ᶻ) → P(class=1)  |  Minimize Log Loss
DECISION TREE:      Split on best Gini/Entropy  |  Interpretable  |  Overfits
RANDOM FOREST:      Bagging + Random Features  |  avg/vote  |  Best tabular default
SVM:                Max margin hyperplane  |  Kernel trick  |  Scale features!
KNN:                K nearest neighbors, vote/avg  |  Lazy  |  Scale features!
NAIVE BAYES:        P(class|features) ∝ P(class)ΠP(fᵢ|class)  |  Fast text
XGBOOST:            Sequential trees, each corrects residuals  |  Best perf
K-MEANS:            Minimize WCSS  |  Elbow for K  |  Scale features!
PCA:                Eigenvectors of covariance matrix  |  Max variance directions
════════════════════════════════════════════════════════════════════
REGULARIZATION:  L1=Lasso→sparse  |  L2=Ridge→shrink all  |  λ controls strength
METRICS:         Accuracy, Precision, Recall, F1, AUC-ROC (classification)
                 MAE, MSE, RMSE, R² (regression)
IMBALANCED:      Use Precision/Recall/F1, Stratified K-Fold, SMOTE, class weights
════════════════════════════════════════════════════════════════════

EMBEDDINGS QUICK REFERENCE
════════════════════════════════════════════════════════════════════
WHAT:       Dense vector capturing semantic meaning
WORD2VEC:   Skip-gram: center word → predict context | CBOW: context → center
SBERT:      BERT + Siamese network → sentence embeddings
SIMILARITY: Cosine (angle) | Dot product (angle+magnitude) | Euclidean (distance)
USE:        Semantic search, RAG, recommendations, clustering
════════════════════════════════════════════════════════════════════

GENAI QUICK REFERENCE
════════════════════════════════════════════════════════════════════
LLM:        Trained to predict next token  |  Pre-train → SFT → RLHF
ATTENTION:  Attention(Q,K,V) = softmax(QKᵀ/√dₖ)V  |  Each token attends to all
TEMP:       Low → deterministic | High → creative/random
PROMPTING:  Zero/Few-shot, Chain-of-Thought, ReAct, System Prompt
HALLUCINATION: Fluent + confident + WRONG  |  Fix: RAG, citations, grounding
════════════════════════════════════════════════════════════════════

RAG QUICK REFERENCE
════════════════════════════════════════════════════════════════════
WHY:        Private/fresh knowledge | Reduces hallucination | Citeable
PIPELINE:   Doc → Chunk → Embed → VectorDB (index)
            Query → Embed → Retrieve → Prompt → LLM (inference)
CHUNKING:   ~500-1000 tokens, 50-200 overlap, respect boundaries
RETRIEVAL:  Dense (semantic) | Sparse (BM25) | Hybrid (best) | Re-rank
VECTOR DB:  Pinecone, Qdrant, Weaviate, Chroma, pgvector
ADV RAG:    Query rewrite, HyDE, Multi-query, Parent-child, Metadata filter
EVAL:       Faithfulness, Answer Relevance, Context Precision (RAGAS)
════════════════════════════════════════════════════════════════════
RAG vs Fine-tune: RAG = new knowledge | Fine-tune = new skills/style
════════════════════════════════════════════════════════════════════
```

---

*Prepared for technical interviews — covers Classical ML + Embeddings + GenAI + RAG with intuitions, math, and practical wisdom.*
