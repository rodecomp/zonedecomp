// CMapRes: one map of the zone (MapRes.cpp). Written from the older ZoneProcess decompilation and fixed against the
// base build's cut. Only the functions that no stand-in defines yet are here (the constructor, Load, Reset, the cell
#include "AegisChanges.h"
#include "stdafx.h"
#include "MapRes.h"
#include "MapTypeProperty.h"
#include "MapTypePropertyMgr.h"
#include "PathFinder.h"
#include "MapPropertyCountPK.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "NPC.h"
#include "PC.h"
#include "QuestArlimiMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "PartyBookingPacket.h"
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <vector>
#include <stdio.h>
#include "Path.h"

extern CPathData g_pathData;

// GLOBAL: gl_03902
const int g_sectionScale = 40;

namespace
{
// OFFSET: 0x00699B57
// FUNCTION: fn_16756
bool InWarpNPCArea(const std::vector<CNPC*>& warps, int x, int y)
{
	for (std::vector<CNPC*>::const_iterator it = warps.begin(); it != warps.end(); ++it)
	{
		CNPC* npc = *it;
		int warpX = 0;
		int warpY = 0;
		int sizeX = 0;
		int sizeY = 0;
		npc->GetParameterValue(VAR_CURXPOS, warpX);
		npc->GetParameterValue(VAR_CURYPOS, warpY);
		npc->GetParameterValue(VAR_NPCXSIZE, sizeX);
		npc->GetParameterValue(VAR_NPCYSIZE, sizeY);
		if (abs(warpX - x) <= sizeX + 1 && abs(warpY - y) <= sizeY + 1)
			return true;
	}
	return false;
}
}

namespace
{
// a cell of the .gat file
struct GAT_CELL
{
	float height[4];
	int type;
};
}

// OFFSET: 0x0069A1F0
// FUNCTION: fn_16773
int CMapRes::Load(const char* fName, int mapID, int mapType)
{
	char path[256];
	char skip[40];
	float water;

	memcpy_s(m_mapName, sizeof(m_mapName), fName, sizeof(m_mapName));
	m_mapID = mapID;
	m_mapType = mapType;
	strcpy(path, GetLoadFileName().c_str());
	char delim[] = " .";
	char* token = strtok(path, delim);
	char rswPath[256];
	if (token != NULL)
	{
		strcpy(rswPath, "./mapfile/");
		strcat(rswPath, token);
		strcat(rswPath, ".rsw");
	}
	else
		return 0;
	FILE* fp = fopen(g_pathData.SetFileName(rswPath), "rb");
	if (fp == NULL)
		return 0;
	char magic[] = "GRSW";
	char head[5];
	fread(head, 4, 1, fp);
	head[4] = 0;
	if (strcmp(head, magic) != 0)
		return 0;
	unsigned char major;
	unsigned char minor;
	fread(&major, 1, 1, fp);
	fread(&minor, 1, 1, fp);
	if ((major == 2 && minor > 1) || major > 2)
		return 0;
	fread(skip, 40, 1, fp);
	fread(skip, 40, 1, fp);
	if ((major == 1 && minor >= 4) || major >= 2)
		fread(skip, 40, 1, fp);
	fread(skip, 40, 1, fp);
	if ((major == 1 && minor >= 3) || major >= 2)
		fread(&water, 4, 1, fp);
	else
		return 0;
	fclose(fp);

	char magicGat[] = "GRAT";
	FILE* gat;
	if ((gat = fopen(GetLoadFileName().c_str(), "rb")) == NULL)
	{
		char gatPath[256];
		strcpy(gatPath, "./mapfile/");
		strcat(gatPath, GetLoadFileName().c_str());
		gat = fopen(g_pathData.SetFileName(gatPath), "rb");
		if (gat == NULL)
			return 0;
	}
	char headGat[5];
	fread(headGat, 4, 1, gat);
	headGat[4] = 0;
	if (strcmp(headGat, magicGat) != 0)
		return 0;
	unsigned char gatMajor;
	unsigned char gatMinor;
	fread(&gatMajor, 1, 1, gat);
	fread(&gatMinor, 1, 1, gat);
	if (!(gatMajor == 1 && gatMinor <= 2))
		return 1;
		int width;
		int height;
		fread(&width, 4, 1, gat);
		fread(&height, 4, 1, gat);
		GAT_CELL* cells = new GAT_CELL[width * height];
		fread(cells, width * height * sizeof(GAT_CELL), 1, gat);
		fclose(gat);
		m_width = width;
		m_height = height;
		m_TileInfo = new unsigned char[width * height];
		for (int x = 0; x < m_width; x++)
		{
			for (int y = 0; y < m_height; y++)
			{
				int index = m_width * y + x;
				const int type = cells[index].type;
				m_TileInfo[index] = 0;
				if (type == 5)
				{
					m_TileInfo[index] |= 1;
					m_TileInfo[index] |= 2;
				}
				else if (type == 1)
					m_TileInfo[index] |= 1;
				else
					m_TileInfo[index] |= 2;
				if (cells[index].height[0] > water)
					m_TileInfo[index] |= 4;
			}
		}
		m_pathFinder.SetMap(this);
		delete[] cells;
	return 1;
}

