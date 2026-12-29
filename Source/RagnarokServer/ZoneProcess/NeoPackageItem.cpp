// CNeoPackageItem (base build: NeoPackageItem.obj): the package items. The package tables are read by the Lua loaders
// (NeoPackageItem_Lua.cpp); a box named "must" gives all its items, any other box gives one by weight (the item's
// Rndrate less the Gift_Number already given).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include <winsock2.h>
#include <windows.h>
#include <io.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include <memory>
#include "AegisBuilds.h"
#include <new>
#include <string>
#include <vector>
#include "NeoPackageItem.h"
#include "NeoPackageItem_Lua.h"
#include "ITPMgr.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"

using namespace NEO_PACKAGEITEM;

static const char NaturalRandomBoxName[] = "natural_random";  // a box that draws by weight every time

CActualNeoPackageItem* CActualNeoPackageItem::m_cpSelf = NULL;

// OFFSET: 0x006A6923
// FUNCTION: fn_17133
CNeoPackageItem::CNeoPackageItem()
	: m_Random2((unsigned long)time(NULL))
{
	m_PackageList.clear();
}

// OFFSET: 0x006A6C1A
// FUNCTION: fn_17144
CNeoPackageItem::~CNeoPackageItem()
{
}

// OFFSET: 0x006A7440
// FUNCTION: fn_17165
bool CNeoPackageItem::IsExistLuaFile()
{
	return _access(PackageItemLuaFileName, 0) == 0;
}

// OFFSET: 0x006A6BD5
// FUNCTION: fn_17143
CActualNeoPackageItem::~CActualNeoPackageItem()
{
}

// OFFSET: 0x006A6E04
// FUNCTION: fn_17152
bool CActualNeoPackageItem::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CActualNeoPackageItem();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x006A6ED8
// FUNCTION: fn_17154
void CActualNeoPackageItem::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006A73DD
// FUNCTION: fn_17164
void CNeoPackageItem::InsertItem(int in_PackageID, const char* in_BoxName, const InItem& in_Item)
{
	m_PackageList[in_PackageID].BoxList[in_BoxName].ItemList.push_back(in_Item);
}

// OFFSET: 0x006A71BF
// FUNCTION: fn_17159
void CNeoPackageItem::DoReset()
{
	for (std::map<int, Package>::iterator package = m_PackageList.begin(); package != m_PackageList.end(); ++package)
	{
		package->second.nGetMaxCount = 0;
		for (std::map<std::string, Box>::iterator box = package->second.BoxList.begin();
			box != package->second.BoxList.end(); ++box)
		{
			box->second.Gift_Number = 0;
			box->second.MaxRandomRate = 0;
			for (std::vector<InItem>::iterator item = box->second.ItemList.begin(); item != box->second.ItemList.end();
				++item)
				item->Gift_Number = 0;
		}
	}
}

// OFFSET: 0x006A70B9
// FUNCTION: fn_17158
bool CNeoPackageItem::DoMaxRandom()
{
	bool result = true;
	for (std::map<int, Package>::iterator package = m_PackageList.begin(); package != m_PackageList.end(); ++package)
	{
		const int packageID = package->first;
		std::map<std::string, Box>& boxList = package->second.BoxList;
		for (std::map<std::string, Box>::iterator box = boxList.begin();
			box != boxList.end(); ++box)
		{
			Box& curBox = box->second;
			std::string boxName = box->first;
			if (boxName.compare("must") == 0)
				continue;
			for (std::vector<InItem>::iterator item = curBox.ItemList.begin(); item != curBox.ItemList.end();
				++item)
			{
				unsigned int sum = item->Rndrate + curBox.MaxRandomRate;
				if (sum >= INT_MAX)
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\neopackageitem.cpp", 135,
						"[MaxRandRat(%d) >= INT_MAX(%d)]  Package[%s]Boxitem[%s]", curBox.MaxRandomRate, INT_MAX,
						g_itpMgr.GetItemName((ITEMID)packageID), boxName.c_str());
					result = false;
					break;
				}
				curBox.MaxRandomRate = sum;
			}
		}
	}
	return result;
}

// OFFSET: 0x006A6F08
// FUNCTION: fn_17156
void CNeoPackageItem::DoGetMaxCount()
{
	for (std::map<int, Package>::iterator package = m_PackageList.begin(); package != m_PackageList.end(); ++package)
	{
		Package& info = package->second;
		info.nGetMaxCount = 0;
		for (std::map<std::string, Box>::const_iterator box = info.BoxList.begin(); box != info.BoxList.end(); ++box)
		{
			std::string boxName = box->first;
			if (boxName.compare("must") == 0)
				info.nGetMaxCount += (int)box->second.ItemList.size();
			else
				info.nGetMaxCount += box->second.ItemList.size() > 0 ? 1 : 0;
		}
	}
}

