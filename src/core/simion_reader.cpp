/**
 * @file simion_reader.cpp
 * @brief Implementation of the SIMION trajectory CSV reader.
 */

#ifndef ROOTRAJ_USED_IN_INTERPRETER
#include <rootraj/simion_reader.h>
#include <rootraj/trajectory.h>
#endif

#include <exception>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace rootraj {
namespace {

constexpr int kSimionFieldCount = 9;

std::vector<std::string> SplitCsvLine(const std::string& line) {
  std::vector<std::string> fields;
  std::stringstream stream(line);
  std::string field;
  while (std::getline(stream, field, ',')) {
    fields.push_back(field);
  }
  return fields;
}

}  // namespace

SimionCsvReader::SimionCsvReader(const std::string& path)
    : path_(path), input_(path) {
  if (!input_.is_open()) {
    throw std::runtime_error("Failed to open SIMION trajectory file: " + path_);
  }

  // The first line is the column header; consume it so ReadNext starts on data.
  std::string header;
  if (std::getline(input_, header)) {
    ++line_number_;
  }
}

bool SimionCsvReader::ReadNext(TrajectoryPoint* point) {
  std::string line;
  while (std::getline(input_, line)) {
    ++line_number_;
    if (line.empty()) {
      continue;
    }

    const std::vector<std::string> fields = SplitCsvLine(line);
    if (static_cast<int>(fields.size()) != kSimionFieldCount) {
      throw std::runtime_error("Expected " + std::to_string(kSimionFieldCount) +
                               " CSV fields at line " +
                               std::to_string(line_number_) + " of " + path_ +
                               ", got " + std::to_string(fields.size()));
    }

    try {
      point->ion_number = std::stoi(fields[0]);
      point->tof = std::stod(fields[1]);
      point->x = std::stod(fields[2]);
      point->y = std::stod(fields[3]);
      point->z = std::stod(fields[4]);
      point->vx = std::stod(fields[5]);
      point->vy = std::stod(fields[6]);
      point->vz = std::stod(fields[7]);
      point->splat = std::stoi(fields[8]);
    } catch (const std::exception& exception) {
      throw std::runtime_error("Failed to parse SIMION trajectory line " +
                               std::to_string(line_number_) + " of " + path_ +
                               ": " + exception.what());
    }
    return true;
  }

  return false;
}

}  // namespace rootraj
