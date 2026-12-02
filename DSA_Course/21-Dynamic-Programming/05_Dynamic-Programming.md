# Dynamic Programming

## 1. Introduction

Dynamic Programming (DP) is an algorithm design technique used to solve problems by breaking them into smaller overlapping subproblems and storing their results so that they are not calculated repeatedly.

It is particularly useful for problems involving optimization, counting and decision-making.

### Why Dynamic Programming?

Consider the Fibonacci sequence:

\[
F(n)=F(n-1)+F(n-2)
\]

A simple recursive implementation repeatedly calculates the same Fibonacci values.

For example, while calculating F(5), F(3) and F(2) are calculated multiple times.

Dynamic Programming stores the results of these calculations and reuses them whenever required.

### Two Important Properties

**1. Overlapping Subproblems**

The same smaller subproblems occur repeatedly during the execution of a recursive algorithm.

**2. Optimal Substructure**

An optimal solution to a problem can be constructed using optimal solutions to its subproblems.

Both properties are important when identifying problems suitable for Dynamic Programming.

---

## 2. Approaches to Dynamic Programming

There are two main approaches.

### A. Memoization (Top-Down Approach)

Memoization uses recursion along with storage.

1. Solve the problem recursively.
2. Before calculating a subproblem, check whether its result is already stored.
3. If it is stored, return the result.
4. Otherwise, calculate it and store the answer.

Characteristics:

- Uses recursion.
- Starts with the original problem.
- Calculates only the required subproblems.
- Requires additional memory for storing results and the recursion stack.

### B. Tabulation (Bottom-Up Approach)

Tabulation solves smaller subproblems first and uses their results to solve larger problems.

1. Create a DP table.
2. Initialize the base cases.
3. Fill the table in an appropriate order.
4. Obtain the final answer from the required table entry.

Characteristics:

- Usually uses iteration.
- Does not require recursion.
- Solves subproblems in an order that ensures their dependencies are already calculated.
- Avoids recursion stack overhead.

### Memoization vs Tabulation

| Memoization | Tabulation |
|---|---|
| Top-down | Bottom-up |
| Uses recursion | Uses iteration |
| Calculates required states | Usually fills all states |
| Uses recursion stack | No recursion stack |
| Results stored during recursion | Table filled in order |

Both approaches avoid repeated computation and can significantly improve the efficiency of recursive algorithms.

---

## 3. 0/1 Knapsack Problem

The 0/1 Knapsack Problem is an optimization problem in which a set of objects is given, each having a weight and a profit.

The objective is to maximize the total profit without exceeding the capacity of the knapsack.

Unlike Fractional Knapsack, an object cannot be divided.

Each object has only two choices:

- Include the object completely.
- Exclude the object completely.

### Mathematical Formulation

Let:

- \(w_i\) = Weight of object i
- \(p_i\) = Profit of object i
- \(W\) = Knapsack capacity
- \(x_i\) = Selection variable

Objective:

\[
\text{Maximize } \sum_{i=1}^{n}p_ix_i
\]

Subject to:

\[
\sum_{i=1}^{n}w_ix_i\leq W
\]

Where:

\[
x_i\in\{0,1\}
\]

### Recursive Formulation

Let:

\[
K(n,W)
\]

represent the maximum profit obtainable using the first n objects with capacity W.

There are two possibilities.

**Case 1: Object can fit**

If:

\[
w_n\leq W
\]

Then we have two choices:

1. Include the object.
2. Exclude the object.

\[
K(n,W)=\max
\begin{cases}
p_n+K(n-1,W-w_n)\\
K(n-1,W)
\end{cases}
\]

**Case 2: Object cannot fit**

If:

\[
w_n>W
\]

Then the object must be excluded:

\[
K(n,W)=K(n-1,W)
\]

Base conditions:

\[
K(0,W)=0
\]

\[
K(n,0)=0
\]

### Example

Consider four objects:

| Object | Weight | Profit |
|---|---:|---:|
| 1 | 2 | 1 |
| 2 | 3 | 2 |
| 3 | 4 | 5 |
| 4 | 5 | 6 |

Knapsack capacity:

\[
W=8
\]

Possible optimal selection:

- Object 2: Weight 3, Profit 2
- Object 4: Weight 5, Profit 6

Total weight:

\[
3+5=8
\]

Maximum profit:

\[
2+6=\boxed{8}
\]

### 0/1 Knapsack Using Memoization

The recursive solution is modified by storing calculated results in a 2D array.

\[
memo[n][W]
\]

Before calculating a state, check whether its value has already been computed.

If it has, return the stored value.

Otherwise, calculate the result using the recursive relation and store it.

### 0/1 Knapsack Using Tabulation

Create a 2D table:

\[
dp[n+1][W+1]
\]

Here, `dp[i][w]` represents the maximum profit using the first i objects with capacity w.

Initialization:

\[
dp[0][w]=0
\]

\[
dp[i][0]=0
\]

Transition:

If the current object fits:

\[
dp[i][w]=\max
\begin{cases}
p_i+dp[i-1][w-w_i]\\
dp[i-1][w]
\end{cases}
\]

