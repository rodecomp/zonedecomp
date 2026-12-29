// SK_NC_MADOGEAR: the Mechanic's Madogear checks (base build PDB; SkillTypeInfo3rd1_Mechanic.cpp). Only static functions are
// known; the base build keeps no object of the class.
#pragma once

class SK_NC_MADOGEAR
{
public:
	static bool IsTarget(int in_SKID);
	static bool IsSkillUseable(int in_SKID);
};
