// CITPMgr (ITPMgr.cpp): see ITPMgr.h. The item database's loaders (one stored procedure per item type), the item lists read from text files and Lua, and the inline functions of ITP.h the base build keeps here.
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include "ITPMgr.h"
#include "ThreadText.h"
#include "ITP.h"
#include "CashItemList.h"
#include "Path.h"
#include "NCriticalErrorLog.h"
#include "DSNFiles.h"
#include "NLuaMonsterAIMgr.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include <tuple>
#include "Actor.h"
#include "NPC.h"
#include "MapRes.h"

#define SQL_C_ITEMID SQL_C_SLONG  // an item number's column; name ours
extern CPathData g_pathData;
extern char g_GlobaldbPWD[64];

CItemListV2 g_NotDisappearAfterUsingItemList;
static const char g_itpFile[] = "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\itpmgr.cpp";  // the good result has its length in its type
CBuyingStoreItemList g_BuyingStoreItemList;

const char BUYING_STORE_FILENAME[] = "buyingstoreItemList.txt";

namespace
{
	// a statement handle of the item database's connection, freed with its cursor
	class lcDBHandler
	{
	public:
		lcDBHandler(SQLHDBC const in_hDBC)
			: m_hstmt(NULL), m_bOK(true)
		{
			SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, in_hDBC, &m_hstmt);
			if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
				m_bOK = false;
		}

		~lcDBHandler()
		{
			if (m_hstmt != NULL)
			{
				SQLCloseCursor(m_hstmt);
				SQLFreeHandle(SQL_HANDLE_STMT, m_hstmt);
			}
		}

		bool isOK() const { return m_bOK; }
		operator SQLHSTMT() const { return m_hstmt; }

	private:
		SQLHSTMT m_hstmt;
		bool m_bOK;
	};

	// OFFSET: 0x006F70DD
	// FUNCTION: fn_19072
	void FailLoadItemDB(const char* in_szMessage, const char* in_szDetail)
	{
		MessageBoxA(NULL, in_szMessage, in_szDetail, MB_OK);  // 0x6f70dd
		ExitProcess(0);
	}

	// OFFSET: 0x006F9CA0
	// FUNCTION: fn_19094
	const char* GetITPArmorUSP(unsigned long in_Type)
	{
		switch (in_Type)
		{
		case TYPE_ARMOR: return "usp_getarmor2";
		case TYPE_ARMORTM: return "usp_getarmorTM2";
		case TYPE_ARMORTB: return "usp_getarmorTB2";
		case TYPE_ARMORMB: return "usp_getarmorMB2";
		case TYPE_ARMORTMB: return "usp_getarmorTMB2";
		}
		return "usp_getarmor2";
	}

#define NEW_ARMOR(type) new (std::nothrow) type()
	// OFFSET: 0x006F9AAA
	// FUNCTION: fn_19093
	std::tr1::tuple<CITPArmor*, std::string> GetITPAmorObject(unsigned long in_Type)
	{
		std::string name;
		CITPArmor* armor;
		switch (in_Type)
		{
		case TYPE_ARMOR:
			armor = NEW_ARMOR(CITPArmor);
			name = "CITPArmor";
			break;
		case TYPE_ARMORTM:
			armor = NEW_ARMOR(CITPArmorTM);
			name = "CITPArmorTM";
			break;
		case TYPE_ARMORTB:
			armor = NEW_ARMOR(CITPArmorTB);
			name = "CITPArmorTB";
			break;
		case TYPE_ARMORMB:
			armor = NEW_ARMOR(CITPArmorMB);
			name = "CITPArmorMB";
			break;
		case TYPE_ARMORTMB:
			armor = NEW_ARMOR(CITPArmorTMB);
			name = "CITPArmorTMB";
			break;
		default:
			armor = NEW_ARMOR(CITPArmor);
			name = "CITPArmor";
			break;
		}
		return std::tr1::tuple<CITPArmor*, std::string>(armor, name);
	}

	// closes a Lua state when it goes out of scope
	class CAutoLuaClose
	{
	public:
		CAutoLuaClose(lua_State* L) : m_L(L) {}
		// OFFSET: 0x006F6BB6
		// FUNCTION: fn_19065
		~CAutoLuaClose()
		{
			if (m_L != NULL)
			{
				lua_close(m_L);
				m_L = NULL;
			}
		}

	private:
		lua_State* m_L;
	};
}



