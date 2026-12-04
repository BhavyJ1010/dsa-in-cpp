# Backtracking

## 1. Introduction

Backtracking is an algorithmic technique used to solve problems by building a solution incrementally and abandoning a path whenever it cannot lead to a valid solution.

It is based on recursion and systematic trial and error.

The general process is:

1. Choose a possible option.
2. Check whether the choice is valid.
3. If valid, proceed to the next step recursively.
4. If it leads to an invalid state or dead end, undo the choice.
5. Try another available option.

The process continues until a solution is found or all possibilities have been explored.

## 2. Brute Force vs Backtracking

### Brute Force

Brute Force tries all possible candidates and checks which ones satisfy the required conditions.

It does not necessarily stop exploring a candidate as soon as it becomes clear that it cannot produce a valid solution.

### Backtracking

Backtracking improves the search by rejecting invalid partial solutions as early as possible.

Instead of exploring every possible combination, it eliminates branches that cannot lead to a valid answer.

| Brute Force | Backtracking |
|---|---|
| Explores possible candidates | Explores candidates systematically |
| May examine invalid paths completely | Stops invalid paths early |
| Can perform unnecessary work | Prunes unnecessary search |
| Often has high time complexity | Can reduce practical search time |

Backtracking does not always improve the worst-case time complexity. Some problems still require exponential time.

## 3. General Backtracking Algorithm

A general recursive structure is:

1. Check whether the current state represents a complete solution.
2. If it does, process or print the solution.
3. Otherwise, consider all possible choices.
4. For every valid choice:
   - Make the choice.
   - Recursively solve the remaining problem.
   - Undo the choice.

The last step is called **backtracking**.

## 4. State Space Tree

A State Space Tree represents all possible choices during the execution of a backtracking algorithm.

- Root: Initial state of the problem.
- Internal nodes: Partial solutions.
- Edges: Choices made at each step.
- Leaf nodes: Complete solutions or dead ends.

Backtracking explores this tree and prunes branches that cannot produce valid solutions.

## 5. Bounding Function

A Bounding Function is used to determine whether a partial solution is worth exploring further.

If a partial solution cannot lead to a valid or better final solution, that branch is rejected.

For example, in the N-Queens problem, if placing a queen causes it to attack an already placed queen, that position is rejected immediately.

This prevents unnecessary recursive calls.

Bounding is especially useful in optimization and constraint-based problems.

## 6. N-Queens Problem

The N-Queens problem requires placing N queens on an N × N chessboard such that no two queens attack each other.

A queen can attack another queen if they are in:
- The same row.
- The same column.
- The same diagonal.

### Backtracking Approach

1. Start from the first row.
2. Try placing a queen in each column.
3. Check whether the position is safe.
4. If safe, place the queen and move to the next row.
5. If no valid position exists, return to the previous row and move its queen.
6. Continue until all N queens are placed.

Placing one queen per row automatically prevents row conflicts.

## 7. Permutation Problem

A permutation is an arrangement of elements in a particular order.

For N distinct elements, the total number of permutations is:

N!

For example, permutations of {1, 2, 3} are:

- 123
- 132
- 213
- 231
- 312
- 321

### Backtracking Approach

1. Select an unused element.
2. Add it to the current arrangement.
3. Mark it as used.
4. Recursively select the next element.
5. Once the arrangement is complete, print it.
6. Remove the last element and mark it unused.

A Bounding Function can reject choices that cannot lead to a valid arrangement.

For example, when generating unique permutations of a string containing repeated characters, duplicate choices at the same recursion level can be skipped.

## 8. Rat in a Maze

The Rat in a Maze problem consists of an N × N maze.

- 1 represents an open cell.
- 0 represents a blocked cell.

The rat starts at the top-left cell and must reach the bottom-right cell.

### Backtracking Approach

1. Start at position (0, 0).
2. Check whether the current cell is valid.
3. Mark the cell as visited.
4. Explore possible directions.
5. If the destination is reached, print the path.
6. If a path reaches a dead end, return to the previous cell and try another direction.
7. Unmark the current cell before returning.

A visited array prevents infinite cycles.

## 9. Sudoku Solver

Sudoku is a 9 × 9 puzzle in which empty cells must be filled with digits from 1 to 9.

The following conditions must be satisfied:

1. Every row must contain digits 1 to 9 without repetition.
2. Every column must contain digits 1 to 9 without repetition.
3. Every 3 × 3 subgrid must contain digits 1 to 9 without repetition.

### Backtracking Approach

1. Find an empty cell.
2. Try digits from 1 to 9.
3. Check whether the digit is valid in its row, column and 3 × 3 subgrid.
4. If valid, place the digit.
5. Recursively solve the remaining puzzle.
6. If the puzzle cannot be completed, remove the digit and try another one.
7. If no empty cells remain, the Sudoku is solved.

## 10. Important Points

- Backtracking is based on recursion and trial and error.
- It builds solutions incrementally.
- Invalid partial solutions are rejected early.
- A State Space Tree represents the search process.
- A Bounding Function helps prune unpromising branches.
- Backtracking is used in N-Queens, permutations, Rat in a Maze and Sudoku.
- Backtracking can still have exponential worst-case time complexity.