// OFFSET: 0x0069918C
// FUNCTION: fn_16736
void CMapRes::SetClosing(const char* in_File, int in_Line, int in_State, unsigned long in_Time)
{
	if (m_asb6Unknown30 < 4)
		m_asb6Unknown30 += in_State;
}

// The argument is the map type (base 0x5ec4c0: GetProperty(arg), arg into +0x3c, 0 into +0x38; CMapResMgr::Init
// 0x5ee7c4 passes CMapInfo's type, the value it also gives Load as mapType). m_mapID is first set by Load.
// OFFSET: 0x00698C4D
// FUNCTION: fn_16722
CMapRes::CMapRes(int mapType)
	: m_Property(&CMapTypePropertyMgr::GetObj()->GetProperty(mapType))
	, m_asb6Unknown30(0)  // 0x60d779; other than 0 stops items and ground skills on the map
{
	m_mapType = mapType;
	m_TileInfo = NULL;
	m_unknown740 = 0;
	m_pMapPropertyCountPK = NULL;
	m_Scheduler.Init();
}

// OFFSET: 0x00698ECB
// FUNCTION: fn_16730
CMapRes::~CMapRes()
{
	CMapRes::Reset();
	m_unknown740 = 0;
}

// OFFSET: 0x0069A7FA
// FUNCTION: fn_16777
void CMapRes::Reset()
{
	if (m_TileInfo != NULL)
	{
		delete[] m_TileInfo;
		m_TileInfo = NULL;
	}
	if (m_pMapPropertyCountPK != NULL)
	{
		delete m_pMapPropertyCountPK;
		m_pMapPropertyCountPK = NULL;
	}
}

// OFFSET: 0x0069A0EE
// FUNCTION: fn_16764
int CMapRes::IsItPossible(int property)
{
	return m_Property->IsItPossible(property);
}

// OFFSET: 0x0069A194
// FUNCTION: fn_16771
int CMapRes::IsValidPosition(int xPos, int yPos)
{
	if (xPos < 5 || yPos < 5 || xPos > m_width - 5 || yPos > m_height - 5)
		return 0;

	return 1;
}

// OFFSET: 0x006999D0
// FUNCTION: fn_16753
inline unsigned char CMapRes::GetTileInfo(int xPos, int yPos) const
{
	if (xPos < 0 || yPos < 0 || xPos >= m_width || yPos >= m_height)
		return 1;

	return m_TileInfo[xPos + yPos * m_width];
}

// OFFSET: 0x0069A0FA
// FUNCTION: fn_16765
int CMapRes::IsMovableCell(int xPos, int yPos) const
{
	if (!IsInMap(xPos, yPos))
		return 0;

	return !(GetTileInfo(xPos, yPos) & 1);
}

// OFFSET: 0x00699C99
// FUNCTION: fn_16760
int CMapRes::IsConnected(int x, int y, int dx, int dy)
{
	if (!IsInMap(dx, dy))
		return 0;
	if ((GetTileInfo(dx, dy) & 1) == 1)
		return 0;
	if (x != dx && y != dy)
	{
		if ((GetTileInfo(x, dy) & 1) == 1)
			return 0;
		if ((GetTileInfo(dx, y) & 1) == 1)
			return 0;
	}
	return 1;
}

