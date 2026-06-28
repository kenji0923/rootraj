# rootraj API reference

`rootraj` is a CERN ROOT library for analyzing charged-particle trajectory
recordings.  It separates the file-format parser from the geometric analysis, so
the same analysis runs over any trajectory source once a reader for that format
exists.

## Architecture

The library is split into four small units under `src/core/`:

| Unit            | Header                        | Responsibility                                                        |
| --------------- | ----------------------------- | -------------------------------------------------------------------- |
| `Trajectory`    | `rootraj/trajectory.h`        | Format-agnostic `TrajectoryPoint` and the `TrajectoryReader` interface. |
| `SimionReader`  | `rootraj/simion_reader.h`     | `SimionCsvReader` — reads SIMION trajectory CSV into points.          |
| `PlaneAnalysis` | `rootraj/plane_analysis.h`    | Plane definitions and per-ion crossing analysis over any reader.      |
| `PlaneGraphics` | `rootraj/plane_graphics.h`    | Builds ROOT `TGraph` scatter plots from crossing results.            |

The analysis (`PlaneAnalysis`) depends only on the abstract `TrajectoryReader`,
never on a concrete format.  Supporting a new trajectory format means writing one
new `TrajectoryReader` subclass; no analysis or graphics code changes.

## Reading a trajectory

```cpp
rootraj::SimionCsvReader reader("trajectory.csv");
rootraj::TrajectoryPoint point;
while (reader.ReadNext(&point)) {
  // use point.ion_number, point.x, point.vx, point.splat, ...
}
```

`ReadAllPoints(reader)` drains a reader into a `std::vector<TrajectoryPoint>` for
callers that prefer random access.

### Adding a new format

```cpp
class MyFormatReader : public rootraj::TrajectoryReader {
 public:
  bool ReadNext(rootraj::TrajectoryPoint* point) override {
    // fill *point from your source; return false at end of stream.
  }
};
```

Pass an instance to `AnalyzeTrajectoryPlanes` exactly like `SimionCsvReader`.

## Plane-crossing analysis

A `PlaneDefinition` is a point on the plane plus a normal direction given in
spherical angles (`polar_deg` from +z, `azimuth_deg` in the xy plane).

```cpp
std::vector<rootraj::PlaneDefinitionPtr> planes = {
    std::make_shared<rootraj::PlaneDefinition>(
        rootraj::PlaneDefinition{"detector", TVector3(0, 0, 664.0), 0, 0}),
};

rootraj::SimionCsvReader reader("trajectory.csv");
auto statuses_by_plane = rootraj::AnalyzeTrajectoryPlanes(reader, planes);
```

`AnalyzeTrajectoryPlanes` streams the reader once and returns, for each plane,
one `IonPlaneStatus` per ion.  Each status records whether the ion `kCrossed`,
`kSplatBefore`, or had `kNoCrossing`, the interpolated crossing state, and the
final observed state.

## Graphs

```cpp
auto location_graphs = rootraj::MakeCrossingLocationGraphs(statuses_by_plane);
auto velocity_graphs = rootraj::MakeCrossingVelocityGraphs(statuses_by_plane);
```

Each graph projects the crossing point (or velocity) onto a deterministic
plane-local `u`/`v` basis.  The caller owns the returned `TGraph` pointers.
