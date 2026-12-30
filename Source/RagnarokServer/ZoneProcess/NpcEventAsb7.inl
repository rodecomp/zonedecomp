// ASB7 only (AEGIS_ASB7): the bodies of the NPC script commands that ASB6 has not. Read from the ASB7 exe; the address
// is in front of each function. The function names are ours, made from the commands' names. Included at the end of
// NpcEvent.cpp.

// ASB7 0x72c78c
// OFFSET: 0x0072C78C
// FUNCTION: fn_20390
bool CNpcEvent::FuncChkMyClan(TokenData& out_ret)
{
	out_ret.Set(0);
	CPC* pc = dynamic_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE));
	if (pc == NULL)
		return true;
	out_ret.Set(pc->GetEffective(EFST_CLAN_INFO, 0));
	return true;
}

// ASB7 0x73051e: 0 when the player's guild, party or own dungeon of this name exists; 1 without a dungeon,
// 2 when it is not this one, 3 without a player
// OFFSET: 0x0073051E
// FUNCTION: fn_20543
bool CNpcEvent::FuncMDExist(const char* in_name, TokenData& out_ret)
{
	out_ret = 0;
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
	{
		out_ret = 3;
		return true;
	}
	int id = 0;
	pc->GetParameterValue(VAR_GROUPID, id);
	if (id == 0)
	{
		out_ret = 1;
		return true;
	}
	if (!CMemorialDungeonMgr::GetObj()->Exist(id, in_name))
		out_ret = 2;
	return true;
}

// ASB7 0x732bac: the monsters on the player's map
// OFFSET: 0x00732BAC
// FUNCTION: fn_20637
bool CNpcEvent::FuncShowMobHP()
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc != NULL && pc->m_mapRes != NULL)
		pc->m_mapRes->ShowMobHP();
	return true;
}

// ASB7 0x72e969: marries the player and the one with this name, when both are on the same map
// OFFSET: 0x0072E969
// FUNCTION: fn_20475
bool CNpcEvent::FuncGetMarried2(const char* in_name, TokenData& out_ret)
{
	out_ret = 0;
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	if (in_name == NULL)
		return true;
	CPC* other = CCharacterMgr::GetObj()->FindCharacter(in_name);
	if (other == NULL)
		return true;
	int map;
	int otherMap;
	pc->GetParameterValue(VAR_MAPID, map);
	other->GetParameterValue(VAR_MAPID, otherMap);
	if (map != otherMap)
		return true;
	pc->OnMakeCouple(other->GetCharacterID());
	out_ret = 1;
	return true;
}

// ASB7 0x72d65c: the days since the baby came, the first day is 1
// OFFSET: 0x0072D65C
// FUNCTION: fn_20442
bool CNpcEvent::FuncGetBabyDays(TokenData& out_ret)
{
	out_ret.Set(0);
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	if (pc->m_familyInfo.familyIndex == 0)
		return true;
	FILETIME start;
	FILETIME now;
	SYSTEMTIME local;
	SystemTimeToFileTime(&pc->m_familyInfo.babyTime, &start);
	GetLocalTime(&local);
	SystemTimeToFileTime(&local, &now);
	__int64 elapsed = (((__int64)now.dwHighDateTime << 32) + now.dwLowDateTime)
		- (((__int64)start.dwHighDateTime << 32) + start.dwLowDateTime);
	out_ret.Set((int)(elapsed / 864000000000i64) + 1);
	return true;
}

// ASB7 0x72ebe4: the player's own name when married, else the father's in the player's family
// OFFSET: 0x0072EBE4
// FUNCTION: fn_20481
bool CNpcEvent::FuncGetMyPar1(TokenData& out_ret)
{
	out_ret.Set("");
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	if (pc->m_marriageInfo.bMarried != 0)
		out_ret.Set(pc->m_characterInfo.characterName);
	else if (pc->m_familyInfo.familyIndex > 0)
	{
		if (strcmp(pc->m_familyInfo.fatherName, "") == 0)
			out_ret.Set(0);
		else
			out_ret.Set(pc->m_familyInfo.fatherName);
	}
	return true;
}

// ASB7 0x72ec5c: the partner's name when married, else the mother's in the player's family
// OFFSET: 0x0072EC5C
// FUNCTION: fn_20482
bool CNpcEvent::FuncGetMyPar2(TokenData& out_ret)
{
	out_ret.Set("");
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	if (pc->m_marriageInfo.bMarried != 0)
	{
		if (strcmp(pc->m_marriageInfo.partnerName, "") == 0)
			out_ret.Set(0);
		else
			out_ret.Set(pc->m_marriageInfo.partnerName);
	}
	else if (pc->m_familyInfo.familyIndex > 0)
	{
		if (strcmp(pc->m_familyInfo.motherName, "") == 0)
			out_ret.Set(0);
		else
			out_ret.Set(pc->m_familyInfo.motherName);
	}
	return true;
}

// ASB7 0x72eb3e
// OFFSET: 0x0072EB3E
// FUNCTION: fn_20479
bool CNpcEvent::FuncGetMyBaby(TokenData& out_ret)
{
	out_ret.Set("");
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	if (pc->m_familyInfo.familyIndex != 0)
	{
		if (strcmp(pc->m_familyInfo.babyName, "") == 0)
			out_ret.Set(0);
		else
			out_ret.Set(pc->m_familyInfo.babyName);
	}
	return true;
}

// ASB7 0x72bd46
// OFFSET: 0x0072BD46
// FUNCTION: fn_20362
bool CNpcEvent::FuncBabyIndependence(const bool in_isGift)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	pc->ReqBabyIndependence(in_isGift);
	return true;
}

// ASB7 0x72ecd4: items that carry the partner's name
// OFFSET: 0x0072ECD4
// FUNCTION: fn_20483
bool CNpcEvent::FuncGetNamedItem2(int in_ITID, int in_count)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	if (pc->m_marriageInfo.bMarried != 0 && pc->m_marriageInfo.partnerGID != 0)
		pc->m_pcitemInventoryMgr.CreateItemOfMyGID(in_ITID, in_count, pc->m_marriageInfo.partnerGID);
	return true;
}

