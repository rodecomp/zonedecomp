// The GM commands of ASB7 (0x50c055, 0x50c389, 0x50c3a9, 0x50c500, 0x50cb33, 0x511a87, 0x522e47, 0x522f92, 0x5238af,
// 0x523f9a, 0x5240da, 0x524d49) and ItemCreate (0x51a0b8), which asks each of them before it looks for an item or a monster
// of the name. Included by PCPacketHandler.cpp. The functions' names are ours.
#include "../shared/ThreadText.h"

#pragma pack(push, 1)
struct PACKET_ZC_WHISPER_SERVER  // 0x97, the text follows
{
	short PacketType;
	unsigned short PacketLength;
	char Sender[24];
	int isAdmin;
};
#pragma pack(pop)

namespace
{
// 0x50c055: "agit,empelium,hp,HP" and "agit,empelium,maxhp,HP" set the emperium's HP
bool GM_Agit(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "agit", 4) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
	{
		in_pc->AddErrorCnt("PCPacketHandler.cpp", 0x396c, 4, timeGetTime());
		return true;
	}
	CAgitMapRes* const mapRes = (CAgitMapRes*)in_pc->m_mapRes;
	if (!mapRes->IsAgit())
		return true;
	const char* cmd = strchr(in_pCmd, ',');
	if (cmd == NULL)
		return true;
	if (strncmp(cmd, ",empelium", 9) != 0)
		return true;
	cmd = strchr(++cmd, ',');
	if (cmd == NULL)
		return true;
	if (strncmp(cmd, ",hp", 3) == 0)
	{
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		char text[100] = { 0 };
		_snprintf_s(text, sizeof(text), _TRUNCATE, "%s", ++cmd);
		const int value = atoi(text);
		CNPC* const emperium = mapRes->GetNPC(1);
		if (emperium != NULL)
		{
			emperium->UpdateParameterValue(VAR_HP, value);
			int hp = 0;
			int maxhp = 0;
			emperium->GetParameterValue(VAR_HP, hp);
			emperium->GetParameterValue(VAR_MAXHP, maxhp);
			SendGMWhisper(in_pc, "Empelium hp : %d/%d", hp, maxhp);
		}
	}
	else if (strncmp(cmd, ",maxhp", 6) == 0)
	{
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		char text[100] = { 0 };
		_snprintf_s(text, sizeof(text), _TRUNCATE, "%s", ++cmd);
		const int value = atoi(text);
		CNPC* const emperium = mapRes->GetNPC(1);
		if (emperium != NULL)
		{
			emperium->UpdateParameterValue(VAR_MAXHP, value);
			int hp = 0;
			int maxhp = 0;
			emperium->GetParameterValue(VAR_HP, hp);
			emperium->GetParameterValue(VAR_MAXHP, maxhp);
			SendGMWhisper(in_pc, "Empelium hp : %d/%d", hp, maxhp);
		}
	}
	return true;
}

#pragma pack(push, 1)
struct PACKET_ZI_CSAUTH  // name ours
{
	short PacketType;
	unsigned long AID;
	unsigned char type;  // 0 get, 1 on, 2 off
};
#pragma pack(pop)

// 0x5238af: "securitysolution,csauth,get", "...,set,on" and "...,set,off" go to the inter server as packet 0x2eef
bool GM_SecuritySolution(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "securitysolution", 16) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 22) == false)
		return true;
	const char* cmd = strchr(in_pCmd, ',');
	if (cmd == NULL)
		return true;
	if (strncmp(cmd, ",csauth", 7) == 0)
	{
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		if (strncmp(cmd, ",get", 4) == 0)
		{
			PACKET_ZI_CSAUTH packet = { 0 };
			packet.PacketType = 0x2eef;
			packet.AID = in_pc->GetAccountID();
			packet.type = 0;
			C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
		}
		else if (strncmp(cmd, ",set", 4) == 0)
		{
			cmd = strchr(++cmd, ',');
			if (cmd == NULL)
				return true;
			if (strncmp(cmd, ",on", 3) == 0)
			{
				PACKET_ZI_CSAUTH packet = { 0 };
				packet.PacketType = 0x2eef;
				packet.AID = in_pc->GetAccountID();
				packet.type = 1;
				C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
			}
			else if (strncmp(cmd, ",off", 4) == 0)
			{
				PACKET_ZI_CSAUTH packet = { 0 };
				packet.PacketType = 0x2eef;
				packet.AID = in_pc->GetAccountID();
				packet.type = 2;
				C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
			}
		}
	}
	return true;
}

