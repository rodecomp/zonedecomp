// fatsovector (base build PDB): a std::vector that reserves its capacity when it is made. Seen in PC.obj
// (CPC::GetMoveHasteValue1, fatsovector<int>(20)).
#pragma once
#include <vector>

template <typename T>
class fatsovector : public std::vector<T>
{
public:
	fatsovector(int in_Capacity);

	// sorc55: fatsovector<ulong>(int, const ulong&), the vector the PROPERTYWALK list is made with
	fatsovector(int in_Capacity, const T& in_Value);

	// a copy keeps the capacity (base 0x47201f)
	// OFFSET: 0x004CDFE7
	// FUNCTION: fn_04853
	fatsovector(const fatsovector& in_Other)
	{
		this->reserve(in_Other.capacity());
		this->insert(this->begin(), in_Other.begin(), in_Other.end());
	}
};

// out of line in the base (0x445c52, 0x471625)
// OFFSET: 0x0047CDC4
// FUNCTION: fn_03697
template <class T>
fatsovector<T>::fatsovector(int in_Capacity)
{
	this->reserve(in_Capacity);
}

// OFFSET: 0x004CE036
// FUNCTION: fn_04854
template <class T>
fatsovector<T>::fatsovector(int in_Capacity, const T& in_Value)
{
	this->reserve(in_Capacity);
	this->push_back(in_Value);
}