// OFFSET: 0x0069A98F
// FUNCTION: fn_16782
int CMapRes::UpdateTileInfo(int x, int y, int tile)
{
	if (!IsInMap(x, y))
		return 0;
	int index = m_width * y + x;
	m_TileInfo[index] &= 0xfe;
	m_TileInfo[index] &= 0xfd;
	if (tile == 5)
	{
		m_TileInfo[index] |= 1;
		m_TileInfo[index] |= 2;
	}
	else if (tile == 1)
		m_TileInfo[index] |= 1;
	else
		m_TileInfo[index] |= 2;
	return 1;
}

// OFFSET: 0x006996FE
// FUNCTION: fn_16749
void CMapRes::GetRandomPos(int& x, int& y, int minRange, int maxRange, unsigned long flag)
{
	int signX = GetServerRandom(0, 20000) % 2;
	if (signX == 0)
		signX = -1;
	int signY = GetServerRandom(0, 20000) % 2;
	if (signY == 0)
		signY = -1;
	for (int i = -1; i < 2; i++)
	{
		for (int j = -1; j < 2; j++)
		{
			if (i != 0 || j != 0)
			{
				int range = maxRange - minRange > 1 ? maxRange - minRange : 1;
				int nx = (GetServerRandom(0, 20000) % range + minRange) * i * signX + x;
				int ny = (GetServerRandom(0, 20000) % range + minRange) * j * signY + y;
				if (nx > 6 && nx < m_width - 6 && ny > 6 && ny < m_height - 6 && (GetTileInfo(nx, ny) & 1) == 0)
				{
					x = nx;
					y = ny;
					return;
				}
			}
		}
	}
}

// OFFSET: 0x0069980E
// FUNCTION: fn_16750
int CMapRes::GetRandomPosByRange(int& x, int& y, int rangeX, int rangeY, unsigned long flag)
{
	int signX = GetServerRandom(0, 20000) % 2;
	if (signX == 0)
		signX = -1;
	int signY = GetServerRandom(0, 20000) % 2;
	if (signY == 0)
		signY = -1;
	for (int i = -1; i < 2; i++)
	{
		for (int j = -1; j < 2; j++)
		{
			if (i != 0 || j != 0)
			{
				int rx = rangeX > 1 ? rangeX : 1;
				int nx = (GetServerRandom(0, 20000) % rx) * i * signX + x;
				int ny = (GetServerRandom(0, 20000) % (rangeY > 1 ? rangeY : 1)) * j * signY + y;
				if (nx > 4 && nx < m_width - 4 && ny > 4 && ny < m_height - 4 && (GetTileInfo(nx, ny) & 1) == 0)
				{
					x = nx;
					y = ny;
					return 1;
				}
			}
		}
	}
	return 0;
}

// OFFSET: 0x006995ED
// FUNCTION: fn_16748
int CMapRes::GetRandomPos(int& x, int& y)
{
	int tries = 0;
	int w = m_width - 30 > 1 ? m_width - 30 : 1;
	int nx = GetServerRandom(0, 20000) % w + 15;
	int h = m_height - 30 > 1 ? m_height - 30 : 1;
	int ny = GetServerRandom(0, 20000) % h + 15;
	int mul = 3;
	while ((GetTileInfo(nx, ny) & 1) == 1 && tries < 50)
	{
		tries++;
		mul += 7;
		w = m_width - 30 > 1 ? m_width - 30 : 1;
		nx = (GetServerRandom(0, 20000) * mul) % w + 15;
		h = m_height - 30 > 1 ? m_height - 30 : 1;
		ny = (GetServerRandom(0, 20000) * mul) % h + 15;
	}
	if (tries != 50 && nx >= 5 && ny >= 5 && nx <= m_width && ny <= m_height)
	{
		x = nx;
		y = ny;
		return 1;
	}
	x = 30;
	y = 30;
	return 0;
}

// OFFSET: 0x006995C1
// FUNCTION: fn_16746
MAPPROPERTY_FLAGS CMapRes::GetPropertyFlags()  // ASB6 0x60e156
{
	return m_Property->GetFlags();
}