// 0x524d49: "refinitem NAME LEVEL" puts an item into the body; the exe doesn't tell the client
bool GM_RefineItem(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "refinitem", 9) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
		return true;
	char name[256] = { 0 };
	int level = 0;
	_snscanf(in_pCmd, strlen(in_pCmd), "refinitem %s %d", name, &level);  // 0x524def: the plain one, without the name's size
	const ITEMID ITID = g_itpMgr.GetITID(name);
	CITP* const itp = g_itpMgr.GetITP(ITID);
	if (itp == NULL)
		return true;
	CARItemPtr itemPtr = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, 1);
	IVItEquipItem* const equipItem = dynamic_cast<IVItEquipItem*>(itemPtr.get());
	if (equipItem == NULL)
		return true;
	equipItem->SetID(ITID);
	equipItem->SetCount(1);
	equipItem->m_isIdentified = true;
	if (itp->IsRefinable() == 1)
		equipItem->m_refiningLevel = (unsigned char)level;
	equipItem->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	IVItItem* const item = in_pc->m_pcitemInventoryMgr.Add(itemPtr, 0, 0, 1, 0);
	if (item == NULL)
		return true;
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL && itemLogDB->SetItemLog(ITEMLOG_GM_CREATEITEM, in_pc, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	return true;
}

// 0x50cb33: "setopt,NAME,OPTION,VALUE,OPTION,VALUE..." makes an equipment item with up to five random options. Without
// an item of the name the command counts as not taken.
bool GM_SetItemOption(CPC* in_pc, const char* in_pCmd)
{
	char cmd[MAX_PATH] = { 0 };
	memcpy_s(cmd, sizeof(cmd), in_pCmd, strlen(in_pCmd));
	if (strstr(cmd, "setopt") == NULL)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
		return true;
	static ITEM_RANDOM_OPTION option[MAX_ITEM_RANDOM_OPTION];
	SecureZeroMemory(option, sizeof(option));
	char* token = strtok(cmd + 7, ",");
	if (token == NULL)
		return false;
	const ITEMID ITID = g_itpMgr.GetITID(token);
	if (ITID == 0)
		return false;
	CARItemPtr itemPtr = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, 1);
	if (itemPtr.get() == NULL)
		return false;
	itemPtr->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	itemPtr->m_isIdentified = true;
	IVItItem* const item = in_pc->m_pcitemInventoryMgr.Add(itemPtr, 0, 0, 0, 0);
	if (item == NULL)
		return false;
	if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
	{
		in_pc->m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
		return true;
	}
	for (int i = 0; i < MAX_ITEM_RANDOM_OPTION; ++i)
	{
		token = strtok(NULL, ",");
		if (token == NULL)
			break;
		option[i].index = (short)atoi(token);
		token = strtok(NULL, ",");
		if (token == NULL)
			break;
		option[i].value = (short)atoi(token);
	}
	item->SetRandomOption(option);
	in_pc->m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
	return true;
}

// 0x522e47: "packageitemtest ID COUNT [1]" opens a package or a summon item's box COUNT times; 1: the result to the
// log database
bool GM_PackageItemTest(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "packageitemtest", 15) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
		return true;
	int ITID = 0;
	int count = 0;
	int isToDB = 0;
	_snscanf_s(in_pCmd, strlen(in_pCmd), "packageitemtest %d %d %d", &ITID, &count, &isToDB);
	CVarLenPacketPtr<PACKET_ZC_WHISPER_SERVER, 100> packet;
	packet->PacketType = HEADER_ZC_WHISPER;
	strcpy(packet->Sender, "SERVER");
	packet.add((unsigned char*)in_pCmd, strlen(in_pCmd) + 1);
	packet->PacketLength = packet.size();
	in_pc->Send((unsigned short)packet->PacketLength, packet);
	if (g_summonItemTable.IsExistKey(ITID))
		in_pc->TestUnpackSummonItem(ITID, count, isToDB > 0);
	else
		in_pc->TestUnpackPackage(ITID, count, isToDB > 0);
	return true;
}