// OFFSET: 0x006F6AC8
// FUNCTION: fn_19062
CITPMgr::CITPMgr()
{
}

// OFFSET: 0x006F6C00
// FUNCTION: fn_19067
CITPMgr::~CITPMgr()
{
	for (std::map<unsigned long, CITP*>::iterator iter = m_itp.begin(); iter != m_itp.end(); )
	{
		delete iter->second;
		iter = m_itp.erase(iter);
	}
	m_effect.erase(m_effect.begin(), m_effect.end());
	m_itemName.erase(m_itemName.begin(), m_itemName.end());
}

// OFFSET: 0x006FBFEC
// FUNCTION: fn_19130
bool CITPMgr::Save(const char* fileName)
{
	FILE* fp = fopen(fileName, "w");
	if (fp == NULL)
		return false;

	for (std::map<std::string, ITEMID>::const_iterator iter = m_itemName.begin(); iter != m_itemName.end(); ++iter)
		fprintf(fp, "%s %d\n", iter->first.c_str(), iter->second);

	fclose(fp);
	return true;
}

// OFFSET: 0x006FAA8E
// FUNCTION: fn_19112
void CITPMgr::Init()
{

	m_effect["EFFECT01"] = 1;
	m_effect["EFFECT02"] = 2;
	m_effect["EFFECT03"] = 3;
	m_effect["EFFECT04"] = 4;
	m_effect["EFFECT05"] = 5;
	m_effect["EFFECT06"] = 6;
	m_effect["EFFECT07"] = 7;
	m_effect["EFFECT08"] = 8;
	m_effect["EFFECT09"] = 9;
	m_effect["EFFECT10"] = 10;
	m_effect["EFFECT11"] = 11;
	m_effect["EFFECT12"] = 12;
	m_effect["EFFECT13"] = 13;
	m_effect["EFFECT14"] = 14;
	m_effect["EFFECT15"] = 15;
	m_effect["EFFECT16"] = 16;
	m_effect["EFFECT17"] = 17;
	m_effect["EFFECT18"] = 18;
	m_effect["EFFECT19"] = 19;
	m_effect["EFFECT20"] = 20;
	m_effect["EFFECT21"] = 21;
	m_effect["EFFECT22"] = 22;
	m_effect["EFFECT23"] = 23;

	this->LoadITP();
	this->LoadCombiItemList(g_pathData.SetFileName(".\\itemdata\\combiItem.sc"));
	this->LoadItemMoveInfo();
	this->LoadCashItemList();
	this->LoadScrollItemList();
	this->LoadItemBindOnEquip();

	const FUNC_RESULT result = g_NotDisappearAfterUsingItemList.Load("NotDisappearAfterUsingItemList.lua");
	if (!std::get<0>(result))
	{
		MessageBoxA(NULL, FuncResultText(result), "CITPMgr::Init, Fail NotDisappearAfterUsingItemList.lua", MB_OK);
		ExitProcess(0);
	}
}

// OFFSET: 0x006FB3B6
// FUNCTION: fn_19121
bool CITPMgr::LoadCashItemList()
{
	CCashItemList cashItemList;
	if (!cashItemList.Load())
	{
		MessageBoxA(NULL, "Cash Item List Loading error", "syntax error", MB_OK);
		ExitProcess(0);
	}
	return true;
}

// OFFSET: 0x006FB849
// FUNCTION: fn_19124
void CITPMgr::LoadITP()
{
	this->GetHeal();
	this->GetSpecial();
	this->GetEvent();
	this->GetCard();
	this->GetArmor(TYPE_ARMOR);
	this->GetArmor(TYPE_ARMORTM);
	this->GetArmor(TYPE_ARMORTB);
	this->GetArmor(TYPE_ARMORMB);
	this->GetArmor(TYPE_ARMORTMB);
	this->GetWeapon();
	this->GetQuest();
	this->GetArrow();
	this->GetBothhand();
	this->GetBow();
	this->GetAmmo();
	this->GetGun();
	if (!this->GetThrow())
		MessageBoxA(NULL, "fail GetThrow()", "LoadITP", MB_OK);
	this->GetCashPointItem();
	this->GetCannonball();
	if (!this->OnReCheckItemID())
	{
		MessageBoxA(NULL, "LoadITP", "Invalid ItemID", MB_OK);  // in this order in the program (0x6fb900)
		exit(0);
	}
}

