// Effect3rd: a character's or homunculus' effect state as the DB stores it (AsyncDBWork/Effect3rd.h, base build
// PDB). Only what the rebuilt units use.
#pragma once
#include "../AegisBuilds.h"

namespace Effect3rd
{
	struct tagEffect3rdDBFmt
	{
		int ID;
		int TotalMS;  // +0x4, name ours: the effect's whole time, -1 when it isn't known (0x6d8cac)
		int TimeMS;
		int Data1;
		int Data2;
		int Data3;

		tagEffect3rdDBFmt()
		{
		}

		tagEffect3rdDBFmt(int in_ID, int in_TimeMS, int in_Data1, int in_Data2, int in_Data3)
			: ID(in_ID),
			  TotalMS(-1),
			  TimeMS(in_TimeMS), Data1(in_Data1), Data2(in_Data2), Data3(in_Data3)
		{
		}

		tagEffect3rdDBFmt(int in_ID, int in_TotalMS, int in_TimeMS, int in_Data1, int in_Data2, int in_Data3)
			: ID(in_ID), TotalMS(in_TotalMS), TimeMS(in_TimeMS), Data1(in_Data1), Data2(in_Data2), Data3(in_Data3)
		{
		}
	};
}