// ASB7 0x72f0e9: the number of items that carry the partner's name
// OFFSET: 0x0072F0E9
// FUNCTION: fn_20493
bool CNpcEvent::FuncGetPartnerNamedItem(int in_ITID, TokenData& out_ret)
{
	out_ret.Set(0);
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	if (pc->m_marriageInfo.bMarried != 0 && pc->m_marriageInfo.partnerGID != 0)
		out_ret.Set(pc->m_pcitemInventoryMgr.GetCountItemOfMyGID(in_ITID, pc->m_marriageInfo.partnerGID));
	return true;
}

// ASB7 0x7323fb: 1 to 65535 for STR (0xd) to LUK (0x12), at least 1 for the two attack values (0xd2, 0xd3)
// OFFSET: 0x007323FB
// FUNCTION: fn_20613
bool CNpcEvent::FuncSetMonsterStat(const char* in_mobName, int in_stat, int in_value, TokenData& out_ret)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
	{
		CNPC* mob = npc->FindMyMob(in_mobName);
		if (mob != NULL)
		{
			switch (in_stat)
			{
			case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12:
				if (in_value < 1 || in_value > 0xffff)
				{
					out_ret = 0;
					return false;
				}
				break;
			case 0xd2: case 0xd3:
				if (in_value < 1)
				{
					out_ret = 0;
					return false;
				}
				break;
			}
			switch (in_stat)
			{
			case 0xd: mob->m_characterInfo.Str = in_value; break;
			case 0xe: mob->m_characterInfo.Agi = in_value; break;
			case 0xf: mob->m_characterInfo.Vit = in_value; break;
			case 0x10: mob->m_characterInfo.Int = in_value; break;
			case 0x11: mob->m_characterInfo.Dex = in_value; break;
			case 0x12: mob->m_characterInfo.Luk = in_value; break;
			case 0xd2: mob->m_characterInfo.atk1 = in_value; break;
			case 0xd3: mob->m_characterInfo.atk2 = in_value; break;
			default:
				out_ret = 0;
				return false;
			}
			out_ret = 1;
			mob->UpdateParameterValue(in_stat, 0);
		}
	}
	return true;
}

// ASB7 0x7315df: opens the refining window; not while the inventory is being made larger
// OFFSET: 0x007315DF
// FUNCTION: fn_20580
bool CNpcEvent::FuncRefiningUI()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	if (pc->GetOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) != 0 || pc->GetEffective(EFST_WS_WEAPONREFINE_OPERATOR, 0) != 0
		|| pc->GetEffective(EFST_GN_CHANGEMATERIAL_OPERATOR, 0) != 0)
	{
		pc->SendZCMsg(0xbd1);
		return true;
	}
	pc->SetEffective(EFST_OPEN_REFINING_UI, 9999, 1, 0, 0, 0);
	struct { short PacketType; } packet;
	packet.PacketType = 0xaa0;
	pc->Send(sizeof(packet), (char*)&packet);
	pc->m_openWindows |= CPC::OPENWINDOW_REFINING;
	return true;
}

// ASB7 0x72fac8
// OFFSET: 0x0072FAC8
// FUNCTION: fn_20526
bool CNpcEvent::FuncLivePlayerCount(TokenData& out_ret)
{
	out_ret.Set(0);
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->m_mapRes != NULL)
		out_ret.Set(npc->m_mapRes->GetLivePCCount());
	return true;
}

// ASB7 0x731394: gives the NPC a player's look
// OFFSET: 0x00731394
// FUNCTION: fn_20573
bool CNpcEvent::FuncPickToNpc(int in_job, int in_sex, int in_bodyPalette, int in_head, int in_headPalette, int in_accessory,
	int in_accessory2, int in_accessory3, int in_robe)
{
	CNpcEvt* npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return true;
	npc->m_characterInfo.job = (short)in_job;
	npc->m_characterInfo.sex = (unsigned char)in_sex;
	npc->m_characterInfo.head = (short)in_head;
	npc->m_characterInfo.accessory = in_accessory;
	npc->m_lookRobe = in_robe;
	npc->m_lookAccessory2 = in_accessory2;
	npc->m_lookAccessory3 = in_accessory3;
	npc->m_lookBodyPalette = in_bodyPalette;
	npc->m_lookHeadPalette = in_headPalette;
	return true;
}

// ASB7 0x72babc: the NPC shows the emblem of the guild that holds this castle
// OFFSET: 0x0072BABC
// FUNCTION: fn_20355
bool CNpcEvent::FuncAgitEmblemNpc(const char* in_mapName)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL || npc->m_mapRes == NULL)
		return false;
	char mapName[256] = { 0 };
	SetMapName(mapName , sizeof(mapName), in_mapName);
	int type;
	const int GDID = CAgitMapRes::GetProPertyByMapName(mapName, 8, type);
	npc->UpdateParameterValue(VAR_GDID, GDID);
	return true;
}

// ASB7 0x730ff6
// OFFSET: 0x00730FF6
// FUNCTION: fn_20559
bool CNpcEvent::FuncNpcSecondName(const char* in_name)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL || npc->m_mapRes == NULL)
		return false;
	npc->SetSecondName(in_name);
	return true;
}

// ASB7 0x730fc9
// OFFSET: 0x00730FC9
// FUNCTION: fn_20558
bool CNpcEvent::FuncNpcOverBMP(const char* in_number)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;
	npc->SetOverBMP(in_number);
	return true;
}