// OFFSET: 0x006FBC32
// FUNCTION: fn_19128
bool CITPMgr::OnReCheckItemID()
{
	struct ITEMNAME  // 0x1c bytes, name ours
	{
		int ITID;
		char Name[0x18];
	};
	std::vector<ITEMNAME> items;
	{
		NODBCSessionScope DBTrace(DBNAME::script); SQLHDBC m_hdbc = DBTrace.GetDBCHandle();
		lcDBHandler handler(m_hdbc);
		if (!handler.isOK())
			FailLoadItemDB("CITPMgr::OnReCheckItemID lcDBHandler false", "DB Load Error");

		SQLINTEGER cbInt = 0;
		SQLINTEGER cbStr = SQL_NTS;
		ITEMNAME item = { 0 };
		SQLBindCol(handler, 1, SQL_C_SLONG, &item.ITID, 0, &cbInt);
		SQLBindCol(handler, 2, SQL_C_CHAR, item.Name, sizeof(item.Name), &cbStr);
		SQLRETURN ret = SQLExecDirect(handler, (SQLCHAR*)"{call usp_GetallItems}", SQL_NTS);
		DBTrace.Check(ret, handler, "ITPMgr.cpp", 3537);
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("ITPMgr.cpp", 3540, "CITPMgr::OnReCheckItemID, {usp_GetallItems}, RET = %d\n", ret);
			FailLoadItemDB("CITPMgr::OnReCheckItemID, {usp_GetallItems} failed", "DB Load Error");
		}
		while ((ret = SQLFetch(handler)) != SQL_NO_DATA)
		{
			DBTrace.Check(ret, handler, "ITPMgr.cpp", 3550);
			if (SQL_ERROR == ret)
				FailLoadItemDB("CITPMgr::OnReCheckItemID, ::SQLFetch failed", "DB Load Error");
			items.push_back(item);
		}
	}
	for (std::vector<ITEMNAME>::iterator iter = items.begin(); iter != items.end(); ++iter)
	{
		if (iter->ITID != (int)this->GetITID(iter->Name))
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("ITPMgr.cpp", 3564, "not mismatch id and name %s(%d)", iter->Name, iter->ITID);
			return false;
		}
	}
	return true;
}

// OFFSET: 0x006FB408
// FUNCTION: fn_19122
int CITPMgr::LoadCombiItemList(const char* fileName)
{
	char buf[256];
	char msg[256];

	FILE* fp = fopen(fileName, "rt");
	if (fp == NULL)
	{
		sprintf_s(buf, sizeof(buf), "File not found! (%s)", fileName);
		MessageBoxA(NULL, buf, "Error", MB_OK);
		return 0;
	}

	int depth = 0;
	ITEMID combiITID = 2000000000;
	std::vector<ITEMID> items;
	while (fscanf(fp, "%s", buf) != EOF)
	{
		if (strstr(buf, "//") != NULL)
		{
			fgets(buf, sizeof(buf), fp);
		}
		else if (strcmp(buf, "{") == 0)
		{
			if (depth > 0)
			{
				sprintf_s(buf, sizeof(buf), "Check this file.(%s)", fileName);
				MessageBoxA(NULL, buf, "syntax error", MB_OK);
				return 0;
			}
			++depth;
			items.clear();
		}
		else if (strcmp(buf, "}") == 0)
		{
			if (depth <= 0)
			{
				sprintf_s(buf, sizeof(buf), "Check this file.(%s)", fileName);
				MessageBoxA(NULL, buf, "syntax error", MB_OK);
				return 0;
			}
			--depth;
			m_combiItem.insert(std::make_pair(combiITID, items));
			++combiITID;
		}
		else if (depth == 0)
		{
			m_itemName[buf] = combiITID;
			m_combiItemName[combiITID] = buf;  // 0x6fb5cd
		}
		else
		{
			ITEMID ITID = this->GetITID(buf);
			if (0 == ITID)
			{
				_snprintf_s(msg, sizeof(msg), _TRUNCATE, "file: %s\nNot exist Item! (%s)", fileName, buf);
				MessageBoxA(NULL, msg, "LoadCombiItemList ERROR", MB_OK);
				return 0;
			}
			items.push_back(ITID);
		}
	}

	fclose(fp);
	return 1;
}

