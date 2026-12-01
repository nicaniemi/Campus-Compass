//#include <catch2/catch_test_macros.hpp>
//#include <iostream>
//#include <iomanip>
//#include <vector>
//
//#include "data.h"
//#include "loader.h"
//#include "graph.h"
//#include "Connection.h"
//#include "studentRegistry.h"
//#include "student.h"
//
//namespace
//{
//  std::vector<Edge> makeTestEdges()
//  {
//    std::vector<Edge> edges;
//
//    Edge A{1, 2, "Hume Hall", "Graham Hall", 3};
//    Edge B{1, 4, "Hume Hall", "Rawlings Hall", 2};
//    Edge C{1, 50, "Hume Hall", "Jennings Hall", 4};
//    Edge D{2,4,"Graham Hall" ,"Rawlings Hall" ,3};
//    Edge E{2,50,"Graham Hall" ,"Jennings Hall" ,3};
//
//    edges.push_back(A);
//    edges.push_back(B);
//    edges.push_back(C);
//    edges.push_back(D);
//    edges.push_back(E);
//
//    return edges;
//  }
//}
//
//TEST_CASE("Test 1 - Ensure properly loaded data", "[loading]")
//{
//  auto loadedEdges = loadEdges("C:/Users/Nicol/CLionProjects/Campus-Connector/data/edges.csv");
//  auto loadedClasses = loadClasses("C:/Users/Nicol/CLionProjects/Campus-Connector/data/classes.csv");
//
//
//  REQUIRE(loadedEdges.size() == 72);
//  REQUIRE(loadedClasses.size() == 32);
//}
//
//TEST_CASE("Test 2 - Verify first 5 loaded edges", "[loading]")
//{
//  auto edges = makeTestEdges();
//  auto loaded = loadEdges("C:/Users/Nicol/CLionProjects/Campus-Connector/data/edges.csv");
//  for (int i = 0; i < 5; i++)
//  {
//    REQUIRE(loaded[i].LocationID_1 == edges[i].LocationID_1);
//    REQUIRE(loaded[i].LocationID_2 == edges[i].LocationID_2);
//    REQUIRE(loaded[i].Name_1 == edges[i].Name_1);
//    REQUIRE(loaded[i].Name_2 == edges[i].Name_2);
//    REQUIRE(loaded[i].time == edges[i].time);
//  }
//}
//
//TEST_CASE("Test 3 - Verify map built correctly", "[adjacency list]")
//{
//  Graph graph(makeTestEdges());
//
//  const auto& neighbors = graph.getNeighbors(1);
//
//  REQUIRE(neighbors.size() == 3);
//
//  REQUIRE(neighbors[0].destinationID == 2);
//  REQUIRE(neighbors[0].travelTime == 3);
//
//  REQUIRE(neighbors[1].destinationID == 4);
//  REQUIRE(neighbors[1].travelTime == 2);
//
//  REQUIRE(neighbors[2].destinationID == 50);
//  REQUIRE(neighbors[2].travelTime == 4);
//}
//
//TEST_CASE("Test 4 - Verify checkEdges function with open or DNE", "[checkEdges]")
//{
//  Graph graph(makeTestEdges());
//
//  const auto& edge1 = graph.checkEdgesStatus(1, 4);
//  const auto& edge2 = graph.checkEdgesStatus(1, 99);
//  const auto& edge3 = graph.checkEdgesStatus(99, 1);
//
//  REQUIRE(edge1 == "open");
//  REQUIRE(edge2 == "DNE");
//  REQUIRE(edge3 == "DNE");
//}
//
//TEST_CASE("Test 5 - Verify edges can be opened and closed", "[toggleEdgesClosure]")
//{
//  Graph graph(makeTestEdges());
//
//  graph.toggleEdgesClosure({{1, 4}});
//
//  REQUIRE(graph.checkEdgesStatus(1, 4) == "closed");
//
//  graph.toggleEdgesClosure({{1, 4}});
//
//  REQUIRE(graph.checkEdgesStatus(1, 4) == "open");
//
//  graph.toggleEdgesClosure({{1, 99}});
//
//  REQUIRE(graph.checkEdgesStatus(1, 99) == "DNE");
//}
//
//TEST_CASE("Test 6 - Verify isConnected returns true for open roads and false if route doesn't exist", "[isConnected]")
//{
//  Graph graph(makeTestEdges());
//
//  REQUIRE(graph.isConnected(1,4) == true);
//
//  graph.toggleEdgesClosure({{1, 4}});
//
//  REQUIRE(graph.isConnected(1,4) == true);
//
//  graph.toggleEdgesClosure({{2, 4}});
//
//  REQUIRE(graph.isConnected(1,4) == false);
//}
//
//TEST_CASE("Test 7 - Verify insertions", "[insert]")
//{
//
//  studentRegistry registry;
//
//  REQUIRE(registry.insert("John Smith", "01234567", 1, {"COP3530"}) == true);
//  REQUIRE(registry.insert("John-Smith", "01234567", 1, {"COP3530"}) == false);
//}
//
//TEST_CASE("Test 8 - Verify removals", "[removal]")
//{
//  studentRegistry registry;
//
//  registry.insert("John Smith", "01234567", 1, {"COP3530"});
//
//  REQUIRE(registry.remove("01234567") == true);
//  REQUIRE(registry.remove("69887752") == false);
//}
//
//TEST_CASE("Test 9 - Verify dropping classes", "[dropClass]")
//{
//  studentRegistry registry;
//
//  registry.insert("John Smith", "01234567", 1, {"COP3530", "COP3503"});
//
//  REQUIRE(registry.dropClass("01234567", "COP3530") == true);
//  REQUIRE(registry.dropClass("01234567", "COP3530") == false);
//  REQUIRE(registry.dropClass("01234567", "COP3503") == true);
//  REQUIRE(registry.dropClass("01234567", "COP3503") == false);
//
//}
//
//TEST_CASE("Test 10 - Verify replaceClass", "[replaceClass]")
//{
//  studentRegistry registry;
//
//  registry.insert("John Smith", "01234567", 1, {"COP3530", "COP3503"});
//
//  REQUIRE(registry.replaceClass("01234567", "COP3530", "COT3100") == true);
//  REQUIRE(registry.replaceClass("01234567", "COP4600", "AB1") == false);
//}
//
//TEST_CASE("Test 11 - Verify shortest times", "[printShortestEdgesHelper]")
//{
//  Graph graph(makeTestEdges());
//
//  std::unordered_map<int, int> predecessors;
//
//  const auto& distances = graph.printShortestEdgesHelper(1, predecessors);
//
//  REQUIRE(distances.at(4) == 2);
//
//  graph.toggleEdgesClosure({{1, 4}});
//
//  const auto& distances2 = graph.printShortestEdgesHelper(1, predecessors);
//
//  REQUIRE(distances2.at(4) == 6);
//}
//
//TEST_CASE("Test 12 - Verify printShortestEdges", "[printShortestEdges]")
//{
//  Graph graph(makeTestEdges());
//
//  studentRegistry registry;
//
//  registry.insert("John Smith", "01234567", 1, {"COP3502", "COP3503"});
//
//  const std::unordered_map<std::string, int> classLocations {{"COP3502", 4}, {"COP3503", 50}};
//  std::ostringstream output;
//  auto* originalBuffer = std::cout.rdbuf(output.rdbuf());
//  graph.printShortestEdges("01234567", registry, classLocations);
//  std::cout.rdbuf(originalBuffer);
//
//  REQUIRE(output.str() == "Time For Shortest Edges: John Smith\n" "COP3502: 2\n" "COP3503: 4\n");
//
//  graph.toggleEdgesClosure({{1, 4}, {2,4}});
//
//  output.str("");
//  originalBuffer = std::cout.rdbuf(output.rdbuf());
//  graph.printShortestEdges("01234567", registry, classLocations);
//  std::cout.rdbuf(originalBuffer);
//
//  REQUIRE(output.str() == "Time For Shortest Edges: John Smith\n" "COP3502: -1\n" "COP3503: 4\n");
//}
//
//TEST_CASE("Test 13 - Verify printStudentZone returning the right cost for the MST helper", "[printStudentZone & MST helper]")
//{
//  Graph graph(makeTestEdges());
//
//  studentRegistry registry;
//
//  registry.insert("John Smith", "01234567", 1, {"COP3502"});
//
//  const std::unordered_map<std::string, int> classLocations {{"COP3502", 4}};
//
//  graph.toggleEdgesClosure({{1, 4}});
//
//  std::ostringstream output;
//  auto* originalBuffer = std::cout.rdbuf(output.rdbuf());
//  graph.printStudentZone("01234567", registry, classLocations);
//  std::cout.rdbuf(originalBuffer);
//
//  REQUIRE(output.str() == "Student Zone Cost For John Smith: 6\n");
//}
//
//TEST_CASE("Test 14 - Verify mstHelper returns correct costs", "[mstHelper]")
//{
//  Graph graph(makeTestEdges());
//
//  const std::set<int> zoneLocations{1, 2, 4};
//
//  REQUIRE(graph.mstHelper(zoneLocations) == 5);
//
//  graph.toggleEdgesClosure({{1,4}});
//
//  REQUIRE(graph.mstHelper(zoneLocations) == 6);
//
//
//}
//
//TEST_CASE("Test 15 - Verify correct removal of classes", "[removeClass]")
//{
//  studentRegistry registry;
//
//  const std::unordered_map<std::string, int> classLocations{{"COP3530", 4}, {"COP3503", 50}};
//
//  registry.insert("John Smith", "01234567", 1, {"COP3530"});
//  registry.insert("Alex Smith", "01234568", 1, {"COP3530", "COP3503"});
//
//  REQUIRE(registry.removeClass("COP3530", classLocations) == 2);
//  REQUIRE(registry.removeClass("COP4600", classLocations) == 0);
//
//  REQUIRE(registry.findStudent("01234567") == nullptr);
//
//  const auto* alex = registry.findStudent("01234568");
//
//  REQUIRE(alex != nullptr);
//  REQUIRE(alex->classCodes == std::vector<std::string>{"COP3503"});
//
//  REQUIRE(registry.removeClass("COP3530", classLocations) == 0);
//}
