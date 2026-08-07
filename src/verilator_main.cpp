// -*- mode: C++; c-file-style: "cc-mode" -*-
//*************************************************************************
// DESCRIPTION: Verilator: main()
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
//
// The entry point, and nothing else. Everything it calls lives in
// Verilator.cpp, which is compiled into the library that this links against,
// so that an embedder can drive Verilator without inheriting a `main()`.
//
//*************************************************************************

#include "Verilator.h"

int main(int argc, char** argv) { return verilatorMain(argc, argv); }