// OFFSET: 0x006F9A78
// FUNCTION: fn_19092
CITP* CITPMgr::GetITP(ITEMID ITID)
{
	std::map<unsigned long, CITP*>::iterator iter;
	iter = m_itp.find(ITID);
	if (iter != m_itp.end())
		return iter->second;
	return NULL;
}

// OFFSET: 0x006F9D8A
// FUNCTION: fn_19099
short CITPMgr::GetItemWeight(ITEMID ITID)
{
	CITP* itp = this->GetITP(ITID);
	if (itp != NULL)
		return (short)itp->m_weight;
	return -1;
}

// ASB6 0x54ec3b
void CITP::InitAmmoGroup()
{
	this->SetAmmoGroup();
}

// OFFSET: 0x006F6DA4
// FUNCTION: fn_19071
int CITPMgr::AddITP(CITP* itp)
{
	itp->InitAmmoGroup();
	std::pair<std::map<unsigned long, CITP*>::iterator, bool> itpRet
		= m_itp.insert(std::make_pair(itp->m_ITID, itp));
	if (!itpRet.second)
	{
		char szMessage[1024] = { 0 };
		sprintf_s(szMessage, sizeof(szMessage), "ERROR [duplicate item id] - (name:%s, id:%d type:%d)",
			itp->m_name, itp->m_ITID, itp->GetType());
		NCriticalErrorLog::GetObj()->WriteFmt("ITPMgr.cpp", 410, "%s", szMessage);

		std::map<unsigned long, CITP*>::iterator iter = m_itp.find(itp->m_ITID);
		if (iter != m_itp.end())
		{
			CITP* other = iter->second;
			char szOther[1024] = { 0 };
			sprintf_s(szOther, sizeof(szOther), "\n(name:%s, id:%d type:%d)",
				other->m_name, other->m_ITID, other->GetType());
			NCriticalErrorLog::GetObj()->WriteFmt("ITPMgr.cpp", 418, "%s", szOther);
			strcat(szMessage, szOther);
		}
		MessageBoxA(NULL, szMessage, "AddITP()", MB_OK);
		return 0;
	}

	std::pair<std::map<std::string, ITEMID>::iterator, bool> nameRet
		= m_itemName.insert(std::make_pair(std::string(itp->m_name), itp->m_ITID));
	if (!nameRet.second)
	{
		char szMessage[1024] = { 0 };
		sprintf_s(szMessage, sizeof(szMessage), "ERROR [duplicate item id] - (name:%s, id:%d type:%d)",
			itp->m_name, itp->m_ITID, itp->GetType());
		NCriticalErrorLog::GetObj()->WriteFmt("ITPMgr.cpp", 432, "%s", szMessage);

		std::map<std::string, ITEMID>::iterator nameIter = m_itemName.find(itp->m_name);
		if (nameIter != m_itemName.end())
		{
			std::map<unsigned long, CITP*>::iterator iter = m_itp.find(nameIter->second);
			if (iter != m_itp.end())
			{
				CITP* other = iter->second;
				char szOther[1024] = { 0 };
				sprintf_s(szOther, sizeof(szOther), "\n(name:%s, id:%d type:%d)",
					other->m_name, other->m_ITID, other->GetType());
				NCriticalErrorLog::GetObj()->WriteFmt("ITPMgr.cpp", 444, "%s", szOther);
				strcat(szMessage, szOther);
			}
		}
		m_itp.erase(itpRet.first);
		MessageBoxA(NULL, szMessage, "AddITP()", MB_OK);
		return 0;
	}

	return 1;
}

// OFFSET: 0x006F99F6
// FUNCTION: fn_19090
ITEMID CITPMgr::GetITID(const char* name)
{
	std::map<std::string, ITEMID>::iterator iter;
	if ((iter = m_itemName.find(name)) != m_itemName.end())
		return iter->second;
	return 0;
}

int CITPMgr::FindITID(const char* name, unsigned long* ITID)
{
	std::string itemName;
	int count = 0;
	std::map<std::string, ITEMID>::iterator iter;
	for (iter = m_itemName.begin(); iter != m_itemName.end() && count < 10; ++iter)
	{
		itemName = iter->first.c_str();
		if (itemName.find(name) != std::string::npos)
		{
			ITID[count] = iter->second;
			++count;
		}
	}
	return count;
}

