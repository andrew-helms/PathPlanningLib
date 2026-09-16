#include "AStarTest.h"
#include "DijkstrasTest.h"

int main(int argc, char *argv[])
{
    PathPlanningLib::Tests::AStarTest::TestAStar();
    PathPlanningLib::Tests::DijkstrasTest::TestDijkstras();
}