// OFFSET: 0x006A6FBA
// FUNCTION: fn_17157
void CNeoPackageItem::DoGetMaxWeight()
{
	for (std::map<int, Package>::iterator package = m_PackageList.begin(); package != m_PackageList.end(); ++package)
	{
		int total = 0;
		for (std::map<std::string, Box>::const_iterator box = package->second.BoxList.begin();
			box != package->second.BoxList.end(); ++box)
		{
			if (box->first.compare("must") == 0)
			{
				for (std::vector<InItem>::const_iterator item = box->second.ItemList.begin();
					item != box->second.ItemList.end(); ++item)
					total += g_itpMgr.GetItemWeight((ITEMID)item->ITID) * item->Cnt;
			}
			else
			{
				int best = 0;
				for (std::vector<InItem>::const_iterator item = box->second.ItemList.begin();
					item != box->second.ItemList.end(); ++item)
				{
					if (g_itpMgr.GetItemWeight((ITEMID)item->ITID) * item->Cnt > best)
						best = g_itpMgr.GetItemWeight((ITEMID)item->ITID) * item->Cnt;
				}
				total += best;
			}
		}
		package->second.nTotalWeight = total;
	}
}

// OFFSET: 0x006A72D1
// FUNCTION: fn_17162
RESULT_VALUES CNeoPackageItem::Init()
{
	std::tr1::shared_ptr<CNeoPackageItem_Lua> lua(new (std::nothrow) CNeoPackageItem_Lua());
	if (lua.get() == NULL)
		return RESULT_NULL_PTR;
	if (!lua->Load_PackageItem())
		return RESULT_LUAFILE_LOADING_FAILED;
	DoReset();
	if (!DoMaxRandom())
		return RESULT_RANDOM_INT_MAX_OVER;
	DoGetMaxCount();
	DoGetMaxWeight();
	if (_access(GiftNumberInfoFileName, 0) == 0)
	{
		if (!lua->Load_Gift_NumberInfo())
			SaveGift_NumberInfo();
	}
	return REULST_SUCCESS;
}

// FOLDED: fn_03353
bool CNeoPackageItem::IsPackageItem(int in_PackageID) const
{
	return m_PackageList.end() != m_PackageList.find(in_PackageID);
}

int CNeoPackageItem::GetMaxItem(int in_PackageID) const
{
	std::map<int, Package>::const_iterator package = m_PackageList.find(in_PackageID);
	if (package == m_PackageList.end())
		return 0;
	return package->second.nGetMaxCount;
}

// OFFSET: 0x004797AF
// FUNCTION: fn_03517
int CNeoPackageItem::GetMaxWeight(int in_PackageID) const
{
	std::map<int, Package>::const_iterator package = m_PackageList.find(in_PackageID);
	return package == m_PackageList.end() ? 0 : package->second.nTotalWeight;
}

// OFFSET: 0x006A7CD1
// FUNCTION: fn_17170
std::vector<ProvideItem> CNeoPackageItem::UnPack_PackageItem(int in_PackageID, CPseudoRandom& io_Random)
{
	std::vector<ProvideItem> provideList;
	std::map<int, Package>::iterator package = m_PackageList.find(in_PackageID);
	if (package != m_PackageList.end())
	{
		for (std::map<std::string, Box>::iterator box = package->second.BoxList.begin();
			box != package->second.BoxList.end(); ++box)
		{
			if (box->first.compare("must") == 0)
				UnPack_MustPackageItem(box->second, provideList);
			else if (box->first.compare(NaturalRandomBoxName) == 0)
				UnPack_NaturalRandomPackageItem(box->second, io_Random.GetWide(), provideList);
			else
				UnPack_RandomPackageItemV2(box->second, io_Random.GetWide(), provideList);
		}
	}
	return provideList;
}

