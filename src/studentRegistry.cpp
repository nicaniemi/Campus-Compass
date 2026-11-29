#include "studentRegistry.h"

#include <utility>
#include <regex>
#include "student.h"

bool studentRegistry::insert(const std::string& studentName, std::string studentID, const int locationID, const std::vector<std::string>& classCodes)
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

bool studentRegistry::remove(const std::string& studentID)
{
  if (students.find(studentID) != students.end())
  {
    students.erase(studentID);
  }

  else
  {
    return false;
  }
  return true;
}

bool studentRegistry::dropClass(const std::string& studentID, const std::string& classCode)
{

  const auto currentStudent = students.find(studentID);

  if (currentStudent == students.end()) // Base case, if student doesn't exist
  {
    return false;
  }

  auto& codes = currentStudent->second.classCodes;

  for (std::size_t i = 0; i < codes.size(); i++)
  {
    if (codes[i] == classCode)
    {
      codes.erase(codes.begin() + i);
      if (codes.empty())
      {
        remove(currentStudent->first);
      }
      return true;
    }
  }
  return false;
}

bool studentRegistry::replaceClass(const std::string& studentID, const std::string& classCodeOld, const std::string& classCodeNew)
{
  const auto currentStudent = students.find(studentID);

  if (currentStudent == students.end()) // Base case, false if student doesn't exist
  {
    return false;
  }

  auto& codes = currentStudent->second.classCodes;
  const auto& oldCode = std::find(codes.begin(), codes.end(), classCodeOld);
  const auto& newCode = std::find(codes.begin(), codes.end(), classCodeNew);

  if (!regex_match(classCodeNew, std::regex("^[A-Z]{3}[0-9]{4}")))
  {
    return false;
  }

  if (oldCode == codes.end() || newCode != codes.end())
  {
    return false;
  }

  else
  {
    std::replace(codes.begin(), codes.end(), classCodeOld, classCodeNew);
    return true;
  }
  return false;
}

const Student* studentRegistry::findStudent(const std::string& studentID) const
{
  auto student = students.find(studentID);

  if (student == students.end())
  {
    return nullptr;
  }

  else
  {
    return &student->second;
  }
}


