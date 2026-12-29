// PACKET_NZ_NEWNPC (base build PDB): the NPC server's new NPC, as CCharacterMgr::AddNPC and CNPC::InitByPacket read it
#pragma once
#include "AegisBuilds.h"

#pragma pack(push, 1)
struct PACKET_NZ_NEWNPC
{
	int NAID;
	short xPos;
	short yPos;
	short spriteType;
	int RegenMinTime;
	int RegenMaxTime;
	int RegenType;
	int sizeType;
	unsigned char npcType;
	char direction;
	char mapName[16];
	char NPCName[24];
	unsigned char xSize;
	unsigned char ySize;
	bool force;
	bool isDynamic;  // +0x47, name ours: only the player who called this NPC sees it (CDynamicNpcMgr)
};
#pragma pack(pop)
