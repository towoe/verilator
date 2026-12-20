// -*- mode: C++; c-file-style: "cc-mode" -*-
//*************************************************************************
// DESCRIPTION: Verilator: Entry point of the verilator binary
//
// Code available from: https://verilator.org
//
//*************************************************************************
//
// This program is free software; you can redistribute it and/or modify it
// under the terms of either the GNU Lesser General Public License Version 3
// or the Perl Artistic License Version 2.0.
// SPDX-FileCopyrightText: 2003-2026 Wilson Snyder
// SPDX-License-Identifier: LGPL-3.0-only OR Artistic-2.0
//
//*************************************************************************

#ifndef VERILATOR_VERILATOR_H_
#define VERILATOR_VERILATOR_H_

#include "config_build.h"
#include "verilatedos.h"

//============================================================================

// The body of the verilator binary. Kept out of `main()` so that everything
// but the entry point can be built into a library (see VERILATOR_BUILD_LIBRARY
// in src/CMakeLists.txt); `verilator_main.cpp` holds the `main()` that calls
// this. Takes `argc`/`argv` exactly as `main()` receives them, program name
// included.
int verilatorMain(int argc, char** argv) VL_MT_DISABLED;

// Everything the verilator binary does to a netlist once the front end has
// built it: linking, elaboration, optimization, and emitting the C++ model and
// its makefiles. `verilate()` calls this after reading the input files; an
// embedder that populates `v3Global.rootp()` itself calls it instead of reading
// any.
//
// The caller owns the setup this needs -- notably `v3Global.threadPoolp()`,
// which the passes below use -- and the error checking afterwards; see
// `verilate()` in Verilator.cpp for what the binary does around it.
//
// It sorts the modules with `V3LinkLevel::modSortByLevel()` and then runs the
// three stages below in order.
void verilatorProcess() VL_MT_DISABLED;

// The stages of `verilatorProcess()`, for an embedder that builds a netlist
// further along than the parser would and enters there. Each expects the
// modules sorted by `V3LinkLevel::modSortByLevel()`, and the tree in the shape
// the stage before it leaves.

// Link a parsed netlist: resolve references to variables, cells and types, set
// each reference's access, and lower `return`, `++` and similar.
void verilatorLink() VL_MT_DISABLED;

// Elaborate a linked netlist: remove parameters, then compute, check and commit
// widths. Leaves every node with a resolved `dtypep()` and sets
// `v3Global.assertDTypesResolved()`. Returns false when Verilation ends here
// because `--hierarchical` made a plan instead.
bool verilatorElaborate() VL_MT_DISABLED;

// Lower an elaborated netlist: flatten, optimize, schedule, and emit the model.
// `--debug-exit-elab` exits on entry.
void verilatorLower() VL_MT_DISABLED;

#endif  // Guard