// ASB7 0x72c15b: callmonster with a BMP number
// OFFSET: 0x0072C15B
// FUNCTION: fn_20368
bool CNpcEvent::FuncCallMonsterBMP(const char* in_zone, int in_mobID, const char* in_name, const char* in_number, int in_x,
	int in_y, int in_xSize, int in_ySize, int in_count, bool in_tomb)
{
	int type = g_monParameter.GetMonsterType(in_mobID);
	if (type == -1)
		return false;
	PACKET_NZ_NEWNPC packet = {0};
	packet.NAID = 0;
	packet.xPos = (short)in_x;
	packet.yPos = (short)in_y;
	packet.xSize = (unsigned char)in_xSize;
	packet.ySize = (unsigned char)in_ySize;
	packet.force = true;
	packet.spriteType = (short)in_mobID;
	packet.direction = 0;
	packet.npcType = (unsigned char)type;
	packet.RegenMinTime = 1;
	packet.RegenMaxTime = 1;
	packet.RegenType = 0;
	SetMapName(packet.mapName , sizeof(packet.mapName), in_zone);
	memcpy_s(packet.NPCName, 0x18, in_name, 0x18);
	packet.NPCName[0x17] = 0;
	if (in_count == 0)
		in_count = 1;
	for (int i = 0; i < in_count; ++i)
	{
		CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&packet, m_npcId, 0);
		if (npc == NULL)
			continue;
		npc->m_TombInfo.bUse = in_tomb;
		npc->SetOverBMP(in_number);
	}
	return true;
}

// ASB7 0x73228a
// OFFSET: 0x0073228A
// FUNCTION: fn_20610
bool CNpcEvent::FuncSetMapStr(std::string in_key, std::string in_value)
{
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;
	CMapRes* const mapRes = npc->m_mapRes;
	if (mapRes == NULL)
		return false;
	mapRes->SetString(in_key, in_value);
	return true;
}

// ASB7 0x72e8c3
// OFFSET: 0x0072E8C3
// FUNCTION: fn_20474
bool CNpcEvent::FuncGetMapStr(std::string in_key, TokenData& out_ret)
{
	out_ret.Set("0");
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;
	CMapRes* const mapRes = npc->m_mapRes;
	if (mapRes == NULL)
		return false;
	out_ret.Set(mapRes->GetString(in_key).c_str());
	return true;
}

// ASB7 0x732a1c
// OFFSET: 0x00732A1C
// FUNCTION: fn_20633
bool CNpcEvent::FuncSetZoneStr(std::string in_key, std::string in_value)
{
	CZoneStrMgr::GetObj()->Set(in_key, in_value);
	return true;
}

// ASB7 0x72f22b
// OFFSET: 0x0072F22B
// FUNCTION: fn_20498
bool CNpcEvent::FuncGetZoneStr(std::string in_key, TokenData& out_ret)
{
	out_ret.Set("0");
	out_ret.Set(CZoneStrMgr::GetObj()->Get(in_key).c_str());
	return true;
}

// ASB7 0x731a95: slots 1 to 4
// OFFSET: 0x00731A95
// FUNCTION: fn_20591
bool CNpcEvent::FuncSeparateCard(int in_equipType, int in_slot)
{
	int location = 0;
	switch (in_equipType)
	{
	case 1: location = LOCATION_HEAD; break;
	case 2: location = LOCATION_BODY; break;
	case 3: location = LOCATION_LARM; break;
	case 4: location = LOCATION_RARM; break;
	case 5: location = LOCATION_ROBE; break;
	case 6: location = LOCATION_SHOES; break;
	case 7: location = LOCATION_ACCESSORY1; break;
	case 8: location = LOCATION_ACCESSORY2; break;
	case 10: location = LOCATION_HEAD2; break;
	case 11: location = LOCATION_HEAD3; break;
	case 20: location = LOCATION_COSTUME_HEAD2; break;
	case 21: location = LOCATION_COSTUME_HEAD3; break;
	case 22: location = LOCATION_COSTUME_HEAD; break;
	case 23: location = LOCATION_COSTUME_ROBE; break;
	case 30: location = LOCATION_ARMOR_SHADOW; break;
	case 31: location = LOCATION_WEAPON_SHADOW; break;
	case 32: location = LOCATION_SHIELD_SHADOW; break;
	case 33: location = LOCATION_SHOES_SHADOW; break;
	case 34: location = LOCATION_R_ACCESSORY_SHADOW; break;
	case 35: location = LOCATION_L_ACCESSORY_SHADOW; break;
	}
	if (in_slot < 1 || in_slot > 4 || location == 0)
		return false;
	IVItEquipItem* const item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	if (item == NULL)
		return true;
	const EQUIPSLOTINFO* const slot = &item->m_slotInfo;
	if (slot == NULL || slot->info[0] == 0xff || slot->info[0] == 0xfe || slot->info[in_slot - 1] == 0)
		return true;
	Wait(4, 5);
	CMsg msg;
	msg.SetMsgID(0x5c);
	msg.par1 = location;
	msg.par2 = (__int64)in_slot - 1;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, (unsigned long)this, 0);
	return true;
}