// OFFSET: 0x006991E7
// FUNCTION: fn_16738
void CMapRes::Broadcast(const BROADCAST_INFO* info)
{
	if (info == NULL || info->text == NULL)
		return;
	const int copyLen = (int)strlen(info->text) > 256 ? 256 : (int)strlen(info->text);
	char* buf;
	if (HEADER_ZC_BROADCAST == info->command)
	{
		const int len = copyLen + 5;
		buf = (char*)_malloca(len);
		if (buf == NULL)
			return;
		*(short*)buf = HEADER_ZC_BROADCAST;
		*(short*)(buf + 2) = (short)len;
		memcpy_s(buf + 4, len - 4, info->text, copyLen);
		buf[copyLen + 4] = 0;
	}
	else
	{
		const int len = copyLen + 17;
		buf = (char*)_malloca(len);
		if (buf == NULL)
			return;
		*(short*)(buf + 2) = (short)len;
		*(short*)buf = HEADER_ZC_BROADCAST2;
		*(unsigned long*)(buf + 4) = info->color;
		*(short*)(buf + 8) = info->fontType;
		*(short*)(buf + 10) = info->fontSize;
		*(short*)(buf + 12) = info->fontAlign;
		*(short*)(buf + 14) = info->fontY;
		memcpy_s(buf + 16, len - 16, info->text, copyLen);
		buf[copyLen + 16] = 0;
	}
	Send(*(unsigned short*)(buf + 2), buf, info->flag, info->param);
	_freea(buf);
}

// OFFSET: 0x0069A877
// FUNCTION: fn_16779
void CMapRes::SendIf(const char* data, int len, std::function<bool(CCharacter*)> in_Pred)
{
	ForEach([data, len, in_Pred](CCharacter* character)
	{
		if (character != NULL && character->GetType() == PC_TYPE && in_Pred(character))
			CCharacterMgr::GetObj()->SendMsg(NULL, character->GetAccountID(), CM_SEND_PACKET, len, (int)data, 0, MSGpar::CVar());
	});
}

// OFFSET: 0x0069A829
// FUNCTION: fn_16778
void CMapRes::Send(int len, const char* data, int type, int param)
{
	SendIf(data, len, [&](CCharacter* character) -> bool
	{
		if (type == 1 && character->GetParameterValue64(VAR_GDID) != param)
			return false;
		return true;
	});
}

// OFFSET: 0x00699C6D
// FUNCTION: fn_16759
int CMapRes::IsArrowCrossCell(int xPos, int yPos)
{
	if (!IsInMap(xPos, yPos))
		return 0;
	return (GetTileInfo(xPos, yPos) & 2) == 2;
}

// OFFSET: 0x0069A1C3
// FUNCTION: fn_16772
int CMapRes::IsWaterCell(int xPos, int yPos)
{
	if (!IsInMap(xPos, yPos))
		return 0;
	return (GetTileInfo(xPos, yPos) & 4) == 4;
}

// OFFSET: 0x0069A056
// FUNCTION: fn_16763
int CMapRes::IsExsistCells(int x, int y, int range, unsigned long flag)
{
	for (int i = -range; i <= range; i++)
	{
		for (int j = -range; j <= range; j++)
		{
			if ((flag & 1) && (GetTileInfo(x + i, y + j) & 1))
				return 1;
			if ((flag & 2) && (GetTileInfo(x + i, y + j) & 2))
				return 1;
		}
	}
	return 0;
}