// OFFSET: 0x006A7FC8
// FUNCTION: fn_17175
void CNeoPackageItem::UpdatePackageItem(ITEMID in_PackageID, const std::vector<ProvideItem>& in_ProvideList)
{
	std::map<int, Package>::iterator package = m_PackageList.find(in_PackageID);
	if (package == m_PackageList.end())
		return;
	for (std::vector<ProvideItem>::const_iterator provide = in_ProvideList.begin(); provide != in_ProvideList.end();
		++provide)
	{
		const std::pair<std::string, Box*> found = package->second.FindBox(provide->BoxID);
		if (found.second == NULL || found.first == "" || found.first == "must" || found.first == "natural_random")
			continue;
		Box* const box = found.second;
		if (box->MaxRandomRate - 1 > box->Gift_Number)
		{
			box->Gift_Number++;
			for (std::vector<InItem>::iterator item = box->ItemList.begin(); item != box->ItemList.end(); ++item)
			{
				if (provide->ITID == item->ITID)
				{
					item->Gift_Number++;
					break;
				}
			}
		}
		else
		{
			box->Gift_Number = 0;
			for (std::vector<InItem>::iterator item = box->ItemList.begin(); item != box->ItemList.end(); ++item)
				item->Gift_Number = 0;
			return;
		}
	}
}

// OFFSET: 0x006A7F49
// FUNCTION: fn_17174
void CNeoPackageItem::UnPack_RandomPackageItemV2(const Box& in_Box, unsigned int in_Random,
	std::vector<ProvideItem>& out_ProvideList) const
{
	if (in_Box.ItemList.begin() == in_Box.ItemList.end())
		return;
	unsigned int remain = in_Box.MaxRandomRate - in_Box.Gift_Number;
	if (remain == 0)
		return;
	unsigned int pick = in_Random % remain;
	int sum = 0;
	for (std::vector<InItem>::const_iterator item = in_Box.ItemList.begin(); item != in_Box.ItemList.end(); ++item)
	{
		int weight = item->Rndrate - item->Gift_Number;
		if (weight <= 0)
			continue;
		if (sum <= pick && sum + weight > pick)
		{
			out_ProvideList.push_back(ProvideItem(item->ITID, item->Cnt, item->HireHour, item->bBroadcasting, item->bGUID, in_Box.BoxID));
			break;
		}
		sum += weight;
	}
}

// OFFSET: 0x006A7DB3
// FUNCTION: fn_17171
void CNeoPackageItem::UnPack_MustPackageItem(const Box& in_Box, std::vector<ProvideItem>& out_ProvideList) const
{
	for (std::vector<InItem>::const_iterator item = in_Box.ItemList.begin(); item != in_Box.ItemList.end(); ++item)
	{
		out_ProvideList.push_back(ProvideItem(item->ITID, item->Cnt, item->HireHour, item->bBroadcasting, item->bGUID, in_Box.BoxID));
	}
}

// OFFSET: 0x006A6DA5
// FUNCTION: fn_17151
bool CNeoPackageItem::ConvertLua_AddPackageItem(int in_PackageID, InItem* in_Item, std::string in_BoxName)
{
	if (in_PackageID < 0)
		return false;
	m_PackageList[in_PackageID].BoxList[in_BoxName].ItemList.push_back(*in_Item);
	return true;
}

// OFFSET: 0x006A7455
// FUNCTION: fn_17166
bool CNeoPackageItem::MakeLuaFile2()
{
	if (rename("ItemPackage.txt", "ItemPackage.txt.backup") != 0)
		return false;
	if (rename("CreatePackage.txt", "CreatePackage.txt.backup") != 0)
		return false;
	FILE* file = fopen(PackageItemLuaFileName, "wt");
	if (file == NULL)
		return false;
	convertLua(file);
	const char* tail[] = {
		"function main()",
		"\tfor packagename, package in pairs(tbl) do",
		"\t\tfor serialnumber, box in pairs(package)  do",
		"\t\t\tresult, msg = InsertPackage(packagename, box.name, box.item, box.cnt, box.hour, box.onair, box.guid, box.probability );",
		"\t\t\tif ( not result )then return false, msg; end",
		"\t\tend",
		"\tend",
		"\treturn true,\"success\"",
		"end"
	};
	for (unsigned int i = 0; i < 9; i++)
		fprintf(file, "%s\n", tail[i]);
	fclose(file);
	return true;
}

// OFFSET: 0x006A752E
// FUNCTION: fn_17167
void CNeoPackageItem::PackageListClear()
{
	m_PackageList.clear();
}

