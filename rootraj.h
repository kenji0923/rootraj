// Include this header to use rootraj in the ROOT cling interpreter directly
// from a checkout, e.g. when rootraj is a sub-directory of your analysis tree:
//
//     .L rootraj/rootraj.h
//     // or
//     #include "rootraj/rootraj.h"
//
// It pulls in every public header and the matching translation units so that
// the interpreter can resolve all symbols without a build or install step.
//
// For an installed package, include <rootraj/rootraj.h> (compiled) or, for the
// interpreter, the installed src/rootraj.h.  See src/auxiliary/rootlogon.C.

#ifndef ROOTRAJ_INTERPRETER_H_
#define ROOTRAJ_INTERPRETER_H_

#define ROOTRAJ_USED_IN_INTERPRETER

#include "src/core/include/rootraj/trajectory.h"
#include "src/core/include/rootraj/simion_reader.h"
#include "src/core/include/rootraj/plane_analysis.h"
#include "src/core/include/rootraj/plane_graphics.h"
#include "src/core/trajectory.cpp"
#include "src/core/simion_reader.cpp"
#include "src/core/plane_analysis.cpp"
#include "src/core/plane_graphics.cpp"

#endif  // ROOTRAJ_INTERPRETER_H_
