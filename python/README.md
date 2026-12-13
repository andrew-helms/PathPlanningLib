# Python bindings

`path_planning_lib` exposes the A* and Dijkstra planners to Python through
pybind11. The graph is described by Python callables, called lazily as the
search expands, so it never has to be built in full.

```sh
pip install .            # from the repository root; needs a C++20 compiler
python -m unittest discover -s python/tests
```

```python
import math
import path_planning_lib as ppl

def neighbors(v):            # -> iterable of (vertex, edge_cost); vertices are any hashable
    ...

path, cost = ppl.astar(start, goal, neighbors, lambda v, g: math.dist(v, g))
path, cost = ppl.dijkstra(start, goal, neighbors)
# None if goal is unreachable
```

The heuristic must not overestimate the remaining cost, or A* may return a
longer path. Edge costs must be >= 0. Exceptions raised in the callables
propagate out of the search.
