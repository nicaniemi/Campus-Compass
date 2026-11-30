#ifndef CAMPUS_COMPASS_GRAPH_H
#define CAMPUS_COMPASS_GRAPH_H

#include <vector>
#include <unordered_map>
#include <set>
#include "data.h"
#include "Connection.h"
#include "studentRegistry.h"

#pragma once

class Graph // Graph for all the connections between locations
{
  std::unordered_map<int, std::vector<Connection>> adjList;

public:
  Graph(const std::vector<Edge>& edges);
  const std::vector<Connection>& getNeighbors(int LocationID) const;
  std::string checkEdgesStatus(int locationID1, int locationID2) const;
  void toggleEdgesClosure(const std::vector<std::pair<int, int>>& edgePairs);
  bool isConnected(int locationID1, int locationID2) const;
  std::unordered_map<int,int> printShortestEdgesHelper(int startLocationID, std::unordered_map<int, int>& predecessors) const;
  void printShortestEdges(const std::string& studentID, const studentRegistry& registry, const std::unordered_map<std::string, int>& classLocations) const;
  int mstHelper(const std::set<int>& zoneLocations) const;
  void printStudentZone(const std::string& studentID, const studentRegistry& registry, const std::unordered_map<std::string, int>& classLocations) const;
};




#endif // CAMPUS_COMPASS_GRAPH_H
