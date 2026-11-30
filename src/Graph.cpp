#include "Graph.h"
#include "catch2/internal/catch_stdstreams.hpp"
#include "studentRegistry.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <utility>
#include <vector>

Graph::Graph(const std::vector<Edge>& edges) // Create the graph of all the roads
{
  for (const auto& edge : edges)
  {
    auto& start = adjList[edge.LocationID_1];
    start.push_back({edge.LocationID_2, edge.time});
  }
}

const std::vector<Connection>& Graph::getNeighbors(int LocationID) const // Return the neighbors of a specified location
{
  return adjList.at(LocationID);
}

std::string Graph::checkEdgesStatus(int locationID1, int locationID2) const
{
  if (adjList.find(locationID1) != adjList.end())
  {
    const auto& neighbors = getNeighbors(locationID1);
    for (auto& neighbor : neighbors)
    {
      if (neighbor.destinationID == locationID2)
      {
        if (neighbor.isOpen == true)
        {
          return "open";
        }
        else
        {
          return "closed";
        }
      }
    }
  }
  return "DNE";
}

void Graph::toggleEdgesClosure(const std::vector<std::pair<int, int>>& edgePairs)
{
  for (const auto& edge : edgePairs)
  {
    int locationID1 = edge.first;
    int locationID2 = edge.second;

    auto& current = adjList.at(locationID1);
    for (auto& neighbor : current)
    {
      if (neighbor.destinationID == locationID2)
      {
        neighbor.isOpen = !neighbor.isOpen;
        break;
      }
    }
  }
}

bool Graph::isConnected(int locationID1, int locationID2) const // BFS from Module 8 slides
{
  std::set<int> visited;
  std::queue<int> q;
  visited.insert(locationID1);
  q.push(locationID1);

  while (!q.empty())
  {
    auto u = q.front();
    q.pop();

    if (u == locationID2)
    {
      return true;
    }

    auto entry = adjList.find(u);
    if (entry == adjList.end())
    {
      continue;
    }

    const auto& neighbors = entry->second;

    for (auto v : neighbors)
    {
      if (v.isOpen == true && visited.count(v.destinationID) == 0)
      {
        visited.insert(v.destinationID);
        q.push(v.destinationID);
      }
    }
  }
  return false;
}

std::unordered_map<int,int> Graph::printShortestEdgesHelper(int startLocationID) const
{
  std::priority_queue<std::pair<int,int>,std::vector<std::pair<int,int>>, std::greater<>> pq;
  std::unordered_map<int,int> distances; // Create a map to store the best distance to the next location

  pq.emplace(0, startLocationID); // Put starting location into PQ
  distances[startLocationID] = 0; // Initialize the distance to start as 0 (because we're there already)

  while (!pq.empty())
  {
    auto u = pq.top();
    pq.pop();

    auto neighbors = adjList.find(u.second);

    if (neighbors != adjList.end())
    {
      for (auto v : neighbors->second)
      {
        if (v.isOpen == false)
        {
          continue;
        }
        else
        {
          auto distance = distances.find(v.destinationID);
          int travelTime = u.first + v.travelTime;

          if (distance == distances.end() || travelTime < distance->second)
          {
            distances[v.destinationID] = travelTime;
            pq.emplace(travelTime, v.destinationID);
          }
        }
      }
    }
  }
  return distances;
}

void Graph::printShortestEdges(const std::string& studentID, const studentRegistry& registry, const std::unordered_map<std::string, int>& classLocations) const
{
  const auto student = registry.findStudent(studentID);

  if (student != nullptr)
  {
    const auto distances = printShortestEdgesHelper(student->locationID);
    std::cout << "Time For Shortest Edges: " << student->name << std::endl;

    auto sortedClassCodes = student->classCodes;
    std::sort(sortedClassCodes.begin(), sortedClassCodes.end());

    for (const auto& code : sortedClassCodes)
    {
      int travelTime = -1;
      auto classRoom = classLocations.find(code);
      if (classRoom != classLocations.end())
      {
        auto dist = distances.find(classRoom->second);
        if (dist != distances.end())
        {
          travelTime = dist->second;
        }
      }
      std::cout << code << ": " << travelTime << std::endl;
    }
  }
}
