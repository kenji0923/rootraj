/**
 * @file trajectory.h
 * @brief Format-agnostic trajectory data types and the reader interface.
 */

#ifndef ROOTRAJ_TRAJECTORY_H_
#define ROOTRAJ_TRAJECTORY_H_

#include <vector>

/**
 * @namespace rootraj
 * @brief Main namespace for the ROOT trajectory analyzer library.
 */
namespace rootraj {

/**
 * @brief One sampled state of one ion along its trajectory.
 *
 * All coordinates are expressed in the coordinate system of the source file
 * (normally ion-optics workbench millimeters and microseconds).  This struct is
 * deliberately format independent: every concrete @c TrajectoryReader fills the
 * same fields, so downstream analysis never depends on the input file format.
 */
struct TrajectoryPoint {
  int ion_number = 0;
  double tof = 0.0;
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;
  double vx = 0.0;
  double vy = 0.0;
  double vz = 0.0;
  int splat = 0;
};

/**
 * @brief Abstract sequential source of trajectory points.
 *
 * A concrete reader translates one particular on-disk format into a stream of
 * @c TrajectoryPoint values.  Points are expected to be sorted by ion number
 * and, within one ion, by trajectory time, matching the order produced by
 * typical ion-optics trajectory recordings.
 *
 * The streaming interface lets the analyzer process arbitrarily large
 * trajectory files one point at a time, without ever holding the whole file in
 * memory.  To support a new file format, derive from this class and implement
 * @c ReadNext; no analysis code needs to change.
 */
class TrajectoryReader {
 public:
  virtual ~TrajectoryReader() = default;

  /**
   * @brief Read the next trajectory point.
   *
   * @param point Destination for the next point.  Left unspecified when the
   *        stream is exhausted.
   * @return @c true if a point was read, @c false at end of stream.
   */
  virtual bool ReadNext(TrajectoryPoint* point) = 0;
};

/**
 * @brief Drain a reader into a vector of points.
 *
 * Convenience for callers that prefer random access over streaming.  Prefer
 * passing the reader directly to the analyzer for large inputs.
 *
 * @param reader Reader to consume.
 * @return All points produced by @p reader, in stream order.
 */
std::vector<TrajectoryPoint> ReadAllPoints(TrajectoryReader& reader);

}  // namespace rootraj

#endif  // ROOTRAJ_TRAJECTORY_H_