// ASB7 0x730985
// OFFSET: 0x00730985
// FUNCTION: fn_20550
bool CNpcEvent::FuncMergeCard(int in_equipType, int in_slot, int in_ITID)
{
	int location = 0;
	switch (in_equipType)
	{
	case 1: location = LOCATION_HEAD; break;
	case 2: location = LOCATION_BODY; break;
	case 3: location = LOCATION_LARM; break;
	case 4: location = LOCATION_RARM; break;
	case 5: location = LOCATION_ROBE; break;
	case 6: location = LOCATION_SHOES; break;
	case 7: location = LOCATION_ACCESSORY1; break;
	case 8: location = LOCATION_ACCESSORY2; break;
	case 10: location = LOCATION_HEAD2; break;
	case 11: location = LOCATION_HEAD3; break;
	case 20: location = LOCATION_COSTUME_HEAD2; break;
	case 21: location = LOCATION_COSTUME_HEAD3; break;
	case 22: location = LOCATION_COSTUME_HEAD; break;
	case 23: location = LOCATION_COSTUME_ROBE; break;
	case 30: location = LOCATION_ARMOR_SHADOW; break;
	case 31: location = LOCATION_WEAPON_SHADOW; break;
	case 32: location = LOCATION_SHIELD_SHADOW; break;
	case 33: location = LOCATION_SHOES_SHADOW; break;
	case 34: location = LOCATION_R_ACCESSORY_SHADOW; break;
	case 35: location = LOCATION_L_ACCESSORY_SHADOW; break;
	}
	const int slotIndex = in_slot - 1;
	if (slotIndex < 0 || slotIndex > 3 || location == 0)
		return false;
	IVItEquipItem* const item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	if (item == NULL)
		return true;
	const EQUIPSLOTINFO* const slot = &item->m_slotInfo;
	if (slot == NULL || slot->info[0] == 0xff || slot->info[0] == 0xfe || slot->info[slotIndex] != 0 || in_ITID == 0)
		return true;
	Wait(4, 5);
	CNpcEvt* npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
		npc->OnMergeCard(m_pcId, location, slotIndex, in_ITID, (int)this);
	return true;
}

// ASB7 0x72ca46: out_ret is CPCItemInventoryMgr::ConsumePackageItem's result
// OFFSET: 0x0072CA46
// FUNCTION: fn_20400
bool CNpcEvent::FuncConsumePackageItem(int in_ITID, TokenData& out_ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	CITP* itp = g_itpMgr.GetITP(in_ITID);
	if (itp == NULL)
		return false;
	out_ret = pc->m_pcitemInventoryMgr.ConsumePackageItem(in_ITID, itp->GetType(), m_pcId);
	return true;
}

// the messages of the shop commands to the NPC
// OFFSET: 0x007335BD
// FUNCTION: fn_20650
bool CNpcEvent::FuncTradeBuy(int in_number)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_OPEN_TRADE_BUY);
	msg.par1 = in_number;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	return true;
}

// OFFSET: 0x0073363B
// FUNCTION: fn_20652
bool CNpcEvent::FuncTradeSell()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_OPEN_TRADE_SELL);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	return true;
}

// OFFSET: 0x00730381
// FUNCTION: fn_20539
bool CNpcEvent::FuncMarket(int in_number)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_OPEN_MARKET);
	msg.par1 = in_number;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	return true;
}

// OFFSET: 0x0072C896
// FUNCTION: fn_20395
bool CNpcEvent::FuncClearTradeItem(int in_number)
{
	CMsg msg;
	msg.SetMsgID(0x5e);
	msg.par1 = in_number;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	return true;
}

// ASB7 0x7335f3
// OFFSET: 0x007335F3
// FUNCTION: fn_20651
bool CNpcEvent::FuncTradeItem(int in_number, int in_ITID)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_TRADERCMD);
	msg.par1 = 0;
	msg.par2 = in_number;
	msg.par3 = in_ITID;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	return true;
}

// ASB7 0x7303b7: a stock of "infinity" never ends
// OFFSET: 0x007303B7
// FUNCTION: fn_20540
bool CNpcEvent::FuncMarketItem(int in_number, int in_ITID, int in_price, TokenData& in_stock)
{
	int stock = 0;
	if (in_stock.IsStr() && strcmp(in_stock.GetStr(), "infinity") == 0)
		stock = -1;
	else if (in_stock.GetNum() != 0)
		stock = in_stock.GetNum();
	CNpcEvt* npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
		npc->AddMarketItem(in_number, in_ITID, in_price, stock);
	return true;
}

// ASB7 0x72d888
// OFFSET: 0x0072D888
// FUNCTION: fn_20447
bool CNpcEvent::FuncGetCntTradeItem(int in_number, TokenData& out_ret)
{
	CNpcEvt* npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
		out_ret = npc->GetTradeItemCount(in_number);
	return true;
}

// ASB7 0x731ccb
// OFFSET: 0x00731CCB
// FUNCTION: fn_20595
bool CNpcEvent::FuncSetCinematicNpc(bool in_isShown)
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
		npc->SetCinematic(in_isShown);
	return true;
}

// ASB7 0x732a97: shows or hides a cinematic NPC for this player
// OFFSET: 0x00732A97
// FUNCTION: fn_20634
bool CNpcEvent::FuncShowCinematicNpc(const char* in_npcName, bool in_isShown)
{
	CNpc* info = g_npcSvr.GetNpcFromName(in_npcName);
	if (info == NULL)
		return true;
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return true;
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(info->m_id, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
	{
		((CNpcEvt*)npc)->ShowCinematic(pc, in_isShown);
		if (in_isShown)
			pc->ShowNpc(info->m_id);
		else
			pc->HideNpc(info->m_id);
	}
	return true;
}

// ASB7 0x72b99c: the quest's notice stands over this NPC
// OFFSET: 0x0072B99C
// FUNCTION: fn_20352
bool CNpcEvent::FuncAddQuestIDCondition(int in_questID)
{
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;
	int mapID = 0;
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_MAPID, mapID);
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	return CQuestArlimiMgr::GetObj()->GetArlimiMap().AddArlimiMapFromNpc(in_questID, m_npcId, mapID, xPos, yPos);
}

// ASB7 0x72b95e
// OFFSET: 0x0072B95E
// FUNCTION: fn_20351
bool CNpcEvent::FuncAddQuestIDCondition2(int in_questID, const char* in_mapName, int in_xPos, int in_yPos)
{
	CMapRes* mapRes = g_mapResMgr.GetMapRes(in_mapName);
	if (mapRes == NULL)
		return false;
	return CQuestArlimiMgr::GetObj()->GetArlimiMap().AddArlimiMapFromNpc(in_questID, m_npcId, mapRes->m_mapID, in_xPos,
		in_yPos);
}

