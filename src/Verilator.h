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

#endif  // Guard
