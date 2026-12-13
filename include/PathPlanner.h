#pragma once

#include <memory>
#include <unordered_map>
#include <vector>

#include "StateStatus.h"
#include "Connection.h"
#include "Node.h"

namespace PathPlanningLib
{
    template <class V, class E> class Node;

    template <class V, class E> class PathPlanner
    {
    public:
        PathPlanner() {}

        virtual ~PathPlanner(){};

        virtual bool PlanPath(std::vector<std::shared_ptr<Connection<V, E>>> *path, std::shared_ptr<const V> start, std::shared_ptr<const V> goal) = 0;

        virtual float CalculateCost(Node<V, E>& parent, const std::shared_ptr<const V>& vertex, const std::shared_ptr<const E>& edge) const = 0;

        // Estimated remaining cost from vertex to the goal. Only orders the search
        // (A*); it is never added into a node's path cost. 0 = Dijkstra.
        virtual float Heuristic(const V& vertex) const { return 0.0f; }
    };
}