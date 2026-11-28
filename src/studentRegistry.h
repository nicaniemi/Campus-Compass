#ifndef CAMPUS_COMPASS_STUDENTREGISTRY_H
#define CAMPUS_COMPASS_STUDENTREGISTRY_H
#include "student.h"
#include <string>
#include <vector>
#include <unordered_map>

class studentRegistry
{
  std::unordered_map<std::string, Student> students;
public:
  bool insert(std::string studentName, std::string studentID, int locationID, const std::vector<std::string>& classCodes);
  bool remove(std::string studentID);

};

#endif // CAMPUS_COMPASS_STUDENTREGISTRY_H
