#pragma once

#include <functional>
#include <map>
#include <memory>
#include <utility>
#include <vector>

namespace PathPlanningLib
{
    namespace Tests
    {
        // An edge of a GraphVertex graph: just a cost.
        class GraphEdge
        {
        public:
            explicit GraphEdge(double cost) : m_Cost(cost) {}
            double GetCost() const { return m_Cost; }

        private:
            double m_Cost;
        };

        // A vertex of a small explicit graph (adjacency list and heuristic set per
        // test), for checking the search algorithms against known answers.
        class GraphVertex
        {
        public:
            explicit GraphVertex(int id) : m_Id(id) {}

            bool operator==(const GraphVertex& other) const { return m_Id == other.m_Id; }
            int GetId() const { return m_Id; }
            double GetCostMultiplier() const { return 1.0; }

            std::vector<std::pair<std::shared_ptr<const GraphEdge>, std::shared_ptr<const GraphVertex>>> GetEdges() const
            {
                std::vector<std::pair<std::shared_ptr<const GraphEdge>, std::shared_ptr<const GraphVertex>>> edges;
                auto it = s_Edges.find(m_Id);
                if (it == s_Edges.end())
                    return edges;
                for (const auto& [to, cost] : it->second)
                    edges.emplace_back(std::make_shared<const GraphEdge>(cost), std::make_shared<const GraphVertex>(to));
                return edges;
            }

            float CalculateHeuristic(const GraphVertex& goal) const
            {
                auto it = s_Heuristic.find(m_Id);
                return it == s_Heuristic.end() ? 0.0f : it->second;
            }

            // Directed edges: from -> [(to, cost)]
            static inline std::map<int, std::vector<std::pair<int, double>>> s_Edges;
            // Estimated cost to the goal, per vertex (0 if absent)
            static inline std::map<int, float> s_Heuristic;

        private:
            int m_Id;
        };
    }
}

template <>
struct std::hash<PathPlanningLib::Tests::GraphVertex>
{
    std::size_t operator()(const PathPlanningLib::Tests::GraphVertex& v) const
    {
        return std::hash<int>()(v.GetId());
    }
};
