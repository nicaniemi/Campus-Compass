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
  bool insert(const std::string& studentName, std::string studentID, int locationID, const std::vector<std::string>& classCodes);
  bool remove(const std::string& studentID);
  bool dropClass(const std::string& studentID, const std::string& classCode);
  bool replaceClass(const std::string& studentID, const std::string& classCodeOld, const std::string& classCodeNew, const std::unordered_map<std::string, int>& classLocations);
  int removeClass(const std::string& classCode, const std::unordered_map<std::string, int>& classLocations);
  const Student* findStudent(const std::string& studentID) const;
};

#endif // CAMPUS_COMPASS_STUDENTREGISTRY_H
