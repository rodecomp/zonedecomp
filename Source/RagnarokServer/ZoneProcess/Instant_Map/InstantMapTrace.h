// The instant map trace of ASB6 (0x69f684): a line in a log object of its own. Nothing in ASB6 ever creates that object
// (0x860e4c is only read), so the lines are never written; the calls stand where the original has them. Names ours.
#pragma once
#include "../AegisBuilds.h"
#define g_cpInstantMapTraceLog NULL
#define WriteInstantMapTrace(...) ((void)0)  // ASB7 makes its log: MemorialDungeon::WriteLog stands beside each call