// 0x511a87: "homun,fullness,N"
bool GM_Homun(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "homun", 5) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
		return true;
	const char* cmd = strchr(in_pCmd, ',');
	if (cmd == NULL)
		return true;
	if (strncmp(cmd, ",fullness", 9) == 0)
	{
		CNpcHomun* const homun = in_pc->m_pcBattle.GetMyHomun();
		if (homun == NULL)
			return true;
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		char text[100] = { 0 };
		_snprintf_s(text, sizeof(text), _TRUNCATE, "%s", ++cmd);
		const int fullness = atoi(text);
		CCharacterMgr::GetObj()->SendMsg(NULL, homun, CM_MODIFY_FULLNESS, fullness, 0, 0, 0);
	}
	return true;
}

// 0x50c389 and 0x50c3a9: commands that this build has no code for; the second still asks for the account
bool GM_Reserved0(CPC* in_pc, const std::string in_Cmd)
{
	return false;
}

bool GM_Reserved3(CPC* in_pc, const std::string in_Cmd)
{
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 25) == false)
		return false;
	return false;
}

bool GM_Reserved1(CPC* in_pc, const char* in_pCmd)
{
	return false;
}

bool GM_Reserved2(CPC* in_pc, const char* in_pCmd)
{
	return false;
}

// 0x5240da: taken, without an effect
bool GM_ZennyFlowLog(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "zennyflowlog", 12) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 26) == false)
		return true;
	return true;
}
}

// 0x522f92: "pet,evolution,EGG" (with the recipe's materials from the body), "pet,getegg,NAME", "pet,relationship,N" and
// "pet,fullness,N"
// OFFSET: 0x00522F92
// FUNCTION: fn_06173
bool CPCPacketHandler::GM_Pet(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "pet", 3) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
		return true;
	const char* cmd = strchr(in_pCmd, ',');
	if (cmd == NULL)
		return true;
	if (strncmp(cmd, ",evolution", 10) == 0)
	{
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		char name[24] = { 0 };
		_snprintf_s(name, sizeof(name), _TRUNCATE, "%s", cmd + 1);
		const int evolutionEgg = g_itpMgr.GetITID(name);
		CNpcPet* const pet = in_pc->GetMyPetObject();
		if (pet == NULL)
			return true;
		const int petEgg = g_petDefaultValue.GetPetEgg(pet->m_characterInfo.job);
		const std::pair<bool, std::vector<CPetEvolutionMgr::MATERIAL> > recipe = CPetEvolutionMgr::GetObj()->GetRecipe(petEgg, evolutionEgg);
		std::vector<PETEVOLUTION_ITEM> list;
		for (std::vector<CPetEvolutionMgr::MATERIAL>::const_iterator iter = recipe.second.begin(); iter != recipe.second.end(); ++iter)
		{
			const int ITID = iter->ITID;
			const int count = iter->count;
			IVItItem* const item = in_pc->m_pcitemInventoryMgr.SearchItemByID(0, ITID);
			if (item == NULL)
				return true;
			list.push_back(PETEVOLUTION_ITEM(item->GetIndex(), count));
		}
		EvolvePet(in_pc, evolutionEgg, list);
	}
	else if (strncmp(cmd, ",getegg", 7) == 0)
	{
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		char text[100] = { 0 };
		_snprintf_s(text, sizeof(text), _TRUNCATE, "%s", cmd + 1);
		const int job = g_monParameter.GetJobID(text);
		if (job > 0)
			in_pc->GetPetEgg(job);
	}
	else if (strncmp(cmd, ",relationship", 13) == 0)
	{
		CNpcPet* const pet = in_pc->GetMyPetObject();
		if (pet == NULL)
			return true;
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		char text[100] = { 0 };
		_snprintf_s(text, sizeof(text), _TRUNCATE, "%s", ++cmd);
		pet->ModifyRelationship(atoi(text) < 0 ? 0 : atoi(text));
	}
	else if (strncmp(cmd, ",fullness", 9) == 0)
	{
		CNpcPet* const pet = in_pc->GetMyPetObject();
		if (pet == NULL)
			return true;
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		char text[100] = { 0 };
		_snprintf_s(text, sizeof(text), _TRUNCATE, "%s", ++cmd);
		pet->ModifyFullness(atoi(text));
	}
	return true;
}

