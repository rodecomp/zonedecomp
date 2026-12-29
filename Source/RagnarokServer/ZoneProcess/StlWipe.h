// Gravity's STL helpers of the zone's stdafx.h (by the base build's PDB lines), which isn't in source: deletes what a
// container's elements point to, then empties it.
#pragma once

// OFFSET: 0x007249F4
// FUNCTION: fn_20287
// OFFSET: 0x00724CA2
// FUNCTION: fn_20297
template<class T> void stlwipe_second(T& container)
{
	for (typename T::iterator iter = container.begin(); iter != container.end(); ++iter)
		delete iter->second;
	container.clear();
}

// The same loop as it stands inside ASB7's destructors, on a reference to the container (names ours).
template<class T> __forceinline void DeleteSecond(T& container)
{
	for (typename T::iterator iter = container.begin(); iter != container.end(); ++iter)
		delete iter->second;
}

template<class T> __forceinline void WipeSecond(T& container)
{
	DeleteSecond(container);
	container.clear();
}

template<class T> __forceinline void WipeFirst(T& container)
{
	for (typename T::iterator iter = container.begin(); iter != container.end(); ++iter)
		delete iter->first;
	container.clear();
}

template<class T> __forceinline void Wipe(T& container)
{
	for (typename T::iterator iter = container.begin(); iter != container.end(); ++iter)
		delete *iter;
	container.clear();
}