// ASB7 0x7325e3
// OFFSET: 0x007325E3
// FUNCTION: fn_20618
bool CNpcEvent::FuncSetQuestConditionBegin(int in_questID, int in_effectType, int in_minimapType)
{
	if (!g_questEventMgr.IsQuest(in_questID))
	{
		char buf[128] = { 0 };
		sprintf_s(buf, sizeof(buf), "Not Exist Quest %d", in_questID);
		MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
		return false;
	}
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
		npc->BeginQuestCondition(in_questID, (short)in_effectType, (unsigned char)in_minimapType);
	return true;
}

// ASB7 0x732694: the condition is ready; an NPC can have several for one quest, one that fits is enough
// OFFSET: 0x00732694
// FUNCTION: fn_20619
bool CNpcEvent::FuncSetQuestConditionEnd()
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL || npc->GetType() != NPC_EVT_TYPE)
		return false;
	return CQuestArlimiMgr::GetObj()->GetProviso().AddProviso(m_npcId, npc->m_questCondition);
}

// ASB7 0x7327ca
// OFFSET: 0x007327CA
// FUNCTION: fn_20623
bool CNpcEvent::FuncSetQuestConditionJob(int in_job)
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
		npc->m_questCondition.t_jobList.push_back(in_job);
	return true;
}

// ASB7 0x7328d8
// OFFSET: 0x007328D8
// FUNCTION: fn_20627
bool CNpcEvent::FuncSetQuestConditionSex(int in_sex)
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
		npc->m_questCondition.t_sex = in_sex;
	return true;
}

// ASB7 0x73284f
// OFFSET: 0x0073284F
// FUNCTION: fn_20625
bool CNpcEvent::FuncSetQuestConditionLevel(int in_low, int in_high)
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
	{
		npc->m_questCondition.t_hiLV = in_high;
		npc->m_questCondition.t_lowLV = in_low;
	}
	return true;
}

// ASB7 0x73280c
// OFFSET: 0x0073280C
// FUNCTION: fn_20624
bool CNpcEvent::FuncSetQuestConditionJobLevel(int in_low, int in_high)
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
	{
		npc->m_questCondition.t_job_minLv = in_low;
		npc->m_questCondition.t_job_maxLv = in_high;
	}
	return true;
}

// ASB7 0x732754: in_compare is a comparison as "=="
// OFFSET: 0x00732754
// FUNCTION: fn_20622
bool CNpcEvent::FuncSetQuestConditionItem(int in_ITID, unsigned short in_count, const char* in_compare,
	unsigned short in_refine)
{
	const std::pair<bool, unsigned char> cmp = ConvetStringCMP(in_compare);
	if (!cmp.first)
		return false;
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
		npc->m_questCondition.t_QuestItemList.push_back(
			CQuestProviso2::TPROVISO::tagItemInfo(in_ITID, in_count, in_refine, cmp.second));
	return true;
}

// ASB7 0x7326d9
// OFFSET: 0x007326D9
// FUNCTION: fn_20620
bool CNpcEvent::FuncSetQuestConditionHomunLevel(int in_low, int in_high)
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
	{
		npc->m_questCondition.t_homun_minLv = in_low;
		npc->m_questCondition.t_homun_maxLv = in_high;
	}
	return true;
}

// ASB7 0x73271c
// OFFSET: 0x0073271C
// FUNCTION: fn_20621
bool CNpcEvent::FuncSetQuestConditionHomunType(int in_evolution)
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
		npc->m_questCondition.t_homun_evolution = in_evolution;
	return true;
}

// ASB7 0x73288e: another quest and its state
// OFFSET: 0x0073288E
// FUNCTION: fn_20626
bool CNpcEvent::FuncSetQuestConditionQuest(unsigned long in_questID, unsigned char in_status)
{
	CNpcEvt* const npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL && npc->GetType() == NPC_EVT_TYPE)
	{
		CQuestProviso2::EXISTQIDINFO info;
		info.QuestID = in_questID;
		info.Status = in_status;
		npc->m_questCondition.t_ExsitQuestInfo.push_back(info);
	}
	return true;
}

// the script commands that take their arguments and do nothing in this build; the names are ours after the commands
// ASB7 0x731a1e
// FOLDED: fn_01996
bool CNpcEvent::FuncWarpColor(int, int, int)
{
	return true;
}

// FOLDED: fn_01970
bool CNpcEvent::FuncBarterMarketItem(int, int, int, int, int)
{
	return true;
}

// FOLDED: fn_00123
bool CNpcEvent::FuncBarterMarket(int)
{
	return true;
}

// OFFSET: 0x00731A1E
// FUNCTION: fn_20589
bool CNpcEvent::FuncScriptLog(int, int, std::string)
{
	return true;
}

// ASB7 0x72b8e6
// OFFSET: 0x0072B8E6
// FUNCTION: fn_20348
bool CNpcEvent::FuncAccountValueSync(std::string)
{
	return true;
}

// ASB7 0x72b896
// OFFSET: 0x0072B896
// FUNCTION: fn_20346
bool CNpcEvent::FuncAccountValueGet(std::string, TokenData&)
{
	return true;
}

// ASB7 0x72b8b8
// OFFSET: 0x0072B8B8
// FUNCTION: fn_20347
bool CNpcEvent::FuncAccountValueSet(std::string, std::string)
{
	return true;
}

// ASB7 0x72b896, one function with the commands below and FuncAccountValueGet
// FOLDED: fn_20346
bool CNpcEvent::FuncEmotionMe(std::string, int)
{
	return true;
}

// FOLDED: fn_20346
bool CNpcEvent::FuncShowEffectMe(std::string, int)
{
	return true;
}

// FOLDED: fn_20346
bool CNpcEvent::FuncClearEffect2PC(std::string, int)
{
	return true;
}

// FOLDED: fn_20346
bool CNpcEvent::FuncClearEffectNPC(std::string, int)
{
	return true;
}

