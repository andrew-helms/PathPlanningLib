#include "tests.h"

#include <vector>
#include <memory>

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
    }
}