cmake_minimum_required(VERSION 3.15)
project(PackageTest CXX)

find_package(GTest REQUIRED CONFIG)

add_executable(test_path_planning src/tests.cpp src/DijkstrasTest.cpp src/AStarTest.cpp src/Action2D.cpp src/State2D.cpp)
target_link_libraries(test_path_planning GTest::gtest GTest::gtest_main)  
target_include_directories(test_path_planning PUBLIC 
                          "${PROJECT_BINARY_DIR}"
                          "${PROJECT_SOURCE_DIR}/include")