Otherwise:

\[
dp[i][w]=dp[i-1][w]
\]

Final answer:

\[
dp[n][W]
\]

### Complexity Analysis

| Approach | Time Complexity | Auxiliary Space |
|---|---|---|
| Recursion | O(2^n) | O(n) stack |
| Memoization | O(nW) | O(nW) + stack |
| Tabulation | O(nW) | O(nW) |

The recursive approach may calculate the same subproblems multiple times, while memoization and tabulation calculate each state only once.

---

## 4. Matrix Chain Multiplication (MCM)

Matrix Chain Multiplication is an optimization problem in which we are given a sequence of matrices and need to find the most efficient order of multiplication.

The objective is to minimize the total number of scalar multiplications.

### Important Property of Matrix Multiplication

Matrix multiplication is associative:

\[
(A_1A_2)A_3=A_1(A_2A_3)
\]

However, the number of scalar multiplications can differ depending on the order.

For matrices:

\[
A_{p\times q}\times B_{q\times r}
\]

The resulting matrix has dimensions:

\[
p\times r
\]

The number of scalar multiplications required is:

\[
pqr
\]

### Example

Consider three matrices:

\[
A_1=10\times20
\]

\[
A_2=20\times30
\]

\[
A_3=30\times40
\]

**Method 1:**

\[
(A_1A_2)A_3
\]

First multiplication:

\[
10\times20\times30=6000
\]

Resulting matrix: 10 × 30

Second multiplication:

\[
10\times30\times40=12000
\]

Total:

\[
6000+12000=\boxed{18000}
\]

**Method 2:**

\[
A_1(A_2A_3)
\]

First multiplication:

\[
20\times30\times40=24000
\]

Resulting matrix: 20 × 40

Second multiplication:

\[
10\times20\times40=8000
\]

Total:

\[
24000+8000=\boxed{32000}
\]

Therefore, the first order is more efficient.

### Recursive Formulation

Let:

\[
M(i,j)
\]

represent the minimum number of scalar multiplications required to multiply matrices from \(A_i\) to \(A_j\).

Base condition:

\[
M(i,i)=0
\]

For every possible split point k:

\[
M(i,j)=\min_{i\leq k<j}
\left[
M(i,k)+M(k+1,j)+p_{i-1}p_kp_j
\right]
\]

Here:

- \(M(i,k)\) = Cost of multiplying the left chain.
- \(M(k+1,j)\) = Cost of multiplying the right chain.
- \(p_{i-1}p_kp_j\) = Cost of multiplying the two resulting matrices.

### Memoization

The recursive solution is improved by storing calculated values in a 2D table.

\[
memo[i][j]
\]

If a state has already been calculated, its stored value is returned instead of recalculating it.

### Tabulation

Create a 2D DP table:

\[
dp[i][j]
\]

Initialization:

\[
dp[i][i]=0
\]

Fill the table according to increasing chain length:

1. Consider chains of length 2.
2. Consider chains of length 3.
3. Continue until the entire chain is considered.
4. For every chain, try all possible split points.

Final answer:

\[
dp[1][n]
\]

### Complexity Analysis

| Approach | Time Complexity | Auxiliary Space |
|---|---|---|
| Recursion | Exponential | O(n) stack |
| Memoization | O(n³) | O(n²) + stack |
| Tabulation | O(n³) | O(n²) |

---

## 5. Longest Common Subsequence (LCS)

The Longest Common Subsequence problem involves finding the longest sequence of characters that appears in two given strings in the same relative order.

The characters do not need to be adjacent.

### Subsequence vs Substring

**Subsequence:** Characters appear in the same relative order but may not be consecutive.

**Substring:** Characters must be consecutive.

Example:

String:

`ABCDEF`

Possible subsequence:

`ACE`

Possible substring:

`BCD`

### Example

Consider:

\[
X=ABCBDAB
\]

\[
Y=BDCABA
\]

One possible Longest Common Subsequence is:

\[
LCS=BDAB
\]

Length:

\[
\boxed{4}
\]

There may be multiple LCS strings of the same maximum length.

### Recursive Formulation

Let:

\[
LCS(m,n)
\]

represent the length of the LCS of the first m characters of X and the first n characters of Y.

**Case 1: Last characters match**

If:

\[
X[m-1]=Y[n-1]
\]

Then:

\[
LCS(m,n)=1+LCS(m-1,n-1)
\]

**Case 2: Last characters do not match**

Then:

\[
LCS(m,n)=\max
\begin{cases}
LCS(m-1,n)\\
LCS(m,n-1)
\end{cases}
\]

Base conditions:

\[
LCS(0,n)=0
\]

\[
LCS(m,0)=0
\]

### Memoization

Store the result of each calculated state in a 2D array:

\[
memo[m][n]
\]

If the state has already been calculated, return its stored result.

Otherwise, calculate it using the recursive relation and store it.

### Tabulation

Create a 2D DP table:

\[
dp[m+1][n+1]
\]

Initialization:

\[
dp[0][j]=0
\]

\[
dp[i][0]=0
\]

Transition:

If characters match:

