/**
 * @file simion_reader.h
 * @brief Trajectory reader for SIMION trajectory-recording CSV files.
 */

#ifndef ROOTRAJ_SIMION_READER_H_
#define ROOTRAJ_SIMION_READER_H_

#include <fstream>
#include <string>

#ifndef ROOTRAJ_USED_IN_INTERPRETER
#include <rootraj/trajectory.h>
#endif

namespace rootraj {

/**
 * @brief Streams trajectory points from a SIMION trajectory CSV file.
 *
 * The expected file is the trajectory recording produced by a SIMION fly run,
 * with a single header line followed by one row per sample:
 *
 * @code
 * ion_number,tof,x,y,z,vx,vy,vz,splat
 * @endcode
 *
 * The header line is consumed on construction.  Each subsequent non-empty line
 * is parsed into a @c TrajectoryPoint.  To read a different file format, write a
 * separate @c TrajectoryReader subclass rather than extending this one.
 */
class SimionCsvReader : public TrajectoryReader {
 public:
  /**
   * @brief Open a SIMION trajectory CSV and skip its header line.
   *
   * @param path Path to the SIMION trajectory CSV file.
   * @throws std::runtime_error if the file cannot be opened.
   */
  explicit SimionCsvReader(const std::string& path);

  /**
   * @brief Read and parse the next CSV data row.
   *
   * @param point Destination for the parsed point.
   * @return @c true if a row was read, @c false at end of file.
   * @throws std::runtime_error if a non-empty row cannot be parsed.
   */
  bool ReadNext(TrajectoryPoint* point) override;

 private:
  std::string path_;
  std::ifstream input_;
  int line_number_ = 0;
};

}  // namespace rootraj

#endif  // ROOTRAJ_SIMION_READER_H_
