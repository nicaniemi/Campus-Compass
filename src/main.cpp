#include <iostream>
#include <iomanip>
#include <vector>
#include <unordered_map>
#include <limits>
#include <regex>

#include "data.h"
#include "loader.h"
#include "Graph.h"
#include "studentRegistry.h"


int main()
{
  // Load the data
  auto edges = loadEdges("data/edges.csv");
  auto classes = loadClasses("data/classes.csv");

  // Create a map to store the classes as the keys, and the location as the values
  std::unordered_map<std::string, int> classLocations;

  // Populate the classLocations map
  for (const auto& className : classes)
  {
    classLocations[className.classCode] = className.locationID;
  }

  // Create a graph and registry main will use for all commands
  Graph graph(edges);

  studentRegistry registry;

  // Read the first line of input as the command count
  int commandCount;

  if (!(std::cin >> commandCount) || commandCount < 0)
  {
    return 0;
  }

  // Codex helped me with this so main wouldn't get stuck with whitespace after the command count
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  std::string command;
  for (int i = 0; i < commandCount && (std::cin >> command); i++)
  {
    if (command == "remove")
    {
      std::string studentID;
      std::cin >> studentID;
      if (registry.remove(studentID))
      {
        std::cout << "successful" << std::endl;
      }
      else
      {
        std::cout << "unsuccessful" << std::endl;
      }
    }

    else if (command == "insert")
    {
      std::string line;
      std::getline(std::cin, line);

      std::istringstream input(line);
      std::string studentName;

      if (!(input >> std::quoted(studentName)))
      {
        std::cout << "unsuccessful" << std::endl;
        continue;
      }

      std::string studentID;
      if (!(input >> studentID))
      {
        std::cout << "unsuccessful" << std::endl;
        continue;
      }

      int residenceID;
      if (!(input >> residenceID))
      {
        std::cout << "unsuccessful" << std::endl;
        continue;
      }

      int classCount;
      if (!(input >> classCount))
      {
        std::cout << "unsuccessful" << std::endl;
        continue;
      }

      std::vector<std::string> classCodes;
      std::string code;

      if (classCount > 6)
      {
        std::cout << "unsuccessful" << std::endl;
        continue;
      }

      if (classCount == 0)
      {
        std::cout << "unsuccessful" << std::endl;
        continue;
      }

      const std::regex validClassCode("[A-Z]{3}[0-9]{4}");

      for (int j = 0; j < classCount; j++)
      {
        if (!(input >> code))
        {
          break;
        }

        if (!regex_match(code, validClassCode))
        {
          break;
        }

        classCodes.push_back(code);
      }

      if (static_cast<int> (classCodes.size()) == classCount && registry.insert(studentName, studentID, residenceID, classCodes))
      {
        std::cout << "successful" << std::endl;
      }

      else
      {
        std::cout << "unsuccessful" << std::endl;
      }
    }

    else if (command == "removeClass")
    {
      std::string classCode;
      std::cin >> classCode;

      const int dropped = registry.removeClass(classCode, classLocations);
      if (dropped > 0)
      {
        std::cout << dropped << std::endl;
      }
      else
      {
        std::cout << "unsuccessful" << std::endl;
      }
    }

    else if (command == "printShortestEdges")
    {
      std::string studentID;
      std::cin >> studentID;

      graph.printShortestEdges(studentID, registry, classLocations);
    }

    else if (command == "checkEdgeStatus")
    {
      int edge1;
      int edge2;

      std::cin >> edge1 >> edge2;

      auto result = graph.checkEdgeStatus(edge1, edge2);

      std::cout << result << std::endl;
    }

    else if (command == "toggleEdgesClosure")
    {
      int N;
      std::cin >> N;

      std::vector<std::pair<int, int>> closeEdges;

      for (int j = 0; j < N; j++)
      {
        int locationID1;
        int locationID2;
        std::cin >> locationID1 >> locationID2;
        closeEdges.emplace_back(locationID1, locationID2);
      }
      graph.toggleEdgesClosure(closeEdges);

      std::cout << "successful" << std::endl;
    }

    else if (command == "isConnected")
    {
      int locationID1;
      int locationID2;
      std::cin >> locationID1 >> locationID2;

      if (graph.isConnected(locationID1, locationID2) == true)
      {
        std::cout << "successful" << std::endl;
      }
      else
      {
        std::cout << "unsuccessful" << std::endl;
      }
    }

    else if (command == "dropClass")
    {
      std::string studentID;
      std::cin >> studentID;

      std::string classCode;
      std::cin >> classCode;

      auto result = registry.dropClass(studentID, classCode);

      if (result == true)
      {
        std::cout << "successful" << std::endl;
      }
      else
      {
        std::cout << "unsuccessful" << std::endl;
      }
    }

    else if (command == "replaceClass")
    {
      std::string studentID;
      std::cin >> studentID;

      std::string oldClassCode;
      std::cin >> oldClassCode;

      std::string newClassCode;
      std::cin >> newClassCode;

      auto result = registry.replaceClass(studentID, oldClassCode, newClassCode, classLocations);


      if (result == true)
      {
        std::cout << "successful" << std::endl;
      }
      else
      {
        std::cout << "unsuccessful" << std::endl;
      }
    }

    else if (command == "printStudentZone")
    {
      std::string studentID;
      std::cin >> studentID;

      graph.printStudentZone(studentID, registry, classLocations);
    }

    else
    {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "unsuccessful" << std::endl;
    }
  }
}
