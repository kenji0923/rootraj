/**
 * @file plane_analysis.h
 * @brief Plane-crossing analysis of ion trajectories.
 */

#ifndef ROOTRAJ_PLANE_ANALYSIS_H_
#define ROOTRAJ_PLANE_ANALYSIS_H_

#include <memory>
#include <string>
#include <vector>

#include <TVector3.h>

namespace rootraj {

class TrajectoryReader;

/**
 * @brief Plane definition used to inspect trajectory crossings.
 *
 * The plane is specified by one point on the plane and the direction of its
 * normal vector.  The normal direction uses the usual spherical coordinate
 * convention:
 *
 * - @c polar_deg is the polar angle measured from the positive z axis.
 * - @c azimuth_deg is the azimuthal angle in the xy plane, measured from the
 *   positive x axis toward the positive y axis.
 *
 * All coordinates must be in the same coordinate system as the trajectory
 * source, normally ion-optics workbench millimeters.
 */
struct PlaneDefinition {
  std::string name;
  TVector3 center;
  double polar_deg = 0.0;
  double azimuth_deg = 0.0;
};

using PlaneDefinitionPtr = std::shared_ptr<const PlaneDefinition>;

/**
 * @brief Final classification of one ion relative to one plane.
 */
enum class CrossingStatus {
  /** The ion crossed the plane. The crossing state is interpolated. */
  kCrossed,
  /** The ion did not cross the plane before reaching a nonzero splat code. */
  kSplatBefore,
  /** The trajectory ended without crossing and without a nonzero splat code. */
  kNoCrossing,
};

/**
 * @brief Status of one ion at one plane.
 *
 * If @c status is @c CrossingStatus::kCrossed, the first group of state
 * variables describes the interpolated crossing state.  If the ion did not
 * cross the plane, those variables are set to the final trajectory state.
 *
 * The @c final_* variables always contain the last point observed for this ion
 * in the trajectory stream.  This makes it possible to inspect where an ion
 * splatted or where an incomplete trajectory ended.
 */
struct IonPlaneStatus {
  PlaneDefinitionPtr plane;
  int ion_number = 0;
  CrossingStatus status = CrossingStatus::kNoCrossing;

  double tof = 0.0;
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;
  double vx = 0.0;
  double vy = 0.0;
  double vz = 0.0;
  int splat = 0;

  double final_tof = 0.0;
  double final_x = 0.0;
  double final_y = 0.0;
  double final_z = 0.0;
  double final_vx = 0.0;
  double final_vy = 0.0;
  double final_vz = 0.0;
  int final_splat = 0;
};

/**
 * @brief Converts a crossing status to a stable string.
 */
std::string CrossingStatusToString(CrossingStatus status);

/**
 * @brief Analyze a trajectory stream against multiple planes.
 *
 * This function post-processes a trajectory recording after a fly run.  It
 * consumes the reader once and, for each input plane, returns one
 * @c IonPlaneStatus per ion.  Consecutive trajectory samples are tested by
 * signed distance to the plane; the first crossing is linearly interpolated in
 * time, position, velocity, and splat code.
 *
 * The reader fully decouples this analysis from the input file format.  Any
 * @c TrajectoryReader works; see @c SimionCsvReader for the SIMION format.
 *
 * Points are expected to be sorted by ion number and trajectory time, as in the
 * usual trajectory recording output.
 *
 * Example ROOT usage:
 *
 * @code
 * .L rootraj/rootraj.h
 *
 * std::vector<rootraj::PlaneDefinitionPtr> planes = {
 *     std::make_shared<rootraj::PlaneDefinition>(
 *         rootraj::PlaneDefinition{
 *             "rods_back", TVector3(0.0, 0.0, 237.115785), 0.0, 0.0}),
 * };
 *
 * rootraj::SimionCsvReader reader(
 *     "result/test_initial_distribution/QPIG_transport_trajectory.csv");
 * auto statuses_by_plane = rootraj::AnalyzeTrajectoryPlanes(reader, planes);
 * @endcode
 *
 * @param reader Trajectory source, consumed once.
 * @param planes Plane definitions to evaluate.
 * @return A vector aligned with @p planes.  Element @c i contains the ion
 *         statuses for @c planes[i].
 */
std::vector<std::vector<IonPlaneStatus>> AnalyzeTrajectoryPlanes(
    TrajectoryReader& reader, const std::vector<PlaneDefinitionPtr>& planes);

/**
 * @brief Analyze a trajectory stream against one plane.
 *
 * Convenience wrapper around @c AnalyzeTrajectoryPlanes for scripts that only
 * need one plane.
 *
 * @param reader Trajectory source, consumed once.
 * @param plane Plane definition to evaluate.
 * @return Ion statuses for @p plane.
 */
std::vector<IonPlaneStatus> AnalyzeTrajectoryPlane(TrajectoryReader& reader,
                                                   PlaneDefinitionPtr plane);

}  // namespace rootraj

#endif  // ROOTRAJ_PLANE_ANALYSIS_H_
