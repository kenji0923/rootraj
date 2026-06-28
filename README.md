# rootraj

`rootraj` is a CERN ROOT library for analyzing charged-particle **traj**ectory
recordings.  It cleanly separates the trajectory **file parser** from the
geometric **analysis**, so the same plane-crossing analysis works on any
trajectory source once a reader exists for its format.  SIMION CSV is the first
supported format.

It can be built and installed as a normal CMake/ROOT package **or** included
directly in the CERN ROOT interpreter without any build step.

---

## Key Capabilities

1. **Format-agnostic parsing (`Trajectory` / `SimionReader`)**
   * `TrajectoryReader` is an abstract, streaming source of `TrajectoryPoint`
     values.  The analyzer consumes any reader one point at a time, so files of
     any size are processed without loading them whole.
   * `SimionCsvReader` reads SIMION trajectory-recording CSV
     (`ion_number,tof,x,y,z,vx,vy,vz,splat`).  To support another format, derive
     a new `TrajectoryReader` — no analysis code changes.

2. **Plane-crossing analysis (`PlaneAnalysis`)**
   * Define planes by a point and a normal direction (spherical angles).
   * `AnalyzeTrajectoryPlanes` returns, per plane, one status per ion: whether it
     crossed, splatted first, or never reached the plane, with the interpolated
     crossing state and the final observed state.

3. **Graphs (`PlaneGraphics`)**
   * Build plane-local crossing-location and crossing-velocity `TGraph` scatter
     plots directly from the analysis results.

See [`src/document/API_REFERENCE.md`](src/document/API_REFERENCE.md) for the full
reference.

---

## Use from the ROOT interpreter (no build)

When `rootraj` sits as a sub-directory of your analysis tree, include the
top-level header.  It pulls in every public header and translation unit by
relative path, so the interpreter resolves all symbols on its own:

```cpp
#include "rootraj/rootraj.h"

void analyze() {
  std::vector<rootraj::PlaneDefinitionPtr> planes = {
      std::make_shared<rootraj::PlaneDefinition>(
          rootraj::PlaneDefinition{"detector", TVector3(0, 0, 664.0), 0, 0}),
  };

  rootraj::SimionCsvReader reader("trajectory.csv");
  auto statuses_by_plane = rootraj::AnalyzeTrajectoryPlanes(reader, planes);
  auto graphs = rootraj::MakeCrossingLocationGraphs(statuses_by_plane);
}
```

Run it with the bundled wrapper:

```bash
script/rooti analyze.cc
```

---

## Build, install, and consume

```bash
cmake -S src -B build -DCMAKE_INSTALL_PREFIX=/path/to/install
cmake --build build
cmake --install build
```

Libraries install to `lib/rootraj/`, headers to `include/rootraj/`, and the
example executable to `bin/`.

### C++ source integration

```cpp
#include <rootraj/rootraj.h>
```

For interpreter use of an *installed* package, include the installed
`src/rootraj.h` wrapper and set the include path; see
[`src/auxiliary/rootlogon.C`](src/auxiliary/rootlogon.C).

---

## Documentation

* **Developer handbook**: [`src/document/API_REFERENCE.md`](src/document/API_REFERENCE.md)
* **Doxygen HTML**: pushing to `main` builds and deploys the Doxygen site via
  GitHub Actions.  Build locally without ROOT:

  ```bash
  cmake -B build -S . -DDOCS_ONLY=ON
  cmake --build build --target doc
  ```

---

## Utility scripts (`script/`)

* **`rooti`**: run a ROOT macro in batch mode with shell-inferred argument types.
* **`CreateRootClangd`**: write a local `.clangd` with ROOT compile flags for LSP.
