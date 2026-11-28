# Greedy Method

## 1. Optimization Problems

An optimization problem is a problem in which we need to find the best solution among all feasible solutions.

The best solution may involve:

- Maximizing profit, output or efficiency.
- Minimizing cost, distance or time.

An optimization problem generally consists of:

1. **Objective Function:** The quantity that needs to be maximized or minimized.
2. **Constraints:** Conditions that a solution must satisfy.
3. **Feasible Solution:** Any solution that satisfies all the constraints.
4. **Optimal Solution:** The feasible solution that gives the best value of the objective function.

### Example

In the Knapsack Problem:

- Objective: Maximize total profit.
- Constraint: Total weight must not exceed the capacity.
- Decision: How much of each object should be selected?

---

## 2. Greedy Method

Greedy Method is an algorithm design strategy in which a solution is constructed step by step by selecting the best available choice at each stage.

A greedy algorithm makes a locally optimal choice with the expectation that these choices will lead to a globally optimal solution.

### General Characteristics

1. The problem is solved in stages.
2. At each stage, the best available choice is selected.
3. Once a choice is made, it is generally not reconsidered.
4. The solution must satisfy all given constraints.

### Greedy Strategy

```text
Greedy(problem)
{
    solution = empty

    while solution is not complete:
        select the best available choice

        if choice is feasible:
            include it in solution

    return solution
}
```

### Important Properties

A greedy algorithm gives an optimal solution when the problem satisfies the required greedy-choice property and optimal substructure.

- **Greedy-choice property:** A globally optimal solution can be obtained by making a suitable locally optimal choice at each step.
- **Optimal substructure:** An optimal solution contains optimal solutions to its subproblems.

A greedy choice does not guarantee an optimal solution for every optimization problem.

---

## 3. Fractional Knapsack Problem

In the Fractional Knapsack Problem, a set of objects is given, each having a profit and a weight.

The objective is to maximize the total profit without exceeding the capacity of the knapsack.

Unlike the 0/1 Knapsack Problem, fractions of objects are allowed.

### Mathematical Formulation

Let:

- \(p_i\) = Profit of object i
- \(w_i\) = Weight of object i
- \(x_i\) = Fraction of object i selected
- \(M\) = Capacity of knapsack

Objective:

\[
\text{Maximize } \sum_{i=1}^{n} p_i x_i
\]

Subject to:

\[
\sum_{i=1}^{n} w_i x_i \leq M
\]

And:

\[
0 \leq x_i \leq 1
\]

### Greedy Choice

Three possible approaches might be considered:

1. Select objects with minimum weight first.
2. Select objects with maximum profit first.
3. Select objects with the highest profit-to-weight ratio first.

The third approach gives the optimal solution for Fractional Knapsack.

\[
\text{Ratio}=\frac{\text{Profit}}{\text{Weight}}
\]

Objects are arranged in decreasing order of this ratio.

### Algorithm

1. Calculate the profit-to-weight ratio of every object.
2. Sort objects in decreasing order of ratio.
3. Select the complete object if it fits into the remaining capacity.
4. Otherwise, select the fraction that fits.
5. Stop when the knapsack becomes full.

### Example

Consider the following objects:

| Object | Profit | Weight | Profit/Weight |
|---|---:|---:|---:|
| 1 | 25 | 18 | 1.39 |
| 2 | 24 | 15 | 1.60 |
| 3 | 15 | 10 | 1.50 |

Knapsack capacity:

\[
M=20
\]

Arrange in decreasing ratio:

Object 2 → Object 3 → Object 1

Select Object 2 completely:

- Weight = 15
- Profit = 24
- Remaining capacity = 5

Select half of Object 3:

\[
x_3=\frac{5}{10}=0.5
\]

Profit obtained:

\[
15 \times 0.5=7.5
\]

Total profit:

\[
24+7.5=\boxed{31.5}
\]

### Complexity

Using a simple sorting algorithm:

- Sorting: \(O(n^2)\)
- Selecting objects: \(O(n)\)

Overall:

\[
O(n^2)
\]

With an efficient sorting algorithm, the complexity can be reduced to:

\[
O(n\log n)
\]

### Important Difference: Fractional vs 0/1 Knapsack

| Fractional Knapsack | 0/1 Knapsack |
|---|---|
| Fractions of objects allowed | Entire object selected or rejected |
| \(0 \leq x_i \leq 1\) | \(x_i \in \{0,1\}\) |
| Greedy ratio approach is optimal | Greedy ratio approach is not always optimal |
| Can be solved in O(n log n) using sorting | Commonly solved using Dynamic Programming |

---

## 4. Minimum Cost Spanning Tree

A Spanning Tree is a subgraph of a connected undirected graph that:

1. Contains all the vertices of the original graph.
2. Is connected.
3. Contains no cycles.
4. Has exactly \(V-1\) edges.

A graph may have multiple possible spanning trees.

### Minimum Spanning Tree (MST)