// ASB7 0x72c258
// OFFSET: 0x0072C258
// FUNCTION: fn_20369
bool CNpcEvent::FuncCallMonsterSecondNameBMP(const char*, int, const char*, const char*, const char*, int, int, int, int,
	int, bool)
{
	return true;
}

// ASB7 0x7321ba: begins the mail that SendRoDex sends to the player
// OFFSET: 0x007321BA
// FUNCTION: fn_20608
bool CNpcEvent::FuncSetRoDex(const char* in_sender, const char* in_title, const char* in_body, __int64 in_zeny)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	pc->m_npcMail = RODEX_SYSTEM::CRoDexMgr::GetObj()->NewNpcMail(in_sender, in_title, in_body, in_zeny,
		pc->GetMapID());
	return true;
}

// ASB7 0x73220b: the target keeps the refining level but the item in the mail does not get it
// OFFSET: 0x0073220B
// FUNCTION: fn_20609
bool CNpcEvent::FuncAddItemInRoDex(int in_ITID, short in_count, int in_refLevel, int in_card1, int in_card2, int in_card3,
	int in_card4)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL || m_npc == NULL || in_ITID <= 0)
		return false;
	RODEX_SYSTEM::NpcMailDetail* const mail = pc->m_npcMail;
	const int slot[4] = { in_card1, in_card2, in_card3, in_card4 };
	RODEX_SYSTEM::CRoDexMgr::GetObj()->AddNpcMailItem(mail, in_ITID, in_count, slot, (char)in_refLevel);
	return true;
}

// ASB7 0x731a40
// OFFSET: 0x00731A40
// FUNCTION: fn_20590
bool CNpcEvent::FuncSendRoDex()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	if (m_npc != NULL)
	{
		RODEX_SYSTEM::NpcMailDetail* const mail = pc->m_npcMail;
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendNpcMail(mail, pc->GetCharacterID(), pc->m_characterInfo.characterName);
	}
	pc->m_npcMail = NULL;
	return true;
}

// the script commands that run outside an NPC (m_npcId == 0): event labels, NPC/monster definitions, the global variables
// OFFSET: 0x007342CB
// FUNCTION: fn_20673
bool CNpcEvent::GlobalFunc(int func, ParmQ& parm, TokenData& ret)  // 0x7342cb
{
	switch (func)
	{
	case 0xb4: return OnFUNC_WARP(parm);
	case 0xb5: return OnFUNC_TRADER(parm);
	case 0xb1: return OnFUNC_GUIDE(parm);
	case 0xb2: return OnFUNC_NPC(parm);
	case 0xb3: return OnFUNC_MOB(parm);
	case 0xb8: return OnFUNC_EFFECT(parm);
	case 0xb6: return OnFUNC_ARENAGUIDE(parm);
	case 0xb7: return OnFUNC_HIDDENWARP(parm);
	case 0xba:  // putmob
	{
		CHECK(10);
		bool b = false;
		if (parm.size() > 10 && parm[10].GetNum() > 0)
			b = true;
		return FuncPutMob(STR(0), parm[1], parm[2], parm[3], parm[4], parm[5], parm[6], parm[7], parm[8], parm[9], NULL, false, b);
	}
	case 0xa5: return FuncLabel(1, parm);  // OnInit:
	case 0xa6: return FuncLabel(2, parm);  // OnClick:
	case 0xa7: return FuncLabel(3, parm);  // OnTouch:
	case 0xa8: return FuncLabel(4, parm);  // OnMyMobDead:
	case 0xa9:  // OnTimer:
		CHECK(1);
		return FuncLabel(5, parm);
	case 0xaa:  // OnCommand:
		CHECK(1);
		return FuncLabel(6, parm);
	case 0xab: return FuncLabel(7, parm);  // OnStartArena:
	case 0xaf: return FuncLabel(8, parm);  // OnTouchNPC:
	case 0xb0: return FuncLabel(9, parm);  // OnTouch2:
	case 0xe0:  // cmdothernpc
		CHECK(2);
		g_npcSvr.m_cmdothernpcNames.insert(parm[0].str);
		return true;
	case 0x16c: return OnFUNC_CASHTRADER(parm);
	case 0x134:  // CreateGlobalStr
		CHECK(2);
		return FuncCreateGlobalStr(STR(0), STR(1));
	case 0x12e:  // CreateGlobalVar
		CHECK(2);
		return FuncCreateGlobalVar(STR(0), parm[1]);
	case 0x10b:  // putmob2
	{
		CHECK(11);
		bool b = false;
		if (parm.size() > 11 && parm[11].GetNum() > 0)
			b = true;
		return FuncPutMob(STR(0), parm[1], parm[2], parm[3], parm[4], parm[5], parm[6], parm[7], parm[8], parm[9], STR(10), false, b);
	}
	case 0x173:  // putboss
		return CScriptEventHandler::OnFunc(0x173, parm, ret);
	case 0x1ec: return OnFUNC_MD_HIDDENWARP(parm);
	case 0x1eb: return OnFUNC_MD_WARP(parm);
	case 0x1ea: return OnFUNC_MD_NPC(parm);
	case 0x1ed:  // MD_Putmob
		CHECK(10);
		return FuncMDungeon_PutMob(STR(0), parm[1], parm[2], parm[3], parm[4], parm[5], parm[6], parm[7], parm[8], parm[9], NULL);
	case 0x35f: return FuncLabel(0xf, parm);  // OnPlayerDead:
	case 0x342: return FuncLabel(0xe, parm);  // OnMyMobDead_NPC:
	case 0x2e3: return OnFUNC_MD_TRADER(parm);
	case 0x26b: return FuncLabel(0xd, parm);  // OnAgitInvest:
	case 0x23a:  // OnCampCommand2:
		CHECK(1);
		return FuncLabel(0xc, parm);
	case 0x213: return OnFUNC_KVM_NPC(parm);
	case 0x20f: return FuncLabel(0xb, parm);  // OnCampCommand:
	}
	return true;
}