// 0x523f9a: eight commands, then "servertime" and its Korean name
// OFFSET: 0x00523F9A
// FUNCTION: fn_06189
bool CPCPacketHandler::GM_Commands(CPC* in_pc, const char* in_pCmd)
{
	if (GM_RefineItem(in_pc, in_pCmd))
		return true;
	if (GM_Aspd(in_pc, in_pCmd))
		return true;
	if (GM_SetItemOption(in_pc, in_pCmd) == true)
		return true;
	if (GM_PackageItemTest(in_pc, in_pCmd) == true)
		return true;
	if (GM_ReSetAgitInvest(in_pc, in_pCmd) == true)
		return true;
	if (GM_Agit(in_pc, in_pCmd))
		return true;
	if (GM_Pet(in_pc, in_pCmd))
		return true;
	if (GM_Homun(in_pc, in_pCmd))
		return true;
	if (strcmp(in_pCmd, "\xbc\xad\xb9\xf6\xbd\xc3\xb0\xa3") != 0 && strcmp(in_pCmd, "servertime") != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 6) == true)
	{
		__time32_t now = _time32(NULL);
		const tm* const local = _localtime32(&now);
		in_pc->SendServerText(ThreadText("SERVER : %d-%02d-%02d %02d:%02d:%02d", local->tm_year + 1900, local->tm_mon + 1,
			local->tm_mday, local->tm_hour, local->tm_min, local->tm_sec));
	}
	return true;
}

// 0x50c500: "whereisboss", "money" and the commands about bosses and monsters
// OFFSET: 0x0050C500
// FUNCTION: fn_05867
bool CPCPacketHandler::GM_BossCommands(CPC* in_pc, const char* in_pCmd)
{
	if (strcmp(in_pCmd, "whereisboss") == 0)
	{
		if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 5) == false)
			return true;
		if (in_pc->m_mapRes == NULL)
			return true;
		static char buf[256];
		memset(buf, 0, sizeof(buf));
		CNPC* const boss = CCharacterMgr::GetObj()->FindBossInMap(in_pc->m_mapRes->GetID());
		if (boss == NULL)
			sprintf_s(buf, sizeof(buf), "No Boss In Map");
		else
		{
			int x, y;
			boss->GetParameterValue(VAR_CURXPOS, x);
			boss->GetParameterValue(VAR_CURYPOS, y);
			if (boss->m_currentState == DEAD_ST || boss->m_characterInfo.isValid == 0 || boss->GetParameterValue64(VAR_CURRENTSTATE) == 5)
				sprintf_s(buf, sizeof(buf), "%s [%d, %d], RegenTime[%.2d:%.2d]", boss->m_characterInfo.accountName, x, y,
					((CNpcMob*)boss)->m_bossInfo.regenSystemTime.wHour, ((CNpcMob*)boss)->m_bossInfo.regenSystemTime.wMinute);
			else
				sprintf_s(buf, sizeof(buf), "%s [%d, %d]", boss->m_characterInfo.accountName, x, y);
		}
		const int length = strlen(buf) + 1;
		PACKET_ZC_WHISPER_SERVER packet;
		memset(&packet, 0, sizeof(packet));
		packet.PacketType = HEADER_ZC_WHISPER;
		packet.PacketLength = (unsigned short)(length + sizeof(packet));
		strcpy(packet.Sender, "SERVERMSG");
		in_pc->Send(sizeof(packet), (const char*)&packet);
		in_pc->Send(length, buf);
		return true;
	}
	if (GM_RegenBoss(in_pc, in_pCmd))
		return true;
	if (GM_OneKillMonster(in_pc, in_pCmd))
		return true;
	if (GM_BossInfo(in_pc, in_pCmd))
		return true;
	if (GM_Reserved1(in_pc, in_pCmd))
		return true;
	if (GM_TryCaptureMonster(in_pc, in_pCmd))
		return true;
	if (GM_Reserved2(in_pc, in_pCmd))
		return true;
	if (strcmp(in_pCmd, "money") == 0)
	{
		if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4))
		{
			const int money = 0x7fffffff;
			in_pc->AddMoney(money);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				itemLogDB->SetMoneyLog(0xd, in_pc, in_pc, money, 0, 0, 0);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			return true;
		}
	}
	return false;
}

