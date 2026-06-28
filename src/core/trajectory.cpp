/**
 * @file trajectory.cpp
 * @brief Implementation of format-agnostic trajectory helpers.
 */

#ifndef ROOTRAJ_USED_IN_INTERPRETER
#include <rootraj/trajectory.h>
#endif

#include <vector>

namespace rootraj {

std::vector<TrajectoryPoint> ReadAllPoints(TrajectoryReader& reader) {
  std::vector<TrajectoryPoint> points;
  TrajectoryPoint point;
  while (reader.ReadNext(&point)) {
    points.push_back(point);
  }
  return points;
}

}  // namespace rootraj