// OFFSET: 0x006A82B1
// FUNCTION: fn_17185
void CNeoPackageItem::convertLua(FILE* in_pFile)
{
	fprintf(in_pFile, "tbl = \n");
	fprintf(in_pFile, "{\n");
	for (std::map<int, Package>::const_iterator package = m_PackageList.begin(); package != m_PackageList.end(); ++package)
	{
		const char* const packageName = g_itpMgr.GetItemName((ITEMID)package->first);
		if (packageName == NULL)
			continue;
		fprintf(in_pFile, "\t[\"%s\"] = \n", packageName);
		fprintf(in_pFile, "\t{\n");
		const std::map<std::string, Box>& boxList = package->second.BoxList;
		for (std::map<std::string, Box>::const_iterator box = boxList.begin();
			box != boxList.end(); ++box)
		{
			const Box& curBox = box->second;
			std::string boxName = box->first;
			for (std::vector<InItem>::const_iterator item = curBox.ItemList.begin(); item != curBox.ItemList.end();
				++item)
			{
				const char* const itemName = g_itpMgr.GetItemName((ITEMID)item->ITID);
				if (itemName == NULL)
					continue;
				fprintf(in_pFile,
					"\t\t{name = \"%s\", item = \"%s\", cnt = %d, hour = %d, onair = %s, guid = %s, probability= %d};\n",
					boxName.c_str(), itemName, item->Cnt, item->HireHour,
					item->bBroadcasting == true ? "true" : "false", item->bGUID == true ? "true" : "false",
					item->Rndrate);
			}
		}
		fprintf(in_pFile, "\t},\n");
	}
	fprintf(in_pFile, "};\n\n\n");
}

// OFFSET: 0x006A7C57
// FUNCTION: fn_17169
void CNeoPackageItem::SetGiftNumber(int in_PackageID, const std::string& in_BoxName, int in_ItemID, int in_GiftNumber)
{
	std::map<int, Package>::iterator package = m_PackageList.find(in_PackageID);
	if (m_PackageList.end() == package)
		return;
	for (std::map<std::string, Box>::iterator box = package->second.BoxList.begin();
		box != package->second.BoxList.end(); ++box)
	{
		if (!(in_BoxName == box->first))
			continue;
		for (std::vector<InItem>::iterator item = box->second.ItemList.begin(); item != box->second.ItemList.end();
			++item)
		{
			if (in_ItemID == item->ITID)
			{
				box->second.Gift_Number += in_GiftNumber;
				item->Gift_Number = in_GiftNumber;
				return;
			}
		}
	}
}

// OFFSET: 0x006A7536
// FUNCTION: fn_17168
bool CNeoPackageItem::SaveGift_NumberInfo()
{
	std::vector<std::string> lines;
	lines.push_back("tbl =");
	lines.push_back("{");
	for (std::map<int, Package>::const_iterator package = m_PackageList.begin(); package != m_PackageList.end(); ++package)
	{
		const int packageID = package->first;
		const std::map<std::string, Box>& boxList = package->second.BoxList;
		bool headerWritten = false;
		for (std::map<std::string, Box>::const_iterator box = boxList.begin();
			box != boxList.end(); ++box)
		{
			const Box& curBox = box->second;
			if (headerWritten == false && curBox.Gift_Number > 0)
			{
				lines.push_back(std::string("\t--") + std::string(g_itpMgr.GetItemName((ITEMID)packageID)));
				char buffer[260] = { 0 };
				wsprintfA(buffer, "\t[%d] = ", packageID);
				lines.push_back(buffer);
				lines.push_back("\t{");
				headerWritten = true;
			}
			std::string boxName = box->first;
			for (std::vector<InItem>::const_iterator item = curBox.ItemList.begin(); item != curBox.ItemList.end();
				++item)
			{
				if (item->Gift_Number <= 0)
					continue;
				lines.push_back(std::string("\t\t--") + std::string(g_itpMgr.GetItemName((ITEMID)item->ITID)));
				char buffer[260] = { 0 };
				wsprintfA(buffer, "\t\t{ name = \"%s\" , item_id = %d , gift_number = %d };", boxName.c_str(),
					item->ITID, item->Gift_Number);
				lines.push_back(buffer);
			}
		}
		if (headerWritten)
			lines.push_back("\t},");
	}
	lines.push_back("};");
	lines.push_back("");
	lines.push_back("");
	lines.push_back("");
	lines.push_back("function main()");
	lines.push_back("\tfor packageid, package in pairs(tbl) do");
	lines.push_back("\t\tfor serialnumber, box in pairs(package)  do");
	lines.push_back("\t\t\tresult, msg = SetGiftNumber(packageid, box.name, box.item_id, box.gift_number );");
	lines.push_back("\t\t\tif ( not result )then return false, msg; end");
	lines.push_back("\t\tend");
	lines.push_back("\tend");
	lines.push_back("\treturn true,\"success\"");
	lines.push_back("end");

	bool result = true;
	FILE* file = NULL;
	if (fopen_s(&file, GiftNumberInfoFileName, "wt") == 0 && file != NULL)
	{
		for (std::vector<std::string>::iterator line = lines.begin(); line != lines.end(); ++line)
			fprintf(file, "%s\n", line->c_str());
		if (file != NULL)
		{
			fclose(file);
			file = NULL;
		}
	}
	else
		result = false;
	return result;
}