For a connected, weighted, undirected graph, a Minimum Spanning Tree is a spanning tree having the minimum possible sum of edge weights.

Objective:

\[
\text{Minimize } \sum \text{Edge Weights}
\]

Constraint:

The selected edges must form a spanning tree.

### Properties

- Contains all vertices.
- Contains exactly V-1 edges.
- Contains no cycles.
- Has minimum total edge weight.
- May not be unique if multiple edges have equal weights.

### Algorithms

Two commonly used greedy algorithms are:

1. Kruskal's Algorithm
2. Prim's Algorithm

---

## 5. Kruskal's Algorithm

Kruskal's Algorithm constructs a Minimum Spanning Tree by selecting edges in increasing order of their weights.

An edge is selected only if it does not form a cycle.

### Working

1. Sort all edges in increasing order of weight.
2. Select the minimum-weight edge.
3. Check whether adding it creates a cycle.
4. If no cycle is formed, include the edge in the MST.
5. Otherwise, discard it.
6. Continue until V-1 edges have been selected.

### Cycle Detection Using Disjoint Sets

Disjoint Sets maintain groups of vertices.

Two operations are used:

**Find(x):**

Returns the representative of the set containing x.

**Union(x,y):**

Combines the sets containing x and y.

If:

\[
Find(u)=Find(v)
\]

then u and v are already connected, so adding the edge would create a cycle.

Otherwise, the edge can be selected and the two sets can be combined.

### Example

Consider the graph used in the implementation:

| Edge | Weight |
|---|---:|
| 1–2 | 28 |
| 1–6 | 10 |
| 2–3 | 16 |
| 2–7 | 14 |
| 3–4 | 12 |
| 4–5 | 22 |
| 4–7 | 18 |
| 5–6 | 25 |
| 5–7 | 24 |

The selected edges are:

| Selected Edge | Weight |
|---|---:|
| 1–6 | 10 |
| 3–4 | 12 |
| 2–7 | 14 |
| 2–3 | 16 |
| 4–5 | 22 |
| 5–6 | 25 |

Total minimum cost:

\[
10+12+14+16+22+25=\boxed{99}
\]

### Complexity

With the simple repeated minimum-edge scan used in the implementation:

- At most V-1 edges are selected.
- Each iteration scans all E edges.

Therefore:

\[
O(VE)
\]

With sorting and an efficient Disjoint Set implementation:

\[
O(E\log E)
\]

---

## 6. Prim's Algorithm

Prim's Algorithm constructs an MST by starting from any vertex and repeatedly adding the minimum-weight edge that connects the current tree to a vertex outside it.

Unlike Kruskal's Algorithm, Prim's Algorithm grows a single connected tree throughout the process.

### Working

1. Select a starting vertex.
2. Mark it as selected.
3. Find the minimum-cost edge connecting a selected vertex to an unselected vertex.
4. Include that edge and the new vertex in the MST.
5. Update the minimum connection cost of the remaining vertices.
6. Repeat until all vertices are included.

### The near[] Array

In the adjacency-matrix implementation:

- `near[i]` stores the selected vertex closest to vertex i.
- If `near[i] = u`, then the current minimum connection cost of i is `cost[i][u]`.
- After adding a new vertex, update `near[]` whenever a cheaper connection becomes available.

### Example

Using the same graph as Kruskal's Algorithm, starting from vertex 1:

Selected edges:

1. 1–6 = 10
2. 6–5 = 25
3. 5–4 = 22
4. 4–3 = 12
5. 3–2 = 16
6. 2–7 = 14

Total cost:

\[
10+25+22+12+16+14=\boxed{99}
\]

The order of selected edges can differ from Kruskal's Algorithm, but the minimum total cost is the same.

### Complexity

Using an adjacency matrix and the `near[]` array:

\[
\boxed{O(V^2)}
\]

---

## 7. Kruskal's vs Prim's Algorithm

| Feature | Kruskal's | Prim's |
|---|---|---|
| Approach | Select minimum edges globally | Grow one connected tree |
| Starting point | No starting vertex required | Starts from a vertex |
| Cycle detection | Disjoint Sets | Avoided using selected vertices |
| Common representation | Edge list | Adjacency matrix |
| Complexity in our implementation | O(VE) | O(V²) |
| Suitable for | Often sparse graphs | Often dense graphs |

Both algorithms find a Minimum Spanning Tree of a connected, weighted, undirected graph.

---

## 8. Single Source Shortest Path

The Single Source Shortest Path problem involves finding the minimum distance from one specified source vertex to every other vertex in a weighted graph.

Objective:

Minimize the total distance from the source to each destination.

Constraint:

The path must follow the edges of the graph.

### Dijkstra's Algorithm

Dijkstra's Algorithm is a greedy algorithm used to find shortest paths from a single source vertex to all other vertices in a graph with **non-negative edge weights**.

### Important Concept: Relaxation

Relaxation is the process of checking whether a shorter path to a vertex can be obtained through another vertex.

