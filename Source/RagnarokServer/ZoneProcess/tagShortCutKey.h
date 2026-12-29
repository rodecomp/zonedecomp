// tagShortCutKey (base build PDB, 7 bytes): one key of the shortcut bar (CharacterInfo's ShortCutKey)
#pragma once

#pragma pack(push, 1)
struct tagShortCutKey
{
	bool isSkill;
	unsigned long ID;
	short count;
};
#pragma pack(pop)
