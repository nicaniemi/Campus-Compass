#include "Graph.h"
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

    auto& reverse = adjList[edge.LocationID_2];
    reverse.push_back({edge.LocationID_1, edge.time});
  }
}

const std::vector<Connection>& Graph::getNeighbors(int LocationID) const // Return the neighbors of a specified location
{
  return adjList.at(LocationID);
}

std::string Graph::checkEdgeStatus(int locationID1, int locationID2) const
{
  if (adjList.find(locationID1) != adjList.end()) // If locationID1 exists in the adjList
  {
    const auto& neighbors = getNeighbors(locationID1); // Get the neighbors
    for (auto& neighbor : neighbors) // Loop through each neighbor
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

void Graph::toggleEdgesClosure(const std::vector<std::pair<int, int>>& edgePairs) // Close specified edges
{
  for (const auto& edge : edgePairs) // For each pair of edges
  {
    int locationID1 = edge.first;
    int locationID2 = edge.second;

    auto& current = adjList.at(locationID1);
    for (auto& neighbor : current)
    {
      if (neighbor.destinationID == locationID2)
      {
        neighbor.isOpen = !neighbor.isOpen; // Flip the isOpen bool

        // Same as above but consider the reverse connection, ex. 12 -> 21 and 21 -> 12
        auto& reverse = adjList.at(locationID2);
        for (auto& back : reverse)
        {
          if (back.destinationID == locationID1)
          {
            back.isOpen = neighbor.isOpen;
            break;
          }
        }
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

std::unordered_map<int,int> Graph::printShortestEdgesHelper(int startLocationID, std::unordered_map<int, int>& predecessors) const
{
  std::priority_queue<std::pair<int,int>,std::vector<std::pair<int,int>>, std::greater<>> pq;
  std::unordered_map<int,int> distances; // Create a map to store the best distance to the next location

  pq.emplace(0, startLocationID); // Put starting location into PQ
  distances[startLocationID] = 0; // Initialize the distance to start as 0 (because we're there already)

  // Dijkstra's algorithm from chapter 8 slides
  while (!pq.empty())
  {
    auto u = pq.top();
    pq.pop();

    if (u.first > distances.at(u.second))
    {
      continue;
    }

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
            predecessors[v.destinationID] = u.second;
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

  std::unordered_map<int, int> predecessors; // Map of predecessors

  const auto student = registry.findStudent(studentID); // Find the student we want to use

  if (student == nullptr)
  {
    std::cout << "unsuccessful" << std::endl;
    return;
  }

  // Add weights of predecessors to end point
  const auto distances = printShortestEdgesHelper(student->locationID, predecessors);
  std::cout << "Time For Shortest Edges: " << student->name << std::endl;

  // Sort class codes
  auto sortedClassCodes = student->classCodes;
  std::sort(sortedClassCodes.begin(), sortedClassCodes.end());

  for (const auto& code : sortedClassCodes)
  {
    int travelTime = -1; // Initialize travel time to -1, change if we can travel from start to finish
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

int Graph::mstHelper(const std::set<int>& zoneLocations) const // Build an MST
{
  std::set<int> visited;
  std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, std::greater<>> minPQ;

  int totalCost = 0;

  if (!zoneLocations.empty())
  {
    visited.insert(*zoneLocations.begin());
  }

  else if (zoneLocations.empty())
  {
    return 0;
  }

  // Prim's algorithm to build an MST
  auto start = *zoneLocations.begin();

  if (zoneLocations.find(start) != zoneLocations.end())
  {
    auto neighbors = adjList.find(start);
    if (neighbors != adjList.end())
    {
      for (auto connection : neighbors->second)
      {
        if (connection.isOpen && zoneLocations.find(connection.destinationID) != zoneLocations.end() && visited.find(connection.destinationID) == visited.end())
        {
          minPQ.emplace(connection.travelTime, connection.destinationID);
        }
      }
    }
  }


  while (zoneLocations.size() != visited.size())
  {
    if (!minPQ.empty())
    {
      auto current = minPQ.top();
      minPQ.pop();

      if (visited.find(current.second) == visited.end())
      {
        visited.insert(current.second);
        totalCost += current.first;
        auto next = adjList.find(current.second);
        if (next != adjList.end())
        {
          for (auto connection : next->second)
          {
            if (connection.isOpen && zoneLocations.find(connection.destinationID) != zoneLocations.end() && visited.find(connection.destinationID) == visited.end())
            {
              minPQ.emplace(connection.travelTime, connection.destinationID);
            }
          }
        }
      }
    }
    else if (minPQ.empty() || !zoneLocations.empty())
    {
      return 0;
    }
  }
  return totalCost;
}


void Graph::printStudentZone(const std::string& studentID, const studentRegistry& registry, const std::unordered_map<std::string, int>& classLocations) const
{

  std::unordered_map<int, int> predecessors;

  const auto* currentStudent = registry.findStudent(studentID);
  if (currentStudent == nullptr)
  {
    return;
  }

  const auto result = printShortestEdgesHelper(currentStudent->locationID, predecessors);

  // Populate zoneLocations for MST

  std::set<int> zoneLocations;
  zoneLocations.insert(currentStudent->locationID);

  for (const auto& classCode : currentStudent->classCodes)
  {
    auto location = classLocations.find(classCode);
    if (location != classLocations.end())
    {
      auto classRoom = location->second;
      if (result.find(classRoom) != result.end())
      {
        while (classRoom != currentStudent->locationID)
        {
          auto classPredecessor = predecessors.find(classRoom);
          if (classPredecessor != predecessors.end())
          {
            zoneLocations.insert(classRoom);
            classRoom = classPredecessor->second;
          }
          else if (classPredecessor == predecessors.end())
          {
            return;
          }
        }
      }
    }
  }
  const int zoneCost = mstHelper(zoneLocations);
  std::cout << "Student Zone Cost For " << currentStudent->name << ": " << zoneCost << std::endl;
}