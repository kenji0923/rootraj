/**
 * @file example_plane_analysis.cpp
 * @brief Minimal command-line example of the rootraj plane analysis.
 *
 * Usage:
 *
 * @code
 * ExamplePlaneAnalysis <trajectory.csv> <z_mm> [<z_mm> ...] [-o out.root]
 * @endcode
 *
 * Reads a SIMION trajectory CSV, evaluates the ion crossings at one plane per
 * requested z position (normal along +z), and writes the crossing-location and
 * crossing-velocity graphs to a ROOT file.  This mirrors the kind of analysis a
 * ROOT interpreter macro would do, but compiled as a standalone binary.
 */

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include <TFile.h>
#include <TGraph.h>
#include <TVector3.h>

#include <rootraj/rootraj.h>

int main(int argc, char** argv) {
  std::vector<std::string> positional;
  std::string output_path = "rootraj_planes.root";

  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "-o" && i + 1 < argc) {
      output_path = argv[++i];
    } else {
      positional.push_back(arg);
    }
  }

  if (positional.size() < 2) {
    std::cerr << "Usage: " << argv[0]
              << " <trajectory.csv> <z_mm> [<z_mm> ...] [-o out.root]\n";
    return EXIT_FAILURE;
  }

  const std::string trajectory_file = positional[0];

  std::vector<rootraj::PlaneDefinitionPtr> planes;
  for (std::size_t i = 1; i < positional.size(); ++i) {
    const double z = std::stod(positional[i]);
    planes.push_back(std::make_shared<rootraj::PlaneDefinition>(
        rootraj::PlaneDefinition{"z_" + positional[i], TVector3(0.0, 0.0, z),
                                 0.0, 0.0}));
  }

  try {
    rootraj::SimionCsvReader reader(trajectory_file);
    const auto statuses_by_plane =
        rootraj::AnalyzeTrajectoryPlanes(reader, planes);

    const auto location_graphs =
        rootraj::MakeCrossingLocationGraphs(statuses_by_plane);
    const auto velocity_graphs =
        rootraj::MakeCrossingVelocityGraphs(statuses_by_plane);

    std::unique_ptr<TFile> output(TFile::Open(output_path.c_str(), "RECREATE"));
    if (output == nullptr || output->IsZombie()) {
      std::cerr << "Failed to open output file: " << output_path << "\n";
      return EXIT_FAILURE;
    }

    for (TGraph* graph : location_graphs) {
      graph->Write();
    }
    for (TGraph* graph : velocity_graphs) {
      graph->Write();
    }
    output->Close();

    for (std::size_t i = 0; i < planes.size(); ++i) {
      std::cout << planes[i]->name << ": "
                << location_graphs[i]->GetN() << " crossings\n";
    }
    std::cout << "Wrote " << output_path << "\n";
  } catch (const std::exception& exception) {
    std::cerr << "Error: " << exception.what() << "\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
