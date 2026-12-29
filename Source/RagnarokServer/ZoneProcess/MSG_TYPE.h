// MSG_TYPE*: the data blocks a character message carries by pointer (OnMsg's par3), base build PDB.
#pragma once
#include "AegisBuilds.h"

// 64-bit values since damage is: +0x8 a member (0x5a16b8 and 0x6e6f53 fill the five, 0x573704 reads the six, 0x477e4e
// fills the two). The three are two ints and one 64-bit value (0x47694d).
struct MSG_TYPE1_TWODWORD
{
	__int64 data1;
	__int64 data2;
};

struct MSG_TYPE2_THREEDWORD
{
	MSG_TYPE2_THREEDWORD() {}  // it has a constructor: no stack cookie for it (0x573704, 0x47694d)
	MSG_TYPE2_THREEDWORD(int in_Data1, int in_Data2, __int64 in_Data3) : data1(in_Data1), data2(in_Data2), data3(in_Data3) {}
	int data1;
	int data2;
	__int64 data3;
};

// CM_SKILL_VENDING's three (0x655e53 fills, 0x49c0d0 reads); name ours
struct MSG_TYPE_VENDING
{
	__int64 data1;
	__int64 data2;
	__int64 data3;
};

struct MSG_TYPE4_FIVEDWORD
{
	__int64 data1;
	__int64 data2;
	__int64 data3;
	__int64 data4;
	__int64 data5;
};

struct MSG_TYPE5_SIXDWORD
{
	__int64 data1;
	__int64 data2;
	__int64 data3;
	__int64 data4;
	__int64 data5;
	__int64 data6;
};

// MSG_TYPE_SKILLDATA: a third job skill's use (CSkillTypeInfo_ThirdJob_*), base build PDB (a constructor that zeroes it)
struct MSG_TYPE_SKILLDATA
{
	int SKID;
	int skLevel;
	int spCost;
	int xPos;
	int yPos;

	MSG_TYPE_SKILLDATA() { SKID = skLevel = spCost = xPos = yPos = 0; }
};
