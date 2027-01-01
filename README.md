# Algorithms in C++

Nineteen classic algorithms, written to be read, each with its running time and tests.

They began as team coursework in 2021 and 2022. **This version is a 2027 rewrite** that corrects mistakes and turns separate programs into one small library.

| File | What is inside |
| --- | --- |
| [`sorting.h`](src/sorting.h) | Insertion sort, counting inversions with merge sort, k-th smallest |
| [`hashing.h`](src/hashing.h) | Pairs with a sum, first repeated value, grouping, joining two tables |
| [`skip_list.h`](src/skip_list.h) | A linked list with fast lanes |
| [`rank_tree.h`](src/rank_tree.h) | An AVL tree that knows each value's position |
| [`graphs.h`](src/graphs.h) | Prim, Kruskal, Dijkstra with the route |
| [`greedy.h`](src/greedy.h) | Activity selection, police and thieves, job planning, Huffman coding |
| [`dynamic.h`](src/dynamic.h) | Best sum without neighbours, matrix chain, fewest removals, Ackermann |

## How much does a better algorithm save?

Two ways to count how many pairs of numbers are in the wrong order. Times are in milliseconds, from one run of the demo:

| Numbers | Insertion sort, O(n²) | Merge sort, O(n log n) |
| --- | --- | --- |
| 10,000 | 9 | 0.8 |
| 20,000 | 39 | 1.6 |
| 40,000 | 149 | 3.8 |
| 80,000 | 601 | 7.2 |

Doubling the list makes the first one about four times slower, and the second only about twice.

Finding one value among 100,000 sorted ones takes about 50,000 steps in a plain linked list, 18 in the skip list, and at most 17 in the AVL tree.

## Run it

Needs a C++17 compiler, such as g++.

```
g++ -std=c++17 tests/tests.cpp -o tests_run && ./tests_run
g++ -std=c++17 -O2 src/demo.cpp -o demo && ./demo
```

Each header works on its own, so you can copy one into another project:

```cpp
#include "src/graphs.h"

Graph cities{3, {{0, 1, 100}, {0, 2, 200}, {1, 2, 50}}};
Route route = shortestPath(cities, 2, 0);   // length 150, path 2 1 0
```

## How it is tested

Many tests compare the fast answer with a slow and obvious one on hundreds of random inputs. For example, Dijkstra is checked against Floyd-Warshall, and the police and thieves answer against trying every possibility.

## What was corrected in 2027

- **Police and thieves:** it compared counters instead of positions. It was wrong in 46 of 128 small cases.
- **Job planning, Prim and matrix chain:** these three did not compile with g++. Matrix chain also wrote outside its array.
- **Kruskal:** it read outside its list when the graph was not connected. Now it says so.
- **Dijkstra:** finished vertices were never marked, so the same work was repeated.
- **Joining tables:** the original only stored the numbers in a hash table. Now it really joins.

The assignments and original answers are in [`original_2021`](original_2021).
