// What ASB7's loading functions give back (0x5a227c, 0x67b70e, 0x6e798f, 0x7132bd...): good or not, the text, and the
// source file and line it comes from. The two texts below are in the unit of the thread's own text buffer
// (ThreadTextAsb6.inc). Names ours.
#pragma once
#include "../ZoneProcess/AegisBuilds.h"

#include <string>
#include <tuple>

typedef std::tuple<bool, std::string, std::string, int> FUNC_RESULT;

const char* FuncResultText(const FUNC_RESULT& in_Result);  // 0x75a5d6: "text", next line "file(line)"
const char* SourceLineText(std::string in_File, int in_Line);  // 0x75a4be: "\\file(line)" without the path
