// Include this header for interpreter usage of an installed rootraj package.
// This wrapper is used only for an installed package.
// For interpreter setup, see auxiliary/rootlogon.C.
// For a plain checkout (no install), use the top-level rootraj.h instead.

#ifndef ROOTRAJ_SRC_INTERPRETER_H_
#define ROOTRAJ_SRC_INTERPRETER_H_

#define ROOTRAJ_USED_IN_INTERPRETER

#include "trajectory.h"
#include "simion_reader.h"
#include "plane_analysis.h"
#include "plane_graphics.h"
#include "src/trajectory.cpp"
#include "src/simion_reader.cpp"
#include "src/plane_analysis.cpp"
#include "src/plane_graphics.cpp"

#endif  // ROOTRAJ_SRC_INTERPRETER_H_
