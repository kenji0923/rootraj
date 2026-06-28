add_library(Trajectory trajectory.cpp)
target_include_directories(Trajectory PUBLIC include)


add_library(SimionReader simion_reader.cpp)
target_include_directories(SimionReader PUBLIC include)
target_link_libraries(SimionReader PUBLIC
    Trajectory
)


add_library(PlaneAnalysis plane_analysis.cpp)
target_include_directories(PlaneAnalysis PUBLIC include)
target_link_libraries(PlaneAnalysis PUBLIC
    Trajectory
    ROOT::Physics
    ROOT::MathCore
)


add_library(PlaneGraphics plane_graphics.cpp)
target_include_directories(PlaneGraphics PUBLIC include)
target_link_libraries(PlaneGraphics PUBLIC
    PlaneAnalysis
    ROOT::Hist
    ROOT::Physics
    ROOT::MathCore
)


add_library(RootTraj INTERFACE)
target_include_directories(RootTraj INTERFACE include)
target_link_libraries(RootTraj INTERFACE
    Trajectory
    SimionReader
    PlaneAnalysis
    PlaneGraphics
)
target_sources(RootTraj PUBLIC
    FILE_SET header
    TYPE HEADERS
    BASE_DIRS include/rootraj
    FILES
	include/rootraj/trajectory.h
	include/rootraj/simion_reader.h
	include/rootraj/plane_analysis.h
	include/rootraj/plane_graphics.h
	include/rootraj/rootraj.h
)
target_sources(RootTraj PUBLIC
    FILE_SET top_header_for_interpreter
    TYPE HEADERS
    BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/../
    FILES
	${CMAKE_CURRENT_SOURCE_DIR}/../rootraj.h
)
target_sources(RootTraj PUBLIC
    FILE_SET source_for_interpreter
    TYPE HEADERS
    FILES
	trajectory.cpp
	simion_reader.cpp
	plane_analysis.cpp
	plane_graphics.cpp
)


include(GNUInstallDirs)

install(
    TARGETS
	Trajectory
	SimionReader
	PlaneAnalysis
	PlaneGraphics
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/${PROJECT_NAME}
)

install(
    TARGETS RootTraj
    FILE_SET header
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}
)

install(
    TARGETS RootTraj
    FILE_SET top_header_for_interpreter
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}
)

install(
    TARGETS RootTraj
    FILE_SET source_for_interpreter
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}/src
)
