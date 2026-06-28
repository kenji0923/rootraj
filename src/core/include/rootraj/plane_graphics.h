/**
 * @file plane_graphics.h
 * @brief Build ROOT graphs from plane-crossing analysis results.
 */

#ifndef ROOTRAJ_PLANE_GRAPHICS_H_
#define ROOTRAJ_PLANE_GRAPHICS_H_

#include <vector>

#include <TGraph.h>

#ifndef ROOTRAJ_USED_IN_INTERPRETER
#include <rootraj/plane_analysis.h>
#endif

namespace rootraj {

/**
 * @brief Build a plane-local scatter plot of crossing locations.
 *
 * The returned graph contains one point for each ion whose status is
 * @c CrossingStatus::kCrossed.  The global crossing point is projected onto a
 * deterministic local basis on the plane stored in @c IonPlaneStatus::plane.
 *
 * The graph x coordinate is the local @c u coordinate and the graph y
 * coordinate is the local @c v coordinate, both in the same length unit as the
 * input trajectory.  For a plane normal along positive z with zero azimuth,
 * these are equivalent to @c x - center.x and @c y - center.y.
 *
 * The caller owns the returned @c TGraph pointer.
 *
 * @throws std::invalid_argument if a crossed status has a null plane pointer.
 */
TGraph* MakeCrossingLocationGraph(const std::vector<IonPlaneStatus>& statuses);

/**
 * @brief Build one plane-local crossing-location graph per status set.
 *
 * @param statuses_by_plane Status vectors returned by
 *        @c AnalyzeTrajectoryPlanes.
 * @return One caller-owned @c TGraph pointer per input status vector.
 */
std::vector<TGraph*> MakeCrossingLocationGraphs(
    const std::vector<std::vector<IonPlaneStatus>>& statuses_by_plane);

/**
 * @brief Build a plane-local scatter plot of crossing velocities.
 *
 * The returned graph contains one point for each ion whose status is
 * @c CrossingStatus::kCrossed.  The interpolated global velocity is projected
 * onto the same deterministic local basis used by
 * @c MakeCrossingLocationGraph.
 *
 * The graph x coordinate is @c v_u and the graph y coordinate is @c v_v.  For
 * a plane normal along positive z with zero azimuth, these are equivalent to
 * @c vx and @c vy.
 *
 * The caller owns the returned @c TGraph pointer.
 *
 * @throws std::invalid_argument if a crossed status has a null plane pointer.
 */
TGraph* MakeCrossingVelocityGraph(const std::vector<IonPlaneStatus>& statuses);

/**
 * @brief Build one plane-local crossing-velocity graph per status set.
 *
 * @param statuses_by_plane Status vectors returned by
 *        @c AnalyzeTrajectoryPlanes.
 * @return One caller-owned @c TGraph pointer per input status vector.
 */
std::vector<TGraph*> MakeCrossingVelocityGraphs(
    const std::vector<std::vector<IonPlaneStatus>>& statuses_by_plane);

}  // namespace rootraj

#endif  // ROOTRAJ_PLANE_GRAPHICS_H_
