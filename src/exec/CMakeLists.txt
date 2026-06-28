add_executable(ExamplePlaneAnalysis example_plane_analysis.cpp)
target_link_libraries(ExamplePlaneAnalysis PRIVATE
    RootTraj
    ROOT::Core
    ROOT::Hist
    ROOT::RIO
)
