# Self - DSA

A daily log of Data Structures & Algorithms practice in C++. Each session's work is saved as a single `.cpp` file named after the date it was solved, so the repo doubles as a running journal of what was practiced and when.

## File naming

Files follow an `MMDDYY.cpp` pattern, e.g. [100726.cpp](100726.cpp) was written on October 7, 2026. Files are self-contained — one `#include<bits/stdc++.h>` per file with all helper structures and functions for that day's problems, typically exercised via `main()`.

Compiled binaries (`*.exe`) are build artifacts and are git-ignored, along with `.vscode/`.

## Topics covered

Problems span core interview/competitive-programming DSA topics, including:

- **Arrays & strings** — two pointers, sliding window, prefix sums, sorting
- **Recursion & backtracking**
- **Linked lists**
- **Trees & BSTs** — traversals, balanced BST construction, counting unique BSTs (Catalan DP) and generating all unique BSTs with memoisation
- **Graphs** — BFS/DFS, Union-Find / Disjoint Set, adjacency-matrix triangle search (minimum degree of a connected trio), all paths source to target, number of enclaves, Floyd-Warshall (find the city), Union-Find on grids (making a large island, most stones removed, number of islands, accounts merge, redundant connection), multi-source BFS (pacific atlantic water flow, rotting oranges, 01 matrix, highest peak, shortest path in a binary matrix), topological sort (course schedule I/II), Dijkstra (network delay time, path with minimum effort, cheapest flights within k stops), word ladder (BFS), minimum spanning tree via Kruskal + Union-Find (min cost to connect all points), bipartite check (DFS colouring), Eulerian path (reconstruct itinerary, Hierholzer), BFS over bitmask state (shortest path visiting all nodes), critical connections (bridges via Tarjan's tin/low), max area of island (Union-Find, DFS and BFS variants), flood fill, surrounded regions (border DFS marking), and number of provinces (Union-Find, DFS and BFS variants)
- **Stacks & monotonic stacks** — next/previous smaller element, largest rectangle in a histogram
- **Heaps & priority queues** — including greedy max-heap problems (minimum number of refueling stops)
- **Dynamic programming** — including string DP (e.g. edit distance), path DP (e.g. min side jumps), unbounded knapsack / rod cutting, and the LCS family (longest common subsequence/substring, shortest common supersequence, min insertions/deletions), distinct subsequences, wildcard matching, stock buy/sell (up to k transactions, with cooldown, with transaction fee), longest increasing subsequence (brute force, 2D/1D DP, LIS reconstruction and the O(n log n) binary-search approach), largest divisible subset, longest string chain, longest bitonic subsequence, number of LIS, and interval DP (matrix chain multiplication, minimum cost to cut a stick, burst balloons, boolean parenthesization, minimum score triangulation of a polygon, minimum cost tree from leaf values in O(n^4) and O(n^3) variants), partition DP (palindrome partitioning II, partition array for maximum sum, largest sum of averages), matrix DP (count square submatrices, maximal rectangle), knapsack-style DP (painting walls with a paid and a free painter, profitable schemes with 3D and space-optimised 2D variants), frog jump (memoised DP over stone and last jump), regular expression matching, interleaving strings, word break, Russian doll envelopes (sort + LIS), longest pair chain, tree DP (house robber III), and K inverse pairs (permutation brute force with bitmask, 2D/1D DP and prefix-sum-optimised 2D/1D variants), unique binary search trees (Catalan-number DP), and the game DP "Can I Win" (bitmask memoisation), with both 2D and space-optimised 1D variants, plus bitmask DP over rows/people/skills (maximum students taking an exam in 2D and 1D variants, number of ways to wear different hats, smallest sufficient team in brute-force, memoised and bottom-up tabulated forms with team reconstruction), and minimum incompatibility (partition into k subsets via valid-subset masks), and number of ways to form a target string from a dictionary (memoised and optimised variants)
- **Fenwick Tree (BIT) & Segment Tree** — range sum/max queries and updates
- **Bit manipulation & bitmasking** — including bitmask DP (partition to k equal sum subsets, beautiful arrangement via backtracking and mask DP, Can I Win game state memoisation, maximum students taking an exam, number of ways to wear different hats, smallest sufficient team, minimum incompatibility)
- **Hashing & math**
- **Tries**

## Status

Not every file holds a finished solution — some are skeleton stubs (just `main()`, or an empty file such as [102326.cpp](102326.cpp)) reserved for a topic that hasn't been tackled yet, and a few have a function left unimplemented (e.g. `cutRod` in [092826.cpp](092826.cpp), `numDistinct` in [100626.cpp](100626.cpp), later implemented in [100726.cpp](100726.cpp), `maxCoins` in [101526.cpp](101526.cpp), later implemented in [101626.cpp](101626.cpp), `parseBoolExpr` in [101826.cpp](101826.cpp), `paintWalls` in [102526.cpp](102526.cpp), later implemented in [102626.cpp](102626.cpp), and `mctFromLeafValues` in an early [102826.cpp](102826.cpp), later implemented there and in [102926.cpp](102926.cpp), and `countArrangement` (beautiful arrangement) in [103026.cpp](103026.cpp), later implemented in [103126.cpp](103126.cpp), and `kInversePairs` in [110226.cpp](110226.cpp), [110326.cpp](110326.cpp) and [110426.cpp](110426.cpp), later implemented in [112126.cpp](112126.cpp) (brute force) and [112226.cpp](112226.cpp) (DP)), and `maxStudents` in [112426.cpp](112426.cpp), later implemented in [112926.cpp](112926.cpp) (which also leaves `allPathsSourceTarget` unimplemented), and `smallestSufficientTeam` in [120426.cpp](120426.cpp), later implemented in [120526.cpp](120526.cpp) (brute force) and [120626.cpp](120626.cpp) (DP), and `minimumIncompatibility` in [121326.cpp](121326.cpp), later implemented in [121526.cpp](121526.cpp), and `maximumANDSum` in [121526.cpp](121526.cpp) and [121626.cpp](121626.cpp) (still unimplemented), and `largestIsland` in [121726.cpp](121726.cpp), later implemented in [121826.cpp](121826.cpp), and `pacificAtlantic` in [121826.cpp](121826.cpp), later implemented in [121926.cpp](121926.cpp), and `shortestPathBinaryMatrix` in [121926.cpp](121926.cpp), later implemented in [122226.cpp](122226.cpp), and `ladderLength` in [122326.cpp](122326.cpp), later implemented in [122426.cpp](122426.cpp), and `minimumEffortPath` in [122426.cpp](122426.cpp), later implemented in [122726.cpp](122726.cpp), and `criticalConnections` in [122726.cpp](122726.cpp), later implemented in [122926.cpp](122926.cpp), which leaves `solve` (surrounded regions) unimplemented, later implemented in [010227.cpp](010227.cpp)). This is a personal practice log rather than a curated solutions library, so style and completeness vary day to day.

## Building

Each file builds independently with g++:

```sh
g++ -g <file>.cpp -o <file>.exe
./<file>.exe
```

The repo includes VS Code tasks (`.vscode/tasks.json`) preconfigured to build and debug the currently open file with MinGW `g++`.
