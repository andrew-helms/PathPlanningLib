#pragma once

#include <memory>
#include <queue>
#include <chrono>
#include <algorithm>
#include <iostream>

#include "PathPlanner.h"
#include "Node.h"
#include "Connection.h"
#include "StateStatus.h"
#include "Concepts.h"

namespace PathPlanningLib{
    template <class V, class E>
        requires Hashable<V>
    class Dijkstras : public PathPlanner<V, E>
    {
    public:
        Dijkstras() : PathPlanner<V, E>()
        {
            
        }

        virtual bool PlanPath(std::vector<std::shared_ptr<Connection<V, E>>> *path, std::shared_ptr<const V> start, std::shared_ptr<const V> goal) override
        {
            // setup
            std::priority_queue<Node<V, E>, std::vector<Node<V, E>>, std::greater<Node<V, E>>> nodeQueue;
            std::unordered_map<V, StateStatus> exploredVertices;
            std::unordered_map<V, Node<V, E>> nodeMap;

            Node<V, E> startNode(start, this);
            nodeQueue.push(startNode);
            nodeMap.emplace(*start, startNode);

            // Loop through discovered nodes. A cheaper route found to a vertex that's
            // already queued pushes a fresh copy; copies left behind with an older,
            // higher cost are skipped when they come off the queue (lazy deletion).
            while (!nodeQueue.empty())
            {
                Node<V, E> queued = nodeQueue.top();
                nodeQueue.pop();

                const V& key = *queued.GetVertex();
                if (exploredVertices[key] == StateStatus::Solved)
                {
                    continue; // already settled through a cheaper route
                }

                Node<V, E>& node = nodeMap.find(key)->second;
                if (queued.GetCost() > node.GetCost())
                {
                    continue; // stale copy
                }

                exploredVertices[key] = StateStatus::Solved;

                // Check if goal
                if (key == *goal)
                {
                    std::shared_ptr<Connection<V, E>> parent = node.GetParent();

                    while (parent != nullptr)
                    {
                        path->push_back(parent);
                        parent = nodeMap.find(*parent->GetVertex())->second.GetParent();
                    }

                    std::reverse(path->begin(), path->end());

                    return true;
                }

                std::vector<std::shared_ptr<Connection<const V, const E>>> connections = node.GetConnections();

                // loop through connections
                for (std::shared_ptr<Connection<const V, const E>> connection : connections)
                {
                    std::shared_ptr<const V> vertex = connection->GetVertex();

                    auto status = exploredVertices.find(*vertex);
                    if (status == exploredVertices.end())
                    {
                        Node<V, E> connectedNode(vertex, node, connection->GetEdge(), this);
                        exploredVertices.emplace(*vertex, StateStatus::Exploring);
                        nodeMap.emplace(*vertex, connectedNode);
                        nodeQueue.push(connectedNode);
                    }
                    else if (status->second == StateStatus::Exploring)
                    {
                        Node<V, E>& known = nodeMap.find(*vertex)->second;
                        if (known.UpdateParent(node, connection->GetEdge()))
                        {
                            nodeQueue.push(known);
                        }
                    }
                }
            }

            return false;
        }

        virtual float CalculateCost(Node<V, E>& parent, const std::shared_ptr<const V>& vertex, const std::shared_ptr<const E>& edge) const override
        {
            return parent.GetCost() + parent.GetVertex()->GetCostMultiplier() * edge->GetCost();
        }

        // bool override PlanPath(std::vector<std::shared_ptr<PlannerTemplate::Connection>> *path, std::shared_ptr<const S> start, std::shared_ptr<const S> goal, const std::chrono::duration<float>& timeout)
        // {
                // Call PlanPath with timeout
        // }
        
    private:
    };
}