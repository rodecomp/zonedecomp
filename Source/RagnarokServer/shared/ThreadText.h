// ThreadText (ASB6 0x68ba30, name ours): sprintf into the calling thread's own buffer (ThreadTextAsb6.inc).
#pragma once

#include <string>

const char* ThreadText(const char* in_Format, ...);
std::string Int64Text(const __int64 in_Value);
