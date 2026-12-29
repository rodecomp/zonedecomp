// AegisStl.h: STL spellings that differ between the base build's compiler (VC++2010) and VS2017 (ASB7's).
// The base build's PDB names containers of const elements (std::vector<const unsigned short>); VC2010 accepts them,
// but VS2015 and later refuse them (allocator<const T> is ill-formed). AEGIS_CONST_ELEM keeps the const for VC2010,
// so names and code stay as in the base build, and drops it for the newer compilers.
#pragma once
#if _MSC_VER >= 1900
#define AEGIS_CONST_ELEM
#define AEGIS_NOEXCEPT noexcept  // <cmath>'s functions, when a source declares one again
#define AEGIS_MAKE_PAIR(T1, T2) std::pair<T1, T2>  // make_pair<T1, T2> takes only rvalues: the same pair, made directly
#else
#define AEGIS_CONST_ELEM const
#define AEGIS_NOEXCEPT
#define AEGIS_MAKE_PAIR(T1, T2) std::make_pair<T1, T2>
#endif