// OFFSET: 0x006F8EF7
// FUNCTION: fn_19086
unsigned long CITPMgr::GetEffectID(const char* name)
{
	std::map<std::string, unsigned long>::iterator iter;
	if ((iter = m_effect.find(name)) != m_effect.end())
		return iter->second;
	return 0xFFFFFFFF;
}

#include "ITPMgrAsb6.inl"

// OFFSET: 0x006FAFFA
// FUNCTION: fn_19114
bool CITPMgr::IsCard(const ITEMID in_ITID)
{
	const std::map<unsigned long, CITP*>::const_iterator iter = m_itp.find(in_ITID);
	if (iter == m_itp.end())
		return false;
	return iter->second->GetType() == 6;
}

// OFFSET: 0x006FB0EB
// FUNCTION: fn_19119
bool CITPMgr::IsShadowLocation(unsigned long in_Location) const
{
	return (in_Location & 0x3f0000) != 0;  // any of the six, also more than one together
}

// OFFSET: 0x006F8EB7
// FUNCTION: fn_19084
const char* CITPMgr::GetCombiItemName(const ITEMID in_ITID) const
{
	const std::map<int, std::string>::const_iterator iter = m_combiItemName.find(in_ITID);
	return iter != m_combiItemName.end() ? iter->second.c_str() : "UNKNOWN";
}

// OFFSET: 0x006FAFDC
// FUNCTION: fn_19113
int CITPMgr::IsApparel(ITEMID ITID)
{
	CITP* itp = this->GetITP(ITID);
	if (itp != NULL)
		return itp->IsApparel();
	return 0;
}

int CITPMgr::IsCashPointItem(ITEMID ITID)
{
	CITP* itp = this->GetITP(ITID);
	if (itp != NULL && itp->GetType() == TYPE_CASH_POINT_ITEM)
		return 1;
	return 0;
}

// OFFSET: 0x006F9D70
// FUNCTION: fn_19098
char* CITPMgr::GetItemName(ITEMID ITID)
{
	CITP* itp = this->GetITP(ITID);
	if (itp != NULL)
		return itp->m_name;
	return NULL;
}

// OFFSET: 0x006FB9FC
// FUNCTION: fn_19126
void CITPMgr::LoadItemMoveInfo()
{
	char buf[256];
	int i;
	int value;
	FILE* fp = fopen(g_pathData.SetFileName("ItemMoveInfoV5.txt"), "r");
	if (fp == NULL)
	{
		MessageBoxA(NULL, " ItemMoveInfoV5.txt file open error!!\n must required file(ItemMoveInfoV5.txt)", "error", MB_OK);
		exit(0);
	}

	while (!feof(fp))
	{
		fscanf(fp, "%s", buf);
		// three fgets (merged into one call): the fgets length's uses outweigh i, which the base keeps in memory
		if (strstr(buf, "//") != NULL)
		{
			fgets(buf, sizeof(buf), fp);
			continue;
		}
		CITP* itp = this->GetITP((ITEMID)atoi(buf));
		if (itp == NULL)
		{
			fgets(buf, sizeof(buf), fp);
			continue;
		}
		for (i = 0; i < 8; ++i)
		{
			fscanf(fp, "%d", &value);
			if (value == 1)
				itp->m_isMovable |= 1 << i;
		}
		fgets(buf, sizeof(buf), fp);
	}
	fclose(fp);
}

CItemList::CItemList()
{
	m_itemNum = 0;
}

CItemList::~CItemList()
{
	m_itemNum = 0;
}

// OFFSET: 0x006FB6F1
// FUNCTION: fn_19123
void CItemList::LoadFromFile(const char* fileName, int version)
{
	char line[256];
	char name[256];
	int count = 0;

	FILE* fp = fopen(fileName, "r");
	if (fp == NULL)
	{
		sprintf_s(name, 255, "%s open error", fileName);
		MessageBoxA(NULL, name, "error", MB_OK);
		return;
	}

	int fileVersion;
	fscanf(fp, "%d\n", &fileVersion);
	if (fileVersion != version)
		sprintf_s(name, 255, "%s old version?", fileName);

	while (!feof(fp))
	{
		memset(name, 0, 255);
		if (fgets(line, 255, fp) != NULL)
		{
			sscanf(line, "%s", name);
			if (strlen(name) != 0)
			{
				ITEMID ITID = g_itpMgr.GetITID(name);
				if (ITID != 0)
				{
					m_itemArray[count] = ITID;
					count += 2;
				}
			}
		}
	}
	m_itemNum = count;
	fclose(fp);
}