\[
dp[i][j]=1+dp[i-1][j-1]
\]

Otherwise:

\[
dp[i][j]=\max(dp[i-1][j],dp[i][j-1])
\]

Final answer:

\[
dp[m][n]
\]

The actual LCS string can also be reconstructed by moving backwards through the table.

### Complexity Analysis

| Approach | Time Complexity | Auxiliary Space |
|---|---|---|
| Recursion | Exponential | O(m+n) stack |
| Memoization | O(mn) | O(mn) + stack |
| Tabulation | O(mn) | O(mn) |

---

## 6. Maximum Subarray Sum

The Maximum Subarray Sum problem involves finding a contiguous subarray having the maximum possible sum.

A subarray consists of consecutive elements of an array.

### Example

Consider:

\[
A=[-2,-3,4,-1,-2,1,5,-3]
\]

The maximum-sum subarray is:

\[
[4,-1,-2,1,5]
\]

Sum:

\[
4-1-2+1+5=\boxed{7}
\]

### A. Brute Force Approach

Consider every possible subarray and calculate its sum.

For every starting index i:

1. Consider every ending index j.
2. Calculate the sum of elements from i to j.
3. Update the maximum sum.

The straightforward implementation recalculates each subarray sum from the beginning.

Time complexity:

\[
O(n^3)
\]

### B. Improved Approach

Instead of recalculating the sum of every subarray, maintain a running sum.

For every starting index i:

1. Initialize sum = 0.
2. Extend the ending index j.
3. Add the next element to the running sum.
4. Update the maximum sum.

This reduces the time complexity to:

\[
O(n^2)
\]

### C. Dynamic Programming Approach

Define:

\[
dp[i]
\]

as the maximum sum of a subarray ending exactly at index i.

There are two possibilities:

1. Start a new subarray from the current element.
2. Extend the previous maximum-sum subarray.

Therefore:

\[
dp[i]=\max(A[i],dp[i-1]+A[i])
\]

Base condition:

\[
dp[0]=A[0]
\]

The final answer is:

\[
\max(dp[0],dp[1],\ldots,dp[n-1])
\]

Time complexity:

\[
O(n)
\]

Space complexity:

\[
O(n)
\]

### D. Kadane's Algorithm

Kadane's Algorithm is an optimized implementation of the same DP recurrence.

Instead of storing the entire DP array, only the previous maximum subarray sum is maintained.

Initialize:

\[
currentSum=maxSum=A[0]
\]

For every subsequent element:

\[
currentSum=\max(A[i],currentSum+A[i])
\]

Then update:

\[
maxSum=\max(maxSum,currentSum)
\]

The final `maxSum` is the maximum subarray sum.

Time complexity:

\[
O(n)
\]

Auxiliary space:

\[
O(1)
\]

**Important:** Initializing with the first array element ensures that the algorithm also works correctly when all elements are negative.

### E. Divide and Conquer Approach

Divide the array into two halves.

The maximum subarray must belong to one of three categories:

1. Entirely in the left half.
2. Entirely in the right half.
3. Crossing the midpoint.

Calculate all three possibilities and return their maximum.

\[
MaxSum=\max(Left,Right,Crossing)
\]

The crossing sum is calculated by finding:

- Maximum suffix sum of the left half.
- Maximum prefix sum of the right half.

Then:

\[
Crossing=LeftSuffix+RightPrefix
\]

The recurrence is:

\[
T(n)=2T(n/2)+O(n)
\]

Using the Master Theorem:

\[
T(n)=O(n\log n)
\]

Auxiliary recursion space:

\[
O(\log n)
\]

### Complexity Comparison

| Approach | Time Complexity | Auxiliary Space |
|---|---|---|
| Brute Force | O(n³) | O(1) |
| Improved | O(n²) | O(1) |
| DP | O(n) | O(n) |
| Kadane's Algorithm | O(n) | O(1) |
| Divide and Conquer | O(n log n) | O(log n) |

---

## 7. Overall Comparison

| Problem | Technique | Time Complexity |
|---|---|---|
| 0/1 Knapsack | Memoization / Tabulation | O(nW) |
| Matrix Chain Multiplication | Memoization / Tabulation | O(n³) |
| Longest Common Subsequence | Memoization / Tabulation | O(mn) |
| Maximum Subarray Sum | Kadane's Algorithm | O(n) |
| Maximum Subarray Sum | Divide and Conquer | O(n log n) |

## 8. Important Points

1. Dynamic Programming stores solutions to subproblems to avoid repeated calculations.
2. Overlapping subproblems and optimal substructure are important DP properties.
3. Memoization is a top-down approach using recursion.
4. Tabulation is a bottom-up approach using iteration.
5. 0/1 Knapsack allows an object to be either selected or rejected.
6. Matrix Chain Multiplication minimizes scalar multiplication cost by finding the best parenthesization.
7. LCS finds the longest common subsequence, not necessarily a substring.
8. Maximum Subarray Sum deals with contiguous elements.
9. Kadane's Algorithm is an optimized DP solution for Maximum Subarray Sum.
10. Divide and Conquer solves the Maximum Subarray Sum problem in O(n log n).