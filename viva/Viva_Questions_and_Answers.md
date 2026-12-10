# Viva Questions and Answers

1. **What is a graph?** A set of vertices connected by edges.
2. **What is a grid graph?** A graph whose vertices are grid cells and whose edges connect allowed neighboring cells.
3. **What is BFS?** Breadth First Search visits vertices in increasing unweighted distance using a queue.
4. **What is a connected component?** A maximal set of vertices mutually reachable by paths.
5. **What is island labelling?** Assigning one unique integer to each four-connected group of land cells.
6. **What is a queue?** A first-in, first-out data structure.
7. **Why use a queue?** It processes nearer BFS layers before farther layers.
8. **Why four-direction movement?** The problem defines only up, down, left, and right as edges.
9. **Why forbid diagonals?** Diagonal contact does not count as land connection under the stated model.
10. **What is multi-source BFS?** BFS initialized simultaneously with many source vertices.
11. **How does it work here?** Every island cell enters at distance zero and each reached water cell inherits the nearest front's owner.
12. **What is the owner array?** It stores which island's search first reached each cell.
13. **What is the distance array?** It records the number of water cells from that island's frontier.
14. **How do two fronts meet?** Neighboring cells with different owner IDs create a candidate bridge.
15. **How is bridge length calculated?** Sum the water distances on both sides of the collision edge.
16. **What is path reconstruction?** Following predecessor pointers from collision cells back to source land.
17. **What is time complexity?** How operation count grows with input size; multi-source BFS is O(RC).
18. **What is space complexity?** How additional storage grows; arrays and queue use O(RC).
19. **How do baseline and optimized differ?** Baseline repeats a traversal per island; optimized expands all islands in one traversal.
20. **Why use an independent oracle?** Agreement with separately structured code increases confidence in correctness.
21. **What is benchmarking?** Measuring program behavior under controlled inputs and conditions.
22. **Why repeat measurements?** Individual runtimes vary due to scheduling and system activity.
23. **What is median runtime?** The middle value after sorting repeated measurements; it resists outliers.
24. **What are edge cases?** Inputs near boundaries, such as one island or a one-cell-wide grid.
25. **What is an invariant?** A property that remains true during an algorithm, such as every queued cell having an owner.
26. **What happens with zero or one island?** The program reports that no bridge is applicable.
27. **Does the result connect every island?** No, it connects the cheapest pair only.
28. **Can land be changed to water?** No. Only water cells are counted as bridge cells.
29. **How are ties resolved?** Fixed row-major seeding and fixed neighbor order make selection repeatable.
30. **What does the baseline cost?** O(KRC) time and O(RC) temporary arrays for K islands.
31. **What does the oracle do?** It checks per-island water costs on small maps and is intentionally not the fast path.
32. **What is a candidate collision?** A neighboring pair of cells owned by different islands.
33. **What does the CLI compare command show?** Both result summaries and whether their lengths agree.
34. **What does the React app call?** Express validates the JSON grid and invokes a fixed C++ binary command.
35. **What are project limitations?** Timing is machine/load dependent, memory is estimated, and the oracle is for small inputs.
36. **What does the project guarantee?** Under valid rectangular binary input, four-neighbor rules, and at least two islands, it returns a shortest pairwise bridge and checks the recovered path in its test suite.