// OFFSET: 0x006F9DAA
// FUNCTION: fn_19101
int CItemList::GetNth(int n)
{
	if (m_itemNum - 1 < n)
		return -1;
	return m_itemArray[n];
}

// OFFSET: 0x006F9CE2
// FUNCTION: fn_19095
enumInventoryItemType CITPMgr::GetInventoryItemType(ITEMID ITID)
{
	CITP* itp = this->GetITP(ITID);
	if (itp == NULL)
		return INVENTORYITEMTYPE_UNNONE;

	switch (itp->GetType())
	{
	case TYPE_HEAL:
	case TYPE_SCHANGE:
	case TYPE_SPECIAL:
	case TYPE_EVENT:
	case TYPE_CARD:
		return INVENTORYITEMTYPE_NORMALITEM;
	case TYPE_ARROW:
	case TYPE_AMMO:
	case TYPE_THROWWEAPON:
	case TYPE_CANNONBALL:
		return INVENTORYITEMTYPE_NORMALARROWITEM;
	case TYPE_ARMOR:
	case TYPE_WEAPON:
	case TYPE_BOW:
	case TYPE_BOTHHAND:
	case TYPE_ARMORTM:
	case TYPE_ARMORTB:
	case TYPE_ARMORMB:
	case TYPE_ARMORTMB:
	case TYPE_GUN:
		return INVENTORYITEMTYPE_EQUIPITEM;
	case TYPE_QUEST:
		return INVENTORYITEMTYPE_QUESTITEM;
	case TYPE_CASH_POINT_ITEM:
		return INVENTORYITEMTYPE_CASHPOINTITEM;
	}
	return INVENTORYITEMTYPE_UNNONE;
}

// OFFSET: 0x006FBB25
// FUNCTION: fn_19127
void CITPMgr::LoadScrollItemList()
{
	m_scrollItem.clear();

	FILE* fp = fopen(g_pathData.SetFileName("ScrollItemList.txt"), "r");
	if (fp == NULL)
		return;

	char buf[1024];
	while (!feof(fp))
	{
		memset(buf, 0, sizeof(buf));
		if (fgets(buf, sizeof(buf), fp) != NULL)
		{
			for (char* token = strtok(buf, " \t\n\0"); token != NULL && strstr(token, "//") == NULL;
				token = strtok(NULL, " \t\n\0"))
			{
				unsigned long itemID = atoi(token);
				// the PDB's unsigned long: the implicit conversion binds operator[](const key_type&), the base's call
				m_scrollItem[itemID] = itemID;
			}
		}
	}
	fclose(fp);
}

// OFFSET: 0x006FB0C1
// FUNCTION: fn_19118
bool CITPMgr::IsScrollItem(ITEMID ITID)
{
	std::map<ITEMID, ITEMID>::iterator iter = m_scrollItem.find(ITID);
	if (iter == m_scrollItem.end())
		return false;
	return true;
}

// OFFSET: 0x006FB919
// FUNCTION: fn_19125
void CITPMgr::LoadItemBindOnEquip()
{
	FILE* fp = fopen(g_pathData.SetFileName("BindOnEquip.txt"), "r");
	if (fp == NULL)
		return;

	char buf[256];
	while (!feof(fp))
	{
		memset(buf, 0, sizeof(buf));
		if (fgets(buf, sizeof(buf), fp) == NULL)
			break;

		char* token = strtok(buf, " \t\n\0");
		if (token != NULL && strstr(token, "//") == NULL)
		{
			ITEMID ITID = this->GetITID(token);
			if (0 != ITID)
			{
				CITP* itp = this->GetITP(ITID);
				if (itp != NULL)
					itp->m_isBindOnEquip = true;
			}
		}
	}
	fclose(fp);
}