namespace
{
// INLINED
inline int ToSmallLetter(unsigned char c)
{
	return c >= 'A' && c <= 'Z' ? (unsigned char)(c + 0x20) : c;
}
}

// OFFSET: 0x00734161
// FUNCTION: fn_20672
std::string GetMapFileName(std::string in_name)
{
	size_t pos = in_name.find_first_not_of(" ", 0);
	if (pos != std::string::npos)
		in_name = std::string(in_name, pos, std::string::npos);
	pos = in_name.find_last_not_of(" ", std::string::npos);
	if (pos != std::string::npos)
		in_name = std::string(in_name, 0, pos + 1);
	std::transform(in_name.begin(), in_name.end(), in_name.begin(), ToSmallLetter);
	return in_name + std::string(".gat");
}

// OFFSET: 0x00730CC4
// FUNCTION: fn_20555
unsigned long CNpcEvent::FuncNpc2(NpcSvrNpcInfo* info, bool)  // 0x730cc4
{
	const std::string mapName = GetMapFileName(info->zone);
	// an NPC that players can call is a template on every zone server
	if (GetLocalServerID() != CMapInfoMgr::GetObj()->GetServerID(mapName) && !CDynamicNpcMgr::GetObj()->IsDynamic(info->name))
	{
		m_curInitNpc = 0;
		return 1;
	}
	CStaticNPCAID aid(CStaticNPCAIDGenerator::GetObj()->Alloc());
	if (aid.m_aid == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 5056, "FuncNpc: npc over aid\n");
		return 0;
	}
	if (CDynamicNpcMgr::GetObj()->IsDynamic(info->name) == true)
		CDynamicNpcMgr::GetObj()->InsertInfo(info->name, aid.m_aid, *info);
	CNpc* npc = g_npcSvr.m_staticNpcMgr.Add(aid.m_aid);
	if (npc == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 5081, "FuncNpc: NpcMgr's add() failed. addr: hex[%x] dec[%d]\n",
			m_interpreter.GetCurPos(), m_interpreter.GetCurPos());
		return 0;
	}
	npc->SetInfo(aid.m_aid, info);
	npc->m_OnInit = true;
	m_curInitNpc = aid.m_aid;
	if (GetLocalServerID() == CMapInfoMgr::GetObj()->GetServerID(mapName))
	{
		if (AddNpc(aid.m_aid, mapName, info) == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 5099,
				"CNpcEvent::FuncNpc, Can't Not AddNpc, MapName[%s], NpcName[%s], Pos[%d, %d]", mapName.c_str(), info->name.c_str(),
				info->x, info->y);
			g_npcSvr.m_staticNpcMgr.Delete(aid.m_aid);
			m_curInitNpc = 0;
			return 1;
		}
	}
	const unsigned long id = aid.m_aid;
	aid.m_aid = 0;
	return id;
}

// OFFSET: 0x0072FB97
// FUNCTION: fn_20529
bool CNpcEvent::FuncMDungeon_Npc(NpcSvrNpcInfo* info, bool)  // 0x72fb97
{
	TokenData npcName;
	info->npcType = 1;
	FuncMDungeon_NpcName(info->name.c_str(), npcName);
	info->name = npcName.GetStr();
	TokenData mapName;
	FuncMDungeon_MapName(info->zone.c_str(), mapName);
	const char* zone = mapName.GetStr();
	info->zone = GetMapFileName(zone);
	CStaticNPCAID aid(CStaticNPCAIDGenerator::GetObj()->Alloc());
	if (aid.m_aid == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 0x2154, "Mdun - FuncNpc: npc over aid\n");
		return false;
	}
	if (GetLocalServerID() != CMapInfoMgr::GetObj()->GetServerID(info->zone))
	{
		m_curInitNpc = 0;
		return true;
	}
	CNpc* npc = g_npcSvr.m_staticNpcMgr.Add(aid.m_aid);
	if (npc == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 0x216c, "Mdun - FuncNpc: NpcMgr's add() failed. addr: hex[%x] dec[%d]\n",
			m_interpreter.GetCurPos(), m_interpreter.GetCurPos());
		return false;
	}
	npc->SetInfo(aid.m_aid, info);
	npc->m_OnInit = true;
	m_curInitNpc = aid.m_aid;
	if (AddNpc(aid.m_aid, info->zone, info) == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 0x217a,
			"MDun - CNpcEvent::FuncNpc, Can't Not AddNpc, MapName[%s], NpcName[%s], Pos[%d, %d]", info->zone.c_str(), info->name.c_str(),
			info->x, info->y);
		g_npcSvr.m_staticNpcMgr.Delete(aid.m_aid);
		m_curInitNpc = 0;
		return true;
	}
	aid.m_aid = 0;
	return true;
}

// OFFSET: 0x0072FE91
// FUNCTION: fn_20531
bool CNpcEvent::FuncMDungeon_PutMob(const char* zone, int x, int y, int width, int height, int count, int mobId,
	int regenMin, int regenMax, int regenType, char* name)  // 0x72fe91
{
	if (count <= 0)
		return false;
	if (width < 0)
		return false;
	if (height < 0)
		return false;
	const char* mobName = g_monParameter.GetMonsterName(mobId);
	if (mobName == NULL)
		return true;
	TokenData mapName;
	FuncMDungeon_MapName(zone, mapName);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = g_monParameter.GetMonsterType(mobId);
	info.sprite = mobId;
	info.x = x;
	info.y = y;
	info.direction = 0;
	info.w = width;
	info.h = height;
	info.zone = mapName.GetStr();
	info.regenMin = regenMin;
	info.regenMax = regenMax;
	info.regenType = regenType;
	info.name = name != NULL ? name : mobName;
	int dx = 0;
	int dy = 0;
	for (int i = 0; i < count; ++i)
	{
		if (width != 0 && height != 0)
		{
			dx = rand() % width;
			if (rand() % 2)
				dx = -dx;
			dy = rand() % height;
			if (rand() % 2)
				dy = -dy;
		}
		info.dx = dx;
		info.dy = dy;
		if (!FuncNpc(&info, false))
			return false;
	}
	return true;
}

