/**
 * @file plane_analysis.cpp
 * @brief Implementation of plane-crossing analysis.
 */

#ifndef ROOTRAJ_USED_IN_INTERPRETER
#include <rootraj/plane_analysis.h>
#include <rootraj/trajectory.h>
#endif

#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

#include <TMath.h>
#include <TVector3.h>

namespace rootraj {
namespace {

constexpr double kEpsilon = 1.0e-12;

struct PlaneState {
  PlaneDefinitionPtr definition;
  TVector3 normal;
};

struct CurrentIonPlaneState {
  bool crossed = false;
  IonPlaneStatus status;
};

TVector3 Position(const TrajectoryPoint& point) {
  return TVector3(point.x, point.y, point.z);
}

double SignedDistanceToPlane(const TrajectoryPoint& point,
                             const PlaneState& plane) {
  return (Position(point) - plane.definition->center).Dot(plane.normal);
}

TVector3 NormalFromAngles(double polar_deg, double azimuth_deg) {
  const double polar_rad = polar_deg * TMath::DegToRad();
  const double azimuth_rad = azimuth_deg * TMath::DegToRad();
  return TVector3(std::sin(polar_rad) * std::cos(azimuth_rad),
                  std::sin(polar_rad) * std::sin(azimuth_rad),
                  std::cos(polar_rad));
}

IonPlaneStatus MakeStatusFromPoint(PlaneDefinitionPtr plane, int ion_number,
                                   CrossingStatus status,
                                   const TrajectoryPoint& state,
                                   const TrajectoryPoint& final_state) {
  IonPlaneStatus ion_status;
  ion_status.plane = plane;
  ion_status.ion_number = ion_number;
  ion_status.status = status;

  ion_status.tof = state.tof;
  ion_status.x = state.x;
  ion_status.y = state.y;
  ion_status.z = state.z;
  ion_status.vx = state.vx;
  ion_status.vy = state.vy;
  ion_status.vz = state.vz;
  ion_status.splat = state.splat;

  ion_status.final_tof = final_state.tof;
  ion_status.final_x = final_state.x;
  ion_status.final_y = final_state.y;
  ion_status.final_z = final_state.z;
  ion_status.final_vx = final_state.vx;
  ion_status.final_vy = final_state.vy;
  ion_status.final_vz = final_state.vz;
  ion_status.final_splat = final_state.splat;
  return ion_status;
}

TrajectoryPoint InterpolatePoints(const TrajectoryPoint& previous,
                                  const TrajectoryPoint& current,
                                  double fraction) {
  const auto lerp = [fraction](double a, double b) {
    return a + fraction * (b - a);
  };

  TrajectoryPoint point;
  point.ion_number = previous.ion_number;
  point.tof = lerp(previous.tof, current.tof);
  point.x = lerp(previous.x, current.x);
  point.y = lerp(previous.y, current.y);
  point.z = lerp(previous.z, current.z);
  point.vx = lerp(previous.vx, current.vx);
  point.vy = lerp(previous.vy, current.vy);
  point.vz = lerp(previous.vz, current.vz);
  point.splat = std::abs(fraction) < kEpsilon ? previous.splat : current.splat;
  return point;
}

bool CrossesPlane(double previous_distance, double current_distance) {
  if (std::abs(previous_distance) < kEpsilon ||
      std::abs(current_distance) < kEpsilon) {
    return true;
  }
  return (previous_distance < 0.0 && current_distance > 0.0) ||
         (previous_distance > 0.0 && current_distance < 0.0);
}

double CrossingFraction(double previous_distance, double current_distance) {
  if (std::abs(previous_distance) < kEpsilon) {
    return 0.0;
  }
  if (std::abs(current_distance) < kEpsilon) {
    return 1.0;
  }
  return previous_distance / (previous_distance - current_distance);
}

void InitializeIonPlaneStates(
    int ion_number, const std::vector<PlaneState>& planes,
    const TrajectoryPoint& first_point,
    std::vector<CurrentIonPlaneState>* ion_plane_states) {
  ion_plane_states->clear();
  ion_plane_states->resize(planes.size());
  for (CurrentIonPlaneState& plane_state : *ion_plane_states) {
    plane_state.status.ion_number = ion_number;
  }

  for (std::size_t plane_index = 0; plane_index < planes.size();
       ++plane_index) {
    const double distance =
        SignedDistanceToPlane(first_point, planes[plane_index]);
    if (std::abs(distance) < kEpsilon) {
      (*ion_plane_states)[plane_index].crossed = true;
      (*ion_plane_states)[plane_index].status = MakeStatusFromPoint(
          planes[plane_index].definition, ion_number, CrossingStatus::kCrossed,
          first_point, first_point);
    }
  }
}

void CheckCrossingsForSegment(
    const TrajectoryPoint& previous_point, const TrajectoryPoint& current_point,
    const std::vector<PlaneState>& planes,
    std::vector<CurrentIonPlaneState>* ion_plane_states) {
  for (std::size_t plane_index = 0; plane_index < planes.size();
       ++plane_index) {
    CurrentIonPlaneState& plane_status = (*ion_plane_states)[plane_index];
    if (plane_status.crossed) {
      continue;
    }

    const PlaneState& plane = planes[plane_index];
    const double previous_distance =
        SignedDistanceToPlane(previous_point, plane);
    const double current_distance =
        SignedDistanceToPlane(current_point, plane);
    if (!CrossesPlane(previous_distance, current_distance)) {
      continue;
    }

    const double fraction =
        CrossingFraction(previous_distance, current_distance);
    const TrajectoryPoint crossing_point =
        InterpolatePoints(previous_point, current_point, fraction);

    plane_status.crossed = true;
    plane_status.status = MakeStatusFromPoint(
        plane.definition, current_point.ion_number, CrossingStatus::kCrossed,
        crossing_point, current_point);
  }
}

void FinalizeIon(const TrajectoryPoint& final_point,
                 const std::vector<PlaneState>& planes,
                 std::vector<CurrentIonPlaneState>* ion_plane_states,
                 std::vector<std::vector<IonPlaneStatus>>* results_by_plane) {
  for (std::size_t plane_index = 0; plane_index < ion_plane_states->size();
       ++plane_index) {
    CurrentIonPlaneState& plane_state = (*ion_plane_states)[plane_index];
    if (!plane_state.crossed) {
      const CrossingStatus status = final_point.splat != 0
                                        ? CrossingStatus::kSplatBefore
                                        : CrossingStatus::kNoCrossing;
      plane_state.status = MakeStatusFromPoint(planes[plane_index].definition,
                                               final_point.ion_number, status,
                                               final_point, final_point);
    } else {
      plane_state.status.final_tof = final_point.tof;
      plane_state.status.final_x = final_point.x;
      plane_state.status.final_y = final_point.y;
      plane_state.status.final_z = final_point.z;
      plane_state.status.final_vx = final_point.vx;
      plane_state.status.final_vy = final_point.vy;
      plane_state.status.final_vz = final_point.vz;
      plane_state.status.final_splat = final_point.splat;
    }

    (*results_by_plane)[plane_index].push_back(plane_state.status);
  }
}

std::vector<PlaneState> MakePlaneStates(
    const std::vector<PlaneDefinitionPtr>& planes) {
  std::vector<PlaneState> plane_states;
  plane_states.reserve(planes.size());
  for (const PlaneDefinitionPtr& plane : planes) {
    if (!plane) {
      throw std::invalid_argument("Plane definition pointer must not be null");
    }
    PlaneState state;
    state.definition = plane;
    state.normal = NormalFromAngles(plane->polar_deg, plane->azimuth_deg);
    plane_states.push_back(state);
  }
  return plane_states;
}

}  // namespace

std::string CrossingStatusToString(CrossingStatus status) {
  switch (status) {
    case CrossingStatus::kCrossed:
      return "crossed";
    case CrossingStatus::kSplatBefore:
      return "splat_before";
    case CrossingStatus::kNoCrossing:
      return "no_crossing";
  }
  return "unknown";
}

std::vector<std::vector<IonPlaneStatus>> AnalyzeTrajectoryPlanes(
    TrajectoryReader& reader, const std::vector<PlaneDefinitionPtr>& planes) {
  std::vector<std::vector<IonPlaneStatus>> results_by_plane(planes.size());
  if (planes.empty()) {
    return results_by_plane;
  }

  const std::vector<PlaneState> plane_states = MakePlaneStates(planes);

  bool has_current_ion = false;
  int current_ion_number = 0;
  TrajectoryPoint previous_point;
  TrajectoryPoint final_point;
  std::vector<CurrentIonPlaneState> current_ion_plane_states;

  TrajectoryPoint point;
  while (reader.ReadNext(&point)) {
    if (!has_current_ion) {
      has_current_ion = true;
      current_ion_number = point.ion_number;
      previous_point = point;
      final_point = point;
      InitializeIonPlaneStates(current_ion_number, plane_states, point,
                               &current_ion_plane_states);
      continue;
    }

    if (point.ion_number != current_ion_number) {
      FinalizeIon(final_point, plane_states, &current_ion_plane_states,
                  &results_by_plane);

      current_ion_number = point.ion_number;
      previous_point = point;
      final_point = point;
      InitializeIonPlaneStates(current_ion_number, plane_states, point,
                               &current_ion_plane_states);
      continue;
    }

    CheckCrossingsForSegment(previous_point, point, plane_states,
                             &current_ion_plane_states);
    previous_point = point;
    final_point = point;
  }

  if (has_current_ion) {
    FinalizeIon(final_point, plane_states, &current_ion_plane_states,
                &results_by_plane);
  }

  return results_by_plane;
}

std::vector<IonPlaneStatus> AnalyzeTrajectoryPlane(TrajectoryReader& reader,
                                                   PlaneDefinitionPtr plane) {
  const std::vector<std::vector<IonPlaneStatus>> results =
      AnalyzeTrajectoryPlanes(reader,
                              std::vector<PlaneDefinitionPtr>{plane});
  return results.empty() ? std::vector<IonPlaneStatus>() : results[0];
}

}  // namespace rootraj
