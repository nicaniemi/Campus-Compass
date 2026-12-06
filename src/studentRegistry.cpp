#include "studentRegistry.h"

#include <utility>
#include <regex>
#include "student.h"

bool studentRegistry::insert(const std::string& studentName, std::string studentID, const int locationID, const std::vector<std::string>& classCodes)
{
  if (students.find(studentID) != students.end()) // If the student is in students
  {
    return false;
  }

  // Ensure name and ID are valid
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
  if (students.find(studentID) != students.end()) // If the student is in students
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

bool studentRegistry::replaceClass(const std::string& studentID, const std::string& classCodeOld, const std::string& classCodeNew, const std::unordered_map<std::string, int>& classLocations)
{
  const auto currentStudent = students.find(studentID);

  if (currentStudent == students.end()) // Base case, false if student doesn't exist
  {
    return false;
  }

  // Get all of the student's classes
  auto& codes = currentStudent->second.classCodes;
  const auto& oldCode = std::find(codes.begin(), codes.end(), classCodeOld);
  const auto& newCode = std::find(codes.begin(), codes.end(), classCodeNew);

  // Ensure class code is valid
  if (!regex_match(classCodeNew, std::regex("^[A-Z]{3}[0-9]{4}")))
  {
    return false;
  }

  // If the student isn't taking the class we want to replace
  if (oldCode == codes.end() || newCode != codes.end())
  {
    return false;
  }

  if (newCode == codes.end() || classLocations.find(*newCode) == classLocations.end())
  {
    return false;
  }

  else
  {
    std::replace(codes.begin(), codes.end(), classCodeOld, classCodeNew); // Replace the old class with the new
    return true;
  }
  return false;
}

const Student* studentRegistry::findStudent(const std::string& studentID) const // Return the student given an ID
{
  const auto student = students.find(studentID);

  if (student == students.end())
  {
    return nullptr;
  }

  else
  {
    return &student->second;
  }
}

int studentRegistry::removeClass(const std::string& classCode, const std::unordered_map<std::string, int>& classLocations)
{
  // Base case, don't do anything if the class isn't valid
  if (!regex_match(classCode, std::regex("^[A-Z]{3}[0-9]{4}")))
  {
    return 0;
  }

  if (classLocations.find(classCode) == classLocations.end())
  {
    return 0;
  }

  std::vector<std::string> studentIDs;
  int dropped = 0;

  for (const auto& student : students)
  {
    for (size_t i = 0; i < student.second.classCodes.size(); i++) // Iterate through students classes and store IDs of all student's in the class to remove
    {
      if (student.second.classCodes[i] == classCode)
      {
        studentIDs.push_back(student.first);
        break;
      }
    }
  }

  for (const auto& studentID : studentIDs)
  {
    if (dropClass(studentID, classCode) == true) // If the class is dropped, increment the # of students who had it dropped
    {
      dropped += 1;
    }
  }
  return dropped;
}