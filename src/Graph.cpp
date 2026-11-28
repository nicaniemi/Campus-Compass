#include <vector>
#include <utility>
#include <queue>
#include <set>
#include "Graph.h"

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
