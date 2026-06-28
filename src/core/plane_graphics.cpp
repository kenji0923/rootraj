/**
 * @file plane_graphics.cpp
 * @brief Implementation of graph builders for plane-crossing results.
 */

#ifndef ROOTRAJ_USED_IN_INTERPRETER
#include <rootraj/plane_graphics.h>
#include <rootraj/plane_analysis.h>
#endif

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include <TAxis.h>
#include <TGraph.h>
#include <TMath.h>
#include <TVector3.h>

namespace rootraj {
namespace {

TVector3 PlaneUAxis(const PlaneDefinition& plane) {
  const double polar_rad = plane.polar_deg * TMath::DegToRad();
  const double azimuth_rad = plane.azimuth_deg * TMath::DegToRad();
  return TVector3(std::cos(polar_rad) * std::cos(azimuth_rad),
                  std::cos(polar_rad) * std::sin(azimuth_rad),
                  -std::sin(polar_rad));
}

TVector3 PlaneVAxis(const PlaneDefinition& plane) {
  const double azimuth_rad = plane.azimuth_deg * TMath::DegToRad();
  return TVector3(-std::sin(azimuth_rad), std::cos(azimuth_rad), 0.0);
}

std::string GraphNameFromStatuses(const std::vector<IonPlaneStatus>& statuses,
                                  const std::string& prefix,
                                  const std::string& fallback) {
  for (const IonPlaneStatus& status : statuses) {
    if (status.plane && !status.plane->name.empty()) {
      return prefix + status.plane->name;
    }
  }
  return fallback;
}

std::string GraphTitleFromStatuses(const std::vector<IonPlaneStatus>& statuses,
                                   const std::string& prefix,
                                   const std::string& fallback) {
  for (const IonPlaneStatus& status : statuses) {
    if (status.plane && !status.plane->name.empty()) {
      return prefix + status.plane->name;
    }
  }
  return fallback;
}

}  // namespace

TGraph* MakeCrossingLocationGraph(const std::vector<IonPlaneStatus>& statuses) {
  TGraph* graph = new TGraph();
  graph->SetName(
      GraphNameFromStatuses(statuses, "g_crossing_locations_",
                            "g_crossing_locations")
          .c_str());
  graph->SetTitle(
      GraphTitleFromStatuses(statuses, "Crossing locations: ",
                             "Crossing locations")
          .c_str());

  int point_index = 0;
  for (const IonPlaneStatus& status : statuses) {
    if (status.status != CrossingStatus::kCrossed) {
      continue;
    }
    if (!status.plane) {
      throw std::invalid_argument(
          "Crossed ion status has a null plane definition pointer");
    }

    const TVector3 relative =
        TVector3(status.x, status.y, status.z) - status.plane->center;
    const double local_u = relative.Dot(PlaneUAxis(*status.plane));
    const double local_v = relative.Dot(PlaneVAxis(*status.plane));
    graph->SetPoint(point_index, local_u, local_v);
    ++point_index;
  }

  graph->GetXaxis()->SetTitle("u (mm)");
  graph->GetYaxis()->SetTitle("v (mm)");

  return graph;
}

std::vector<TGraph*> MakeCrossingLocationGraphs(
    const std::vector<std::vector<IonPlaneStatus>>& statuses_by_plane) {
  std::vector<TGraph*> graphs;
  graphs.reserve(statuses_by_plane.size());
  for (const std::vector<IonPlaneStatus>& statuses : statuses_by_plane) {
    graphs.push_back(MakeCrossingLocationGraph(statuses));
  }
  return graphs;
}

TGraph* MakeCrossingVelocityGraph(const std::vector<IonPlaneStatus>& statuses) {
  TGraph* graph = new TGraph();
  graph->SetName(
      GraphNameFromStatuses(statuses, "g_crossing_velocities_",
                            "g_crossing_velocities")
          .c_str());
  graph->SetTitle(
      GraphTitleFromStatuses(statuses, "Crossing velocities: ",
                             "Crossing velocities")
          .c_str());

  int point_index = 0;
  for (const IonPlaneStatus& status : statuses) {
    if (status.status != CrossingStatus::kCrossed) {
      continue;
    }
    if (!status.plane) {
      throw std::invalid_argument(
          "Crossed ion status has a null plane definition pointer");
    }

    const TVector3 velocity(status.vx, status.vy, status.vz);
    const double velocity_u = velocity.Dot(PlaneUAxis(*status.plane));
    const double velocity_v = velocity.Dot(PlaneVAxis(*status.plane));
    graph->SetPoint(point_index, velocity_u, velocity_v);
    ++point_index;
  }

  graph->GetXaxis()->SetTitle("v_{u} (mm/us)");
  graph->GetYaxis()->SetTitle("v_{v} (mm/us)");

  return graph;
}

std::vector<TGraph*> MakeCrossingVelocityGraphs(
    const std::vector<std::vector<IonPlaneStatus>>& statuses_by_plane) {
  std::vector<TGraph*> graphs;
  graphs.reserve(statuses_by_plane.size());
  for (const std::vector<IonPlaneStatus>& statuses : statuses_by_plane) {
    graphs.push_back(MakeCrossingVelocityGraph(statuses));
  }
  return graphs;
}

}  // namespace rootraj
