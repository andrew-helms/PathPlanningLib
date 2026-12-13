// Python bindings: A* and Dijkstra over a graph described by Python callables.
//
//   import path_planning_lib as ppl
//   path, cost = ppl.astar(start, goal, neighbors, heuristic)
//
// Vertices are any hashable Python objects. neighbors(v) returns an iterable of
// (vertex, edge_cost) pairs; heuristic(v, goal) estimates the remaining cost
// (must not overestimate for the result to be shortest). Both are called lazily
// as the search expands, so the graph never has to be built in full. Returns
// (list of vertices from start to goal, total cost), or None if goal is
// unreachable. Exceptions raised by the callables propagate.

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "path_planning_lib.h"

namespace py = pybind11;

namespace PathPlanningLib::Python
{
    struct Callbacks
    {
        py::object neighbors;
        py::object heuristic; // None for Dijkstra
    };

    class PyEdge
    {
    public:
        explicit PyEdge(double cost) : m_Cost(cost) {}
        double GetCost() const { return m_Cost; }

    private:
        double m_Cost;
    };

    class PyVertex
    {
    public:
        PyVertex(py::object key, const Callbacks* callbacks)
            : m_Key(std::move(key)), m_Hash(py::hash(m_Key)), m_Callbacks(callbacks) {}

        bool operator==(const PyVertex& other) const { return m_Key.equal(other.m_Key); }
        std::size_t Hash() const { return static_cast<std::size_t>(m_Hash); }
        const py::object& Key() const { return m_Key; }
        double GetCostMultiplier() const { return 1.0; }

        std::vector<std::pair<std::shared_ptr<const PyEdge>, std::shared_ptr<const PyVertex>>> GetEdges() const
        {
            std::vector<std::pair<std::shared_ptr<const PyEdge>, std::shared_ptr<const PyVertex>>> edges;
            for (py::handle item : m_Callbacks->neighbors(m_Key))
            {
                auto pair = item.cast<py::tuple>();
                if (pair.size() != 2)
                    throw py::value_error("neighbors() must yield (vertex, cost) pairs");
                double cost = pair[1].cast<double>();
                if (!(cost >= 0.0))
                    throw py::value_error("edge costs must be >= 0");
                edges.emplace_back(std::make_shared<const PyEdge>(cost),
                                   std::make_shared<const PyVertex>(py::reinterpret_borrow<py::object>(pair[0]), m_Callbacks));
            }
            return edges;
        }

        float CalculateHeuristic(const PyVertex& goal) const
        {
            if (m_Callbacks->heuristic.is_none())
                return 0.0f;
            return m_Callbacks->heuristic(m_Key, goal.m_Key).cast<float>();
        }

    private:
        py::object m_Key;
        py::ssize_t m_Hash;
        const Callbacks* m_Callbacks;
    };
}

template <>
struct std::hash<PathPlanningLib::Python::PyVertex>
{
    std::size_t operator()(const PathPlanningLib::Python::PyVertex& v) const { return v.Hash(); }
};

namespace PathPlanningLib::Python
{
    template <class Planner>
    py::object Search(py::object start, py::object goal, py::object neighbors, py::object heuristic)
    {
        Callbacks callbacks{std::move(neighbors), std::move(heuristic)};
        auto s = std::make_shared<const PyVertex>(std::move(start), &callbacks);
        auto g = std::make_shared<const PyVertex>(std::move(goal), &callbacks);

        Planner planner;
        std::vector<std::shared_ptr<Connection<PyVertex, PyEdge>>> path;
        if (!planner.PlanPath(&path, s, g))
            return py::none();

        py::list vertices;
        double cost = 0.0;
        for (const auto& c : path) // each connection: the vertex it leaves and the edge taken
        {
            vertices.append(c->GetVertex()->Key());
            cost += c->GetCost();
        }
        vertices.append(g->Key());
        return py::make_tuple(vertices, cost);
    }
}

PYBIND11_MODULE(path_planning_lib, m)
{
    using namespace PathPlanningLib;
    using namespace PathPlanningLib::Python;

    m.doc() = "A* and Dijkstra path planning (PathPlanningLib) over graphs given as Python callables.";

    m.def("astar", &Search<AStar<PyVertex, PyEdge>>,
          py::arg("start"), py::arg("goal"), py::arg("neighbors"), py::arg("heuristic"),
          "Shortest path from start to goal by A*.\n\n"
          "neighbors(v) -> iterable of (vertex, cost); heuristic(v, goal) -> float, must not\n"
          "overestimate. Returns (vertices, cost) or None if goal is unreachable.");

    m.def("dijkstra",
          [](py::object start, py::object goal, py::object neighbors) {
              return Search<Dijkstras<PyVertex, PyEdge>>(std::move(start), std::move(goal), std::move(neighbors), py::none());
          },
          py::arg("start"), py::arg("goal"), py::arg("neighbors"),
          "Shortest path from start to goal by Dijkstra's algorithm.\n\n"
          "neighbors(v) -> iterable of (vertex, cost). Returns (vertices, cost) or None.");
}