// OFFSET: 0x00734AF9
// FUNCTION: fn_20677
bool CNpcEvent::OnFUNC_ARENAGUIDE(ParmQ& parm)  // 0x734af9
{
	CHECK(8);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 5;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = parm[2];
	info.x = parm[3];
	info.y = parm[4];
	info.direction = parm[5];
	info.w = parm[6];
	info.h = parm[7];
	return FuncNpc(&info, true);
}

// OFFSET: 0x00734C12
// FUNCTION: fn_20678
bool CNpcEvent::OnFUNC_CASHTRADER(ParmQ& parm)  // 0x734c12
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 0x24;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = parm[2];
	info.x = parm[3];
	info.y = parm[4];
	info.direction = parm[5];
	return FuncNpc(&info, true);
}

// OFFSET: 0x00734D05
// FUNCTION: fn_20679
bool CNpcEvent::OnFUNC_EFFECT(ParmQ& parm)  // 0x734d05: parameter 1 is not read
{
	CHECK(7);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 4;
	info.zone = STR(0);
	info.name = "\xC8\xBF\xB0\xFA";
	info.sprite = 0x68;
	info.x = parm[2];
	info.y = parm[3];
	info.direction = parm[4];
	info.w = parm[5];
	info.h = parm[6];
	return FuncNpc(&info, true);
}

// OFFSET: 0x00734E05
// FUNCTION: fn_20680
bool CNpcEvent::OnFUNC_WARP(ParmQ& parm)  // 0x734e05
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 0;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = 45;
	info.x = parm[2];
	info.y = parm[3];
	info.w = parm[4];
	info.h = parm[5];
	return FuncNpc(&info, true);
}

// OFFSET: 0x00734EFB
// FUNCTION: fn_20681
bool CNpcEvent::OnFUNC_GUIDE(ParmQ& parm)  // 0x734efb
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 1;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = parm[2];
	info.x = parm[3];
	info.y = parm[4];
	info.direction = parm[5];
	return FuncNpc(&info, true);
}

// OFFSET: 0x00734FEE
// FUNCTION: fn_20682
bool CNpcEvent::OnFUNC_HIDDENWARP(ParmQ& parm)  // 0x734fee
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 0x21;
	info.sprite = 0x8b;
	info.zone = STR(0);
	info.name = STR(1);
	info.x = parm[2];
	info.y = parm[3];
	info.w = parm[4];
	info.h = parm[5];
	return FuncNpc(&info, true);
}

// OFFSET: 0x007350E8
// FUNCTION: fn_20683
bool CNpcEvent::OnFUNC_KVM_NPC(ParmQ& parm)  // 0x7350e8
{
	CHECK(8);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 2;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = parm[2];
	info.x = parm[3];
	info.y = parm[4];
	info.direction = parm[5];
	info.w = parm[6];
	info.h = parm[7];
	return FuncKVMNpc(&info);
}

// OFFSET: 0x007351FF
// FUNCTION: fn_20684
bool CNpcEvent::OnFUNC_MD_HIDDENWARP(ParmQ& parm)  // 0x7351ff
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 0x21;
	info.sprite = 0x8b;
	info.zone = STR(0);
	info.name = STR(1);
	info.x = parm[2];
	info.y = parm[3];
	info.w = parm[4];
	info.h = parm[5];
	return FuncMDungeon_Npc(&info, true);
}

// OFFSET: 0x007352F9
// FUNCTION: fn_20685
bool CNpcEvent::OnFUNC_MD_NPC(ParmQ& parm)  // 0x7352f9
{
	CHECK(8);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 2;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = parm[2];
	info.x = parm[3];
	info.y = parm[4];
	info.direction = parm[5];
	info.w = parm[6];
	info.h = parm[7];
	return FuncMDungeon_Npc(&info, true);
}

// OFFSET: 0x00735412
// FUNCTION: fn_20686
bool CNpcEvent::OnFUNC_MD_TRADER(ParmQ& parm)  // 0x735412
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 3;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = parm[2];
	info.x = parm[3];
	info.y = parm[4];
	info.direction = parm[5];
	return FuncMDungeon_Npc(&info, true);
}

// OFFSET: 0x00735505
// FUNCTION: fn_20687
bool CNpcEvent::OnFUNC_MD_WARP(ParmQ& parm)  // 0x735505
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 0;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = 45;
	info.x = parm[2];
	info.y = parm[3];
	info.w = parm[4];
	info.h = parm[5];
	return FuncMDungeon_Npc(&info, true);
}

// OFFSET: 0x007355FB
// FUNCTION: fn_20688
bool CNpcEvent::OnFUNC_MOB(ParmQ& parm)  // 0x7355fb
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.name = STR(1);
	info.sprite = parm[0];
	info.type = parm[2];
	info.w = parm[3];
	info.h = parm[4];
	return FuncMob(parm[0], &info);
}

// OFFSET: 0x007356D3
// FUNCTION: fn_20689
bool CNpcEvent::OnFUNC_NPC(ParmQ& parm)  // 0x7356d3
{
	CHECK(8);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 2;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = parm[2];
	info.x = parm[3];
	info.y = parm[4];
	info.direction = parm[5];
	info.w = parm[6];
	info.h = parm[7];
	return FuncNpc(&info, true);
}

// OFFSET: 0x00735B35
// FUNCTION: fn_20699
bool CNpcEvent::OnFUNC_TRADER(ParmQ& parm)  // 0x735b35
{
	CHECK(6);
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = 3;
	info.zone = STR(0);
	info.name = STR(1);
	info.sprite = parm[2];
	info.x = parm[3];
	info.y = parm[4];
	info.direction = parm[5];
	return FuncNpc(&info, true);
}
