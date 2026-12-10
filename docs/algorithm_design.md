# Algorithm Design — Island Bridge Planner

## Formal problem
Given a nonempty rectangular binary matrix, land cells (1) are connected by four-neighbor adjacency into islands. Find the smallest number of water cells (0) to convert into bridge cells so that some two distinct islands are connected. Diagonal adjacency is forbidden. The project reports no applicable bridge if fewer than two islands exist.

Input is `R C` followed by `R*C` values in row-major order. Output includes the component labels, bridge length, one deterministic path (row, column pairs, including endpoints), operation counters, elapsed time, and a storage estimate.

## Data structures and functions
`Grid` stores the input matrix. `label_islands` uses an integer label matrix and a FIFO queue to discover four-connected components. `multisource_bfs` stores an owner, water-distance, and predecessor for each cell. `repeated_bfs` performs a water-only BFS for each island as a correctness-oriented baseline. `oracle` separately searches from every island with entering-water cost one and is intended only for small grids. `main.cpp` owns CLI parsing, display, and fixed/random validation.

## Pseudocode
```text
LABEL(grid):
  for every unlabelled land cell s:
    assign a new id; enqueue s
    while queue not empty:
      pop u; for each in-bounds cardinal neighbor v:
        if v is land and unlabeled: label v; enqueue v

MULTISOURCE(grid):
  label all islands; enqueue every land cell with owner=island, distance=0
  while queue not empty:
    pop u; for each cardinal neighbor v:
      if v unowned: owner[v]=owner[u]; distance[v]=distance[u]+1 if water;
                    predecessor[v]=u; enqueue v
      else if owner[v] differs: candidate=distance[u]+distance[v]
                               retain minimum candidate and edge (u,v)
  trace predecessor chains from collision edge to source islands
```

## Correctness invariants and proof sketch
Each land cell is labelled once because it is enqueued only while unlabelled; BFS visits exactly the four-connected component containing its start. Every multi-source queue entry has a unique owner inherited from a seeded land component. Distances count water cells from that component because land is only seeded at distance zero and every unowned cell subsequently reached is water. FIFO expansion discovers each unowned cell at its minimum grid distance from any source. A collision edge joins two distinct owners, and the sum of their water distances counts the water cells on the joined path. Taking the minimum over all collision edges yields the minimum bridge: any shorter bridge would induce a path whose two ends meet at an edge with a smaller sum, contradicting the retained minimum. Predecessors recover the exact minimizing path; validation checks adjacency, endpoints, and water-cell count.

## Complexity
Let V=R*C and E≤4V. Labelling is O(V+E)=O(V) time and O(V) space. Multi-source BFS initializes every land cell once, visits each cell at most once, and checks at most four neighbors: O(V) time and O(V) auxiliary space. Collision checks do not trigger additional traversal.


| Approach | Worst-case time | Auxiliary space | Main repeated work |
|---|---:|---:|---|
| Island labelling | O(V+E)=O(V) | O(V) | None; each land cell is assigned once |
| Repeated BFS baseline | O(K(V+E))=O(KV) | O(V) | Repeats water traversal for each island |
| Multi-source BFS | O(V+E)=O(V) | O(V) | None; each cell is claimed once |
| Queue-relaxation oracle | O(KVE), conservative SPFA-style bound | O(V) per source | May enqueue a cell again after a lower water cost is found |

The oracle assigns cost zero to land and one to water, and uses a simple queue with distance relaxation. Its conservative bound follows the general queue-based label-correcting/SPFA worst case; it is used only for small grids. Reconstructing a returned path costs O(L) time and space for path length L; this cost is included in the O(V) total auxiliary bound for the production algorithms.

## Hand-worked example
For `1 0 0 1`, component labels are `1 0 0 2`. Distances from the left and right islands meet across the middle water cells. The recovered path has two water cells, so bridge length is 2. A diagonal-only pair such as `1 0 / 0 1` has two islands and needs one water cell using a cardinal path.

## Assumptions and limitations
Four-direction movement only; water is freely convertible; land is immutable; the objective joins any pair, not all islands. Equal candidates use scan-order and cell-index tie breaking. The baseline is intentionally repetitive. Timing is sensitive to machine load. Memory output estimates algorithm arrays and excludes allocator/runtime overhead; benchmark memory is not OS peak RSS. The small oracle is not intended for large maps.