// OFFSET: 0x006FB038
// FUNCTION: fn_19115
const bool CITPMgr::IsCostumeItem(unsigned long location) const
{
	switch (location)
	{
	case LOCATION_COSTUME_HEAD2:
	case LOCATION_COSTUME_HEAD3:
	case LOCATION_COSTUME_HEAD:
	case LOCATION_COSTUME_ROBE:
	case LOCATION_COSTUME_HEAD_TB:
	case LOCATION_COSTUME_HEAD_TM:
	case LOCATION_COSTUME_HEAD_MB:
	case LOCATION_COSTUME_HEAD_TMB:
		return true;
	}
	return false;
}


// OFFSET: 0x006FBE9C
// FUNCTION: fn_19129
bool CBuyingStoreItemList::OpenFileBuyingStoreItemList()
{
	FILE* fp = NULL;
	if (fopen_s(&fp, BUYING_STORE_FILENAME, "rt") != 0 || fp == NULL)
		return false;

	char line[512] = { 0 };
	char item[512] = { 0 };
	while (!feof(fp))
	{
		memset(line, 0, sizeof(line));
		fgets(line, sizeof(line), fp);
		if (strlen(line) < 3 || strstr(line, "//") != NULL)
			continue;
		sscanf(line, "%s#", item);
		ITEMID ITID = (ITEMID)atoi(item);
		m_BuyingStoreItemList.insert(ITID);
	}
	fclose(fp);
	_flushall();
	return true;
}

bool CBuyingStoreItemList::IsPossibleTradeItem(ITEMID ITID)
{
	if (m_BuyingStoreItemList.end() == m_BuyingStoreItemList.find(ITID))
		return false;
	return true;
}

// OFFSET: 0x006F6B2F
// FUNCTION: fn_19063
CItemListV2::CItemListV2()
{
	m_ItemList.clear();
}

// OFFSET: 0x006F6D0D
// FUNCTION: fn_19068
CItemListV2::~CItemListV2()
{
	m_ItemList.clear();
}

#define AEGIS_LOADED(in_Good, in_Text, in_Line) FUNC_RESULT(in_Good, in_Text, g_itpFile, in_Line)
// OFFSET: 0x006FB0FC
// FUNCTION: fn_19120
FUNC_RESULT CItemListV2::Load(const char* fileName)  // 0x6fb0fc
{
	lua_State* L = luaL_newstate();
	if (L == NULL)
		return AEGIS_LOADED(false, "luaL_newstate()", 0xd83);
	CAutoLuaClose autoClose(L);

	if (luaL_loadfile(L, g_pathData.SetFileName(fileName)) != 0 || lua_pcall(L, 0, 0, 0) != 0)
		return AEGIS_LOADED(false, ThreadText("lua_pcall error LUA FILE LOAD FAIL : %s", fileName), 0xd8e);

	lua_getfield(L, LUA_GLOBALSINDEX, "ItemList");
	if (lua_type(L, -1) != LUA_TTABLE)
		return AEGIS_LOADED(false, "lua_istable()", 0xd93);

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		// two returns (not one ||): their EH state stores make -1 the constant LTCG keeps in ebx, as the base build does
		if (!lua_isnumber(L, -2))
			return AEGIS_LOADED(false, "lua_isnumber()", 0xd98);
		if (!lua_isstring(L, -1))
			return AEGIS_LOADED(false, "lua_isstring()", 0xd99);
		lua_tonumber(L, -2);
		const char* name = lua_tostring(L, -1);
		lua_pop(L, 1);
		const ITEMID ITID = g_itpMgr.GetITID(name);
		if (0 == ITID)
			return AEGIS_LOADED(false, ThreadText("unknown item %s", name), 0xda2);
		m_ItemList.insert(ITID);  // a const lvalue: set::insert(const value_type&), as the base build calls
	}
	return AEGIS_LOADED(true, "good", 0xda8);
}
#undef AEGIS_LOADED

bool CItemListV2::IsPartOfItemList(ITEMID ITID)
{
	return m_ItemList.end() != m_ItemList.find(ITID);
}

// folded in the base build, bytes read from its twin
// FOLDED: fn_01346
__declspec(noinline) short CActor::GetHealthState()
{
	return 0;
}

// FOLDED: fn_01346
__declspec(noinline) short CActor::GetBodyState()
{
	return 0;
}

// FOLDED: fn_01346
__declspec(noinline) int CNPC::GetMaxSP()
{
	return 0;
}

// the base build's body is 3 bytes: returns 0 (inferred from the size)
// FOLDED: fn_01346
unsigned long CMapRes::GetGDID()
{
	return 0;
}

