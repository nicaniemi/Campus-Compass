#include <iostream>
#include <vector>
#include <unordered_map>

#include "data.h"
#include "loader.h"

int main()
{
  auto edges = loadEdges("data/edges.csv");
  auto classes = loadClasses("data/classes.csv");
  std::unordered_map<std::string, int> classLocations;
  for (const auto& className : classes)
  {
    classLocations[className.classCode] = className.locationID;
  }
}
