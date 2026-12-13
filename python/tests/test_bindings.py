"""Tests for the Python bindings: python -m unittest discover -s python/tests"""

import math
import unittest

import path_planning_lib as ppl


def graph(edges):
    adj = {}
    for a, b, c in edges:
        adj.setdefault(a, []).append((b, c))
    return lambda v: adj.get(v, [])


class TestBindings(unittest.TestCase):
    def test_dijkstra_reorders_improved_vertex(self):
        nb = graph([("S", "A", 1), ("S", "B", 5), ("A", "B", 1), ("A", "G", 10), ("B", "G", 1)])
        self.assertEqual(ppl.dijkstra("S", "G", nb), (["S", "A", "B", "G"], 3.0))

    def test_astar_heuristic_not_summed(self):
        nb = graph([(0, 1, 1.0), (0, 2, 2.5), (1, 2, 1.0)])
        h = {0: 2.0, 1: 1.0, 2: 0.0}
        self.assertEqual(ppl.astar(0, 2, nb, lambda v, g: h[v]), ([0, 1, 2], 2.0))

    def test_grid_with_wall(self):
        wall = {(x, 3) for x in range(-1, 2)}

        def nb(p):
            x, y = p
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                q = (x + dx, y + dy)
                if q not in wall and abs(q[0]) < 10 and abs(q[1]) < 10:
                    yield q, 1.0

        def h(p, g):
            return abs(p[0] - g[0]) + abs(p[1] - g[1])

        path, cost = ppl.astar((0, 0), (0, 7), nb, h)
        self.assertEqual(cost, 11.0)
        self.assertEqual(path[0], (0, 0))
        self.assertEqual(path[-1], (0, 7))
        self.assertTrue(all(p not in wall for p in path))
        self.assertEqual(ppl.dijkstra((0, 0), (0, 7), nb)[1], 11.0)

    def test_unreachable_and_start_is_goal(self):
        nb = graph([(0, 1, 1.0)])
        self.assertIsNone(ppl.dijkstra(0, 5, nb))
        self.assertEqual(ppl.astar(1, 1, nb, lambda v, g: 0.0), ([1], 0.0))

    def test_points_as_vertices(self):
        pts = [(0.0, 0.0), (3.0, 4.0), (6.0, 0.0)]
        nb = lambda p: [(q, math.dist(p, q)) for q in pts if q != p]  # noqa: E731
        self.assertEqual(ppl.astar(pts[0], pts[2], nb, lambda p, g: math.dist(p, g)), ([pts[0], pts[2]], 6.0))

    def test_callback_errors_propagate(self):
        def bad(v):
            raise RuntimeError("boom")
        with self.assertRaises(RuntimeError):
            ppl.dijkstra(0, 1, bad)
        with self.assertRaises(ValueError):
            ppl.dijkstra(0, 1, lambda v: [(1, -1.0)])
        with self.assertRaises(ValueError):
            ppl.dijkstra(0, 1, lambda v: [(1,)])


if __name__ == "__main__":
    unittest.main()
