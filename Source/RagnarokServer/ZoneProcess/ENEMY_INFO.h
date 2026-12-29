// ENEMY_INFO (base build PDB, 8 bytes): who attacked a player and when (CPC::m_enemyInfo)
#pragma once

struct ENEMY_INFO
{
	unsigned long AID;
	unsigned long attackinglastTime;
};
