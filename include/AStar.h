#pragma once

#include "Dijkstras.h"
#include "Concepts.h"

namespace PathPlanningLib{
    template <class V, class E> 
        requires Hashable<V>
    class AStar : public Dijkstras<V, E>
    {
    public:
        AStar() : Dijkstras<V, E>()
        {
            
        }
        
        bool PlanPath(std::vector<std::shared_ptr<Connection<V, E>>> *path, std::shared_ptr<const V> start, std::shared_ptr<const V> goal) override
        {
            m_Goal = goal;

            return Dijkstras<V, E>::PlanPath(path, start, goal);
        }

        // The path cost stays Dijkstra's (Dijkstras::CalculateCost); the heuristic
        // only orders the queue. Adding it into the cost, as before, summed the
        // heuristic of every vertex along a path and could return a longer path.
        float Heuristic(const V& vertex) const override
        {
            return vertex.CalculateHeuristic(*m_Goal);
        }

    private:
        std::shared_ptr<const V> m_Goal;
    };
    
}