Suppose:

- `dist[u]` = Current shortest known distance from source to u.
- `cost[u][v]` = Weight of the edge from u to v.
- `dist[v]` = Current shortest known distance to v.

If:

\[
dist[u]+cost[u][v]<dist[v]
\]

then update:

\[
dist[v]=dist[u]+cost[u][v]
\]

### Working

1. Initialize the distance of the source vertex to 0.
2. Initialize distances of other vertices using their direct edge weights from the source. If no direct edge exists, use infinity.
3. Select the unvisited vertex having the minimum distance.
4. Mark it as visited.
5. Relax all its adjacent unvisited vertices.
6. Repeat until all reachable vertices have been visited.

### Example

Consider the following weighted graph:

| Edge | Weight |
|---|---:|
| 1–2 | 10 |
| 1–4 | 5 |
| 2–3 | 1 |
| 2–4 | 2 |
| 3–5 | 4 |
| 4–2 | 3 |
| 4–3 | 9 |
| 4–5 | 2 |
| 5–1 | 7 |
| 5–3 | 6 |

Take vertex 1 as the source.

Initial distances:

| Vertex | Distance |
|---|---:|
| 1 | 0 |
| 2 | 10 |
| 3 | ∞ |
| 4 | 5 |
| 5 | ∞ |

After processing vertex 4:

- Distance to vertex 2 becomes 8.
- Distance to vertex 3 becomes 14.
- Distance to vertex 5 becomes 7.

After processing vertex 5:

- Distance to vertex 3 becomes 13.

After processing vertex 2:

- Distance to vertex 3 becomes 9.

Final shortest distances:

| Vertex | Shortest Distance from 1 |
|---|---:|
| 1 | 0 |
| 2 | 8 |
| 3 | 9 |
| 4 | 5 |
| 5 | 7 |

### Complexity

Using an adjacency matrix:

- Selecting the minimum-distance vertex: O(V)
- Updating adjacent vertices: O(V)
- Repeated for V vertices.

Therefore:

\[
\boxed{O(V^2)}
\]

Using an adjacency list and a priority queue, it can be implemented in approximately:

\[
O((V+E)\log V)
\]

### Limitations

- Dijkstra's Algorithm does not work correctly with negative edge weights.
- It finds shortest paths from one source, not necessarily all-pairs shortest paths.
- Unreachable vertices retain infinite distance.

---

## 9. Optimal Merge Pattern

Optimal Merge Pattern is a greedy algorithm used to minimize the total cost of merging multiple files or sorted lists.

The cost of merging two files is equal to the sum of their sizes.

The objective is to minimize the total cost of all merges.

### Greedy Choice

Always select the two files having the smallest sizes and merge them first.

The merged file is then inserted back into the collection.

Repeat until only one file remains.

### Example

Consider four files:

\[
5,\ 10,\ 20,\ 30
\]

**First Merge:**

\[
5+10=15
\]

Remaining files:

\[
15,\ 20,\ 30
\]

**Second Merge:**

\[
15+20=35
\]

Remaining files:

\[
30,\ 35
\]

**Third Merge:**

\[
30+35=65
\]

Total cost:

\[
15+35+65=\boxed{115}
\]

### Algorithm

1. Insert all file sizes into a Min Heap.
2. Remove the two smallest elements.
3. Add their sum to the total cost.
4. Insert the merged size back into the heap.
5. Repeat until only one element remains.

### Complexity

Using a Min Heap:

- Building the heap: O(n)
- Each merge requires two removals and one insertion.
- There are n-1 merges.

Therefore:

\[
\boxed{O(n\log n)}
\]

---

## 10. Complexity Comparison

| Algorithm | Problem | Time Complexity in our implementation |
|---|---|---|
| Fractional Knapsack | Maximize profit | O(n²) |
| Kruskal's Algorithm | Minimum Spanning Tree | O(VE) |
| Prim's Algorithm | Minimum Spanning Tree | O(V²) |
| Dijkstra's Algorithm | Single Source Shortest Path | O(V²) |
| Optimal Merge Pattern | Minimize merging cost | O(n log n) |

## 11. Important Points

1. Greedy Method makes the best available local choice at every stage.
2. A greedy algorithm is not guaranteed to be optimal for every optimization problem.
3. Fractional Knapsack uses the profit-to-weight ratio.
4. Fractional Knapsack allows partial selection of objects.
5. Kruskal selects edges in increasing order of weight.
6. Disjoint Sets are used in Kruskal to detect cycles.
7. Prim grows a single connected tree using the minimum connecting edge.
8. Both Kruskal and Prim produce a Minimum Spanning Tree.
9. Dijkstra finds shortest paths from one source and requires non-negative edge weights.
10. Relaxation updates a vertex's distance when a shorter path is found.
11. Optimal Merge Pattern repeatedly combines the two smallest files.
12. A Min Heap is useful when repeatedly selecting the smallest elements.