// OFFSET: 0x006A7DFF
// FUNCTION: fn_17172
void CNeoPackageItem::UnPack_NaturalRandomPackageItem(const Box& in_Box, unsigned int in_Random,
	std::vector<ProvideItem>& out_ProvideList) const
{
	if (in_Box.ItemList.empty())
		return;
	const unsigned int pick = in_Random % in_Box.MaxRandomRate;
	unsigned int sum = 0;
	for (std::vector<InItem>::const_iterator item = in_Box.ItemList.begin(); item != in_Box.ItemList.end(); ++item)
	{
		if (sum <= pick && sum + item->Rndrate > pick)
		{
			ProvideItem provide;
			provide.ITID = item->ITID;
			provide.Cnt = item->Cnt;
			provide.HireHour = item->HireHour;
			provide.bBroadcasting = item->bBroadcasting;
			provide.bGUID = item->bGUID;
			provide.BoxID = in_Box.BoxID;
			out_ProvideList.push_back(provide);
			break;
		}
		sum += item->Rndrate;
	}
}

// --- the GM's test (packageitemtest) ---

CTestNeoPackageItem* CTestNeoPackageItem::m_cpSelf = NULL;

// OFFSET: 0x006A6C60
// FUNCTION: fn_17145
CTestNeoPackageItem::~CTestNeoPackageItem()
{
}

// OFFSET: 0x006A6E6E
// FUNCTION: fn_17153
bool CTestNeoPackageItem::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CTestNeoPackageItem();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x006A6EF0
// FUNCTION: fn_17155
void CTestNeoPackageItem::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006A7398
// FUNCTION: fn_17163
void CTestNeoPackageItem::CopyFrom(const CNeoPackageItem* const in_cpPackages)
{
	m_PackageList.clear();
	m_PackageList.insert(in_cpPackages->m_PackageList.begin(), in_cpPackages->m_PackageList.end());
	for (std::map<int, Package>::iterator package = m_PackageList.begin();
		package != m_PackageList.end(); ++package)
		package->second.ResetGiftNumber();
}

// OFFSET: 0x0048F2C6
// FUNCTION: fn_04066
bool CTestNeoPackageItem::IsBusy() const
{
	return m_Time + 30000 > timeGetTime();
}

// OFFSET: 0x006A7221
// FUNCTION: fn_17160
bool CTestNeoPackageItem::Begin(const int in_PackageID)
{
	if (this->IsBusy())
		return false;
	const std::map<int, Package>::iterator package = m_PackageList.find(in_PackageID);
	if (package == m_PackageList.end())
		return false;
	package->second.ResetGiftNumber();
	m_Time = timeGetTime();
	return true;
}

// OFFSET: 0x006A7E6C
// FUNCTION: fn_17173
std::map<int, int> CTestNeoPackageItem::Unpack(CPC* in_pPC, const int in_PackageID, const int in_Count)
{
	std::map<int, int> items;
	for (int i = 0; i < in_Count; ++i)
	{
		const std::vector<ProvideItem> list = UnPack_PackageItem(in_PackageID, m_Random2);
		for (std::vector<ProvideItem>::const_iterator item = list.begin(); item != list.end(); ++item)
			items[item->ITID]++;
		UpdatePackageItem(in_PackageID, list);
		for (int skip = 0; skip < rand() % 10; ++skip)
			m_Random2();
	}
	m_Time = timeGetTime();
	return items;
}

// OFFSET: 0x006A726E
// FUNCTION: fn_17161
int CTestNeoPackageItem::GetItemCount(const int in_PackageID, const int in_ITID) const
{
	const std::map<int, Package>::const_iterator package = m_PackageList.find(in_PackageID);
	if (package == m_PackageList.end())
		return 0;
	for (std::map<std::string, Box>::const_iterator box = package->second.BoxList.begin();
		box != package->second.BoxList.end(); ++box)
		for (std::vector<InItem>::const_iterator item = box->second.ItemList.begin(); item != box->second.ItemList.end(); ++item)
			if (item->ITID == in_ITID)
				return item->Cnt;
	return 0;
}
