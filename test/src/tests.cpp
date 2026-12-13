#include "tests.h"

#include <vector>
#include <memory>
#include <tuple>

namespace PathPlanningLib
{
    namespace Tests
    {
        TEST(AStarTest, ReturnsCorrectPath)
        {
            State2D::SetObstacles(std::unordered_set<State2D>
            ({
                State2D(1,3),
                State2D(0,3),
                State2D(-1,3)
            }));

            State2D::SetActions(std::vector<std::shared_ptr<Action2D>>
            ({
                std::make_shared<Action2D>(-1, 0, 1.0),
                std::make_shared<Action2D>(1, 0, 1.0),
                std::make_shared<Action2D>(0, 1, 1.0),
                std::make_shared<Action2D>(0, -1, 1.0)
            }));
            
            AStar<State2D, Action2D> planner;
            std::vector<std::shared_ptr<Connection<State2D, Action2D>>> path;

            bool success = planner.PlanPath(
                &path,
                std::make_shared<const State2D>(0, 0),
                std::make_shared<const State2D>(0, 7)
            );

            EXPECT_TRUE(success);

            double cost = 0;

            for (std::shared_ptr<Connection<State2D, Action2D>> edge : path)
            {
                cost += edge->GetCost();
            }

            EXPECT_EQ((int)cost, 11);
        }
        
        TEST(DijkstrasTest, ReturnsCorrectPath)
        {
            State2D::SetObstacles(std::unordered_set<State2D>
            ({
                State2D(1,3),
                State2D(0,3),
                State2D(-1,3)
            }));

            State2D::SetActions(std::vector<std::shared_ptr<Action2D>>
            ({
                std::make_shared<Action2D>(-1, 0, 1.0),
                std::make_shared<Action2D>(1, 0, 1.0),
                std::make_shared<Action2D>(0, 1, 1.0),
                std::make_shared<Action2D>(0, -1, 1.0)
            }));
            
            Dijkstras<State2D, Action2D> planner;
            std::vector<std::shared_ptr<Connection<State2D, Action2D>>> path;

            bool success = planner.PlanPath(
                &path,
                std::make_shared<const State2D>(0, 0),
                std::make_shared<const State2D>(0, 7)
            );

            EXPECT_TRUE(success);

            double cost = 0;

            for (std::shared_ptr<Connection<State2D, Action2D>> edge : path)
            {
                cost += edge->GetCost();
            }

            EXPECT_EQ((int)cost, 11);
        }

        // Runs planner on the GraphVertex graph; returns (found, vertex ids from start to goal, cost)
        template <class Planner>
        static std::tuple<bool, std::vector<int>, double> Search(Planner& planner, int start, int goal)
        {
            std::vector<std::shared_ptr<Connection<GraphVertex, GraphEdge>>> path;
            bool found = planner.PlanPath(&path, std::make_shared<const GraphVertex>(start), std::make_shared<const GraphVertex>(goal));
            std::vector<int> ids;
            double cost = 0;
            for (const auto& c : path)
            {
                ids.push_back(c->GetVertex()->GetId());
                cost += c->GetCost();
            }
            if (found)
                ids.push_back(goal);
            return {found, ids, cost};
        }

        // Before the fix A* added each vertex's heuristic into the path cost, so a
        // path with more vertices paid the heuristic several times and lost to a
        // longer direct edge. Here 0 -> 1 -> 2 costs 2 and the direct 0 -> 2 costs
        // 2.5; the heuristic is exact (admissible and consistent).
        TEST(AStarTest, HeuristicDoesNotAddUpAlongThePath)
        {
            GraphVertex::s_Edges = {{0, {{1, 1.0}, {2, 2.5}}}, {1, {{2, 1.0}}}};
            GraphVertex::s_Heuristic = {{0, 2.0f}, {1, 1.0f}, {2, 0.0f}};

            AStar<GraphVertex, GraphEdge> planner;
            auto [found, ids, cost] = Search(planner, 0, 2);

            EXPECT_TRUE(found);
            EXPECT_EQ(ids, (std::vector<int>{0, 1, 2}));
            EXPECT_DOUBLE_EQ(cost, 2.0);
        }

        // Before the fix, a vertex whose cost improved after it was queued kept its
        // old place (and parent) in the queue: here B is first queued at 5 via the
        // start, then improved to 2 via A, and the goal came back via the 11-cost
        // edge from A instead of A -> B -> G at 3.
        TEST(DijkstrasTest, ImprovedVertexIsReordered)
        {
            const int S = 0, A = 1, B = 2, G = 3;
            GraphVertex::s_Edges = {{S, {{A, 1.0}, {B, 5.0}}}, {A, {{B, 1.0}, {G, 10.0}}}, {B, {{G, 1.0}}}};
            GraphVertex::s_Heuristic = {};

            Dijkstras<GraphVertex, GraphEdge> planner;
            auto [found, ids, cost] = Search(planner, S, G);

            EXPECT_TRUE(found);
            EXPECT_EQ(ids, (std::vector<int>{S, A, B, G}));
            EXPECT_DOUBLE_EQ(cost, 3.0);
        }

        TEST(AStarTest, ImprovedVertexIsReordered)
        {
            const int S = 0, A = 1, B = 2, G = 3;
            GraphVertex::s_Edges = {{S, {{A, 1.0}, {B, 5.0}}}, {A, {{B, 1.0}, {G, 10.0}}}, {B, {{G, 1.0}}}};
            GraphVertex::s_Heuristic = {{S, 3.0f}, {A, 2.0f}, {B, 1.0f}};

            AStar<GraphVertex, GraphEdge> planner;
            auto [found, ids, cost] = Search(planner, S, G);

            EXPECT_TRUE(found);
            EXPECT_EQ(ids, (std::vector<int>{S, A, B, G}));
            EXPECT_DOUBLE_EQ(cost, 3.0);
        }

        TEST(DijkstrasTest, UnreachableGoal)
        {
            GraphVertex::s_Edges = {{0, {{1, 1.0}}}};
            GraphVertex::s_Heuristic = {};

            Dijkstras<GraphVertex, GraphEdge> planner;
            auto [found, ids, cost] = Search(planner, 0, 5);

            EXPECT_FALSE(found);
            EXPECT_TRUE(ids.empty());
        }
    }
}