#include "studentRegistry.h"

#include <utility>
#include <regex>
#include "student.h"

bool studentRegistry::insert(std::string studentName, std::string studentID, int locationID, const std::vector<std::string>& classCodes)
{
  if (students.find(studentID) != students.end())
  {
    return false;
  }

  if (!regex_match(studentName, std::regex("^[A-Za-z ]+")))
  {
    return false;
  }

  if (!regex_match(studentID, std::regex("^[0-9]{8}")))
  {
    return false;
  }

  else
  {
    Student newStudent{studentName, studentID, locationID, classCodes};
    return students.emplace(studentID, newStudent).second;
  }
}