// 0x429e95, folded: this build has no code for it
// FOLDED: fn_01348
bool CPCPacketHandler::GM_Reserved(const char* in_pCmd)
{
	return false;
}

void CPCPacketHandler::OnItemCreate()
{
	PACKET_CZ_ITEM_CREATE packet;
	m_recvQueue->GetData(sizeof(PACKET_CZ_ITEM_CREATE), (char*)&packet);
	packet.itemName[23] = 0;
	OnItemCreateText((const char*)&packet);
}

// 0x511f43: 0x13f and its form of 100 characters, 0x9ce
// OFFSET: 0x00511F43
// FUNCTION: fn_05891
void CPCPacketHandler::OnItemCreateText(const char* in_pPacket)
{
	ItemCreate(in_pPacket + 2);
}

// OFFSET: 0x0051A0B8
// FUNCTION: fn_06052
void CPCPacketHandler::ItemCreate(const std::string in_itemName)
{
	if (GM_Commands(m_pc, in_itemName.c_str()) == true)
		return;
	if (GM_Reserved0(m_pc, in_itemName) == true)
		return;
	if (GM_Reserved3(m_pc, in_itemName) == true)
		return;
	if (GM_SecuritySolution(m_pc, in_itemName.c_str()) == true)
		return;
	if (GM_ZennyFlowLog(m_pc, in_itemName.c_str()) == true)
		return;
	if (GM_Reserved1(m_pc, in_itemName.c_str()) == true)
		return;
	if (GM_BossCommands(m_pc, in_itemName.c_str()) == true)
		return;
	if (GM_RandomCombineItem(m_pc, in_itemName.c_str()) == true)
		return;
	if (GM_Reserved(in_itemName.c_str()) == true)
		return;
	const ITEMID ITID = g_itpMgr.GetITID(in_itemName.c_str());
	if (ITID != 0)
	{
		if (g_zoneScript.CheckAccount(m_pc->GetAccountName(), m_pc->GetAccountID(), 4) == false)
			return;
		CITP* const itp = g_itpMgr.GetITP(ITID);
		if (itp != NULL)
		{
			if (itp->IsApparel() || itp->GetType() == TYPE_CASH_POINT_ITEM)
				CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_ADD_ITEM, ITID, 4, 1, 0);
			else
				CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_ADD_ITEM, ITID, 4, 20, 0);
		}
		CCreateLog::GetObj()->WriteFmt("PCPacketHandler.cpp", 0x458f, "Item Create ID:%d Item:%s", m_pc->m_characterInfo.accountID,
			in_itemName.c_str());
	}
	else
	{
		const int job = g_monParameter.GetJobID(in_itemName.c_str());
		if (job == -1)
			return;
		if (g_zoneScript.CheckAccount(m_pc->GetAccountName(), m_pc->GetAccountID(), 5) == false)
			return;
		const char* const monsterName = g_monParameter.GetMonsterName(job);
		if (monsterName == NULL)
			return;
		if (m_pc->m_mapRes == NULL)
			return;
		int x, y;
		m_pc->GetParameterValue(VAR_CURXPOS, x);
		m_pc->GetParameterValue(VAR_CURYPOS, y);
		m_pc->m_mapRes->GetRandomPos(x, y, 4, 8, m_pc->GetAccountID());
		m_pc->CallMonster(job, x, y, m_pc->m_characterInfo.mapName, monsterName, 0, 0, g_monParameter.GetMonsterType(job));
		CCreateLog::GetObj()->WriteFmt("PCPacketHandler.cpp", 0x45e2, "Summon Monster ID:%d Mon:%s", m_pc->GetAccountID(),
			in_itemName.c_str());
	}
}
