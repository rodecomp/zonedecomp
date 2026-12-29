#pragma once
#include <string>

// std::string's compare(const char*) in line, as the base build has it: a wrapper that is always opened lets the compiler
// open compare too (strlen written out, then the four-argument compare). Called directly it stays a call.
__forceinline int CompareText(const std::string& in_Text, const char* in_Literal)
{
#if _MSC_VER < 1400
	return in_Text.compare(in_Literal);	// Visual C++ 6.0 opens it by itself
#else
	// compare(const char*) written out: the optimiser leaves the library's one-argument form as a call
	return in_Text.compare(0, in_Text.size(), in_Literal, std::char_traits<char>::length(in_Literal));
#endif
}
