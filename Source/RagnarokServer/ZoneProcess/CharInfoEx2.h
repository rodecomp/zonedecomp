// CHARINFO_EX2: what a save adds to CHARINFO_TO_CHARACTERDB in ASB7 (0x4880ec fills it, 0x6d3642 saves it). Names ours.
#pragma once

struct CHARINFO_EX2
{
	int titleID;
	short BodyItemExtendSize;  // +0x4
};