// OFFSET: 0x00699EA3
// FUNCTION: fn_16762
int CMapRes::IsDirectPath(int xPos, int yPos, int dxPos, int dyPos, int isClientPath)
{
	// Walks the line along its longer axis (ties walk y) from the end with the lower
	// coordinate on that axis. Every step must pass IsArrowCrossCell and, for client paths,
	// IsMovableCell. Read from the base build: the callers pass dxPos/dyPos in ecx/eax and
	// xPos/yPos on the stack, and IsArrowCrossCell takes x in edx, y in eax.
	if (abs(dxPos - xPos) < 2 && abs(dyPos - yPos) < 2)
		return 1;

	if (abs(dxPos - xPos) > abs(dyPos - yPos))
	{
		if (xPos > dxPos)
		{
			int t = xPos; xPos = dxPos; dxPos = t;
			t = yPos; yPos = dyPos; dyPos = t;
		}
		for (int i = 1; i < dxPos - xPos; ++i)
		{
			int y = (int)(i * ((float)(dyPos - yPos) / (float)(dxPos - xPos)) + (float)yPos);  // 0x699f3f
			int x = xPos + i;
			if (!IsArrowCrossCell(x, y))
				return 0;
			if (isClientPath && !IsMovableCell(x, y))
				return 0;
		}
		return 1;
	}
	else
	{
		if (yPos > dyPos)
		{
			int t = xPos; xPos = dxPos; dxPos = t;
			t = yPos; yPos = dyPos; dyPos = t;
		}
		for (int i = 1; i < dyPos - yPos; ++i)
		{
			int x = (int)(i * ((float)(dxPos - xPos) / (float)(dyPos - yPos)) + (float)xPos);  // 0x699fd6
			int y = yPos + i;
			if (!IsArrowCrossCell(x, y))
				return 0;
			if (isClientPath && !IsMovableCell(x, y))
				return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00699CF5
// FUNCTION: fn_16761
bool CMapRes::IsDirectPath2(int x1, int y1, int x2, int y2, unsigned char flag)
{
	int ax = x1;
	int ay = y1;
	int bx = x2;
	int by = y2;
	if (x1 == x2 && y1 == y2)
		return true;
	if (abs(x2 - x1) > abs(y2 - y1))
	{
		if (x1 > x2)
		{
			std::swap(ax, bx);
			std::swap(ay, by);
		}
		if ((flag & (GetTileInfo(ax, ay))))
			return false;
		float slope = (float)(by - ay) / (float)(bx - ax);
		int n = bx - ax;
		for (int i = 1; i < n; i++)
		{
			if ((flag & (GetTileInfo(ax + i, (int)((float)i * slope + (float)ay)))))
				return false;
		}
		if ((flag & (GetTileInfo(bx, by))))
			return false;
	}
	else
	{
		if (y1 > y2)
		{
			std::swap(ax, bx);
			std::swap(ay, by);
		}
		if ((flag & (GetTileInfo(ax, ay))))
			return false;
		float slope = (float)(bx - ax) / (float)(by - ay);
		for (int i = 1; i < (by - ay); i++)
		{
			if ((flag & (GetTileInfo((int)((float)i * slope + (float)ax), ay + i))))
				return false;
		}
		if ((flag & (GetTileInfo(bx, by))))
			return false;
	}
	return true;
}

// OFFSET: 0x00699928
// FUNCTION: fn_16751
int CMapRes::GetRandomPosExceptWarp(int& x, int& y)
{
	int savedX = x;
	int savedY = y;
	std::vector<CNPC*> warps = InstanceCCharacterMgr()->GetWarpNpcList(this);
	for (int retry = 1; retry <= 3; retry++)
	{
		if (!GetRandomPos(x, y))
			break;
		if (!InWarpNPCArea(warps, x, y))
			return 1;
	}
	x = savedX;
	y = savedY;
	GetRandomPos(x, y, 2, 2, 0);
	return 1;
}

// OFFSET: 0x006993D4
// FUNCTION: fn_16741
int CMapRes::GetCellType(int xPos, int yPos)
{
	if (!IsValidPosition(xPos, yPos))
		return 1;
	unsigned char tile = m_TileInfo[m_width * yPos + xPos];
	if (tile & 1)
	{
		if (tile & 2)
			return 5;
		return 1;
	}
	return 0;
}

// OFFSET: 0x0069A168
// FUNCTION: fn_16769
bool CMapRes::IsPropertyBlockSkill(int skillID, int objectType)
{
	if (this == NULL)
		return false;
	return m_Property->isBlockSkill(skillID, objectType);
}

// OFFSET: 0x0069A152
// FUNCTION: fn_16768
bool CMapRes::IsPropertyBlockItem(int itemID)
{
	if (this == NULL)
		return false;
	return m_Property->isBlockItem(itemID);
}

// OFFSET: 0x006995D6
// FUNCTION: fn_16747
int CMapRes::GetPropertyTrapDurationPercent(int skillID)
{
	if (this == NULL)
		return 100;
	return m_Property->GetTrapDurationPercent(skillID);
}

// OFFSET: 0x006999B9
// FUNCTION: fn_16752
int CMapRes::GetSkillDamagePercent(int skillID)
{
	if (this == NULL)
		return 100;
	return m_Property->GetSkillDamagePercent(skillID);
}

// OFFSET: 0x0069A13C
// FUNCTION: fn_16767
bool CMapRes::IsPropertyBlockEquipItem(int itemID)
{
	if (this == NULL)
		return false;
	return m_Property->isBlockEquipItem(itemID);
}

// OFFSET: 0x0069A17E
// FUNCTION: fn_16770
bool CMapRes::IsPropertyIneffectiveEquipItem(ITEMID itemID)
{
	if (this == NULL)
		return false;
	return m_Property->isIneffectiveEquipItem(itemID);
}

// OFFSET: 0x0069A126
// FUNCTION: fn_16766
bool CMapRes::IsPropertyBlockBuff(int buffID)
{
	if (this == NULL)
		return false;
	return m_Property->isBlockBuff(buffID);
}

// OFFSET: 0x006991A3
// FUNCTION: fn_16737
bool CMapRes::AllocMapPropertyCountPK()
{
	m_pMapPropertyCountPK = new(std::nothrow) CMapPropertyCountPK;
	if (m_pMapPropertyCountPK == NULL)
		return false;
	return true;
}

// OFFSET: 0x0069A9EC
// FUNCTION: fn_16783
bool CMapRes::UpdateWinPoint(unsigned long AID, int winPoint)
{
	if (m_pMapPropertyCountPK != NULL)
		return m_pMapPropertyCountPK->UpdateWinPoint(AID, winPoint);
	return false;
}

// OFFSET: 0x00699371
// FUNCTION: fn_16739
bool CMapRes::DeleteWinPoint(unsigned long AID)
{
	if (m_pMapPropertyCountPK != NULL)
		return m_pMapPropertyCountPK->DeleteWinPoint(AID);
	return false;
}

// OFFSET: 0x00699A00
// FUNCTION: fn_16754
int CMapRes::GetValidPos(int& x, int& y)
{
	if (IsMovableCell(x, y))
		return !InWarpNPCArea(InstanceCCharacterMgr()->GetWarpNpcList(this), x, y);
	for (int i = 1; i <= 2; i++)
	{
		GetRandomPos(x, y, 2, 2, 0);
		if (IsMovableCell(x, y))
			return !InWarpNPCArea(InstanceCCharacterMgr()->GetWarpNpcList(this), x, y);
	}
	return 0;
}

// --- npc36: the quest notice queue, Process and the tomb lookup, from the cut ---

// OFFSET: 0x00699076
// FUNCTION: fn_16735
void CMapRes::CArlimi_Check::AddArlimiCheckList(const unsigned long in_AID, const std::vector<unsigned long>& in_List)
{
	std::map<unsigned long, std::vector<unsigned long> >::iterator found = m_Map.find(in_AID);
	if (found != m_Map.end())
	{
		m_Map.erase(found);
		for (std::deque<unsigned long>::iterator it = m_Queue.begin(); it != m_Queue.end();)
		{
			if (in_AID == *it)
				it = m_Queue.erase(it);
			else
				++it;
		}
	}
	m_Map.insert(std::make_pair(in_AID, in_List));
	m_Queue.push_back(in_AID);
}

// OFFSET: 0x0069A729
// FUNCTION: fn_16776
void CMapRes::CArlimi_Check::RemoveArlimiCheckList(unsigned long in_AID)
{
	std::map<unsigned long, std::vector<unsigned long> >::iterator found = m_Map.find(in_AID);
	if (found != m_Map.end())
	{
		found->second.clear();
		m_Map.erase(found);
	}
	for (std::deque<unsigned long>::iterator it = m_Queue.begin(); it != m_Queue.end();)
	{
		if (in_AID == *it)
			it = m_Queue.erase(it);
		else
			++it;
	}
}

// OFFSET: 0x0069A644
// FUNCTION: fn_16774
void CMapRes::CArlimi_Check::Process(unsigned long in_MapID)
{
	if (m_Queue.size() == 0)
		return;

	unsigned long aid = m_Queue.front();
	m_Queue.pop_front();
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (character != NULL)
	{
		unsigned long mapID = ((CPC*)character)->GetMapID();
		if (mapID == in_MapID)
		{
			// keyed by AID (base 0x5edad9 looks up the queue's AID and erases through the iterator)
			std::map<unsigned long, std::vector<unsigned long> >::iterator found = m_Map.find(aid);
			if (found == m_Map.end())
				return;
			std::vector<unsigned long>& list = found->second;
			if (list.empty())
				return;
			unsigned long index = list.front();
			list.erase(list.begin());
			CQuestArlimiMgr::GetObj()->Process((CPC*)character, index);
			if (list.empty())
				m_Map.erase(found);
			else
				m_Queue.push_back(aid);
			return;
		}
	}
	RemoveArlimiCheckList(aid);
}

// OFFSET: 0x0069A70D
// FUNCTION: fn_16775
void CMapRes::Process()
{
	m_Scheduler.Process(this);
	m_Arlimi_Check.Process(m_mapID);
}

// OFFSET: 0x00699C0F
// FUNCTION: fn_16758
void CMapRes::Insert_QuestArlimiCheck(const unsigned long AID)
{
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(AID, 0);
	if (character == NULL)
		return;
	if (((CPC*)character)->GetMapID() != m_mapID || ((CPC*)character)->m_isValid == 0)
		return;
	const std::vector<unsigned long>& list = CQuestArlimiMgr::GetObj()->GetArlimiMap().GetArlimiIndexList(m_mapID);
	if (list.begin() != list.end())
		m_Arlimi_Check.AddArlimiCheckList(AID, list);
}

// OFFSET: 0x006994D1
// FUNCTION: fn_16744
const stMobTombInfo& CMapRes::GetMobTombInfo(unsigned long mobID) const
{
	static const stMobTombInfo empty;
	std::map<unsigned long, stMobTombInfo>::const_iterator it = m_MobTombList.find(mobID);
	return it == m_MobTombList.end() ? empty : it->second;
}

// inserts a task into the map's scheduler and returns its identity
// OFFSET: 0x00699BF0
// FUNCTION: fn_16757
unsigned long CMapRes::InsertSchedule(std::tr1::shared_ptr<MapResScheduler::CTask>& in_Task)
{
	m_Scheduler.Insert(in_Task);
	return in_Task->GetIdentity();
}

// ASB7 0x699412: the players of the map who aren't dead
// OFFSET: 0x00699412
// FUNCTION: fn_16742
int CMapRes::GetLivePCCount()
{
	int count = 0;
	ForEach([&](CCharacter* character)
	{
		if (character != NULL && character->GetType() == PC_TYPE && !((CPC*)character)->IsDeadState())
			++count;
	});
	return count;
}

// ASB7 0x699572: the AID of the map's first script NPC with this sprite, 0 without one
// OFFSET: 0x00699572
// FUNCTION: fn_16745
unsigned long CMapRes::FindEventNpc(int in_job)
{
	unsigned long AID = 0;
	FindIf([in_job, &AID](CCharacter* character) -> bool
	{
		if (character != NULL && character->GetType() == NPC_EVT_TYPE && character->GetParameterValue64(VAR_JOB) == in_job)
		{
			AID = character->GetAccountID();
			return true;
		}
		return false;
	});
	return AID;
}

// ASB7 0x69a955: the map's monsters get the state that shows their HP, and appear again for the players around
// OFFSET: 0x0069A955
// FUNCTION: fn_16781
void CMapRes::ShowMobHP()
{
	// OFFSET: 0x00698FD9
	// FUNCTION: fn_16732
	ForEach([](CCharacter* character)
	{
		if (character == NULL || character->GetType() != NPC_MOB_TYPE)
			return;
		CNPC* npc = (CNPC*)character;
		npc->Reappear();
		npc->SetEffective(EFST_NPC_SHOW_HPBAR, 9999, 1, 0, 0, 0);
		CCharacterMgr::GetObj()->SendMsg(NULL, npc, CM_NOTIFY_INFOTOSECTION, 0, 0, 0, MSGpar::CVar());
	});
}

// OFFSET: 0x0069A900
// FUNCTION: fn_16780
void CMapRes::SetString(std::string in_key, std::string in_value)
{
	m_strings[in_key] = in_value;
}

// OFFSET: 0x0069945C
// FUNCTION: fn_16743
std::string CMapRes::GetString(std::string in_key) const
{
	std::map<std::string, std::string>::const_iterator it = m_strings.find(in_key);
	if (it != m_strings.end())
		return it->second;
	return "0";
}

#include "CMyPoint.h"
// OFFSET: 0x00699AAD
// FUNCTION: fn_16755
std::vector<CMyPoint> CMapRes::GetMovableCells(const int in_xPos, const int in_yPos, const int in_Range, const bool in_WithCentre)
{
	std::vector<CMyPoint> cells;
	for (int y = in_yPos - in_Range; y <= in_yPos + in_Range; ++y)
	{
		for (int x = in_xPos - in_Range; x <= in_xPos + in_Range; ++x)
		{
			if (!in_WithCentre && y == in_yPos && x == in_xPos)
				continue;
			if (IsMovableCell(x, y))
				cells.push_back(CMyPoint(x, y));
		}
	}
	return cells;
}
