// OFFSET: 0x005052DD
// FUNCTION: fn_05736
int CPC::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3 , MSGpar::CVar par4)
{
	switch (msgID)
	{
	case CM_KILLED:
		if (par1 != 0)
		{
			CNpcMercenary* merc = m_pcBattle.GetMercenary();
			if (merc != NULL)
				g_characterMgr.SendMsg(this, (CCharacter*)merc, CM_KILLED, par1, 0, 0, MSGpar::CVar());
		}
		return 0;
	case CM_MERCE_TYPICALJOBINFO_CHANGED:
		m_pcBattle.Mercenary_TYPICALJOBINFO_CHANGED();
		return 0;
	case CM_MAPMOVE:
	{
		if (m_AsyncMonopolyProcessPtr.get() != NULL)  // ASB6 0x4b901c
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 2195,
				"AID:%d , REFUSE CM_MAPMOVE (nullptr != m_AsyncMonopolyProcessPtr.get())", GetAccountID());
			return 0;
		}
		if (m_isValid == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 0x89a, "[0000]****** AID=%d GID=%d",
				GetAccountID(), GetCharacterID());
			return 0;
		}
		if (GetEffective(EFST_NOACTION_WAIT, 0) != 0)  // EFST_NOACTION_WAIT
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 0x89e,
				"[0000]****** [EFST_NOACTION_WAIT] AID=%d GID=%d", GetAccountID(), GetCharacterID());
			return 0;
		}
		if (GetSectionList() == NULL)  // ASB6 0x4b90c6: it has already left its section
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 2214, "duplicate mapmove received AID=%d GID=%d",
				GetAccountID(), GetCharacterID());
			return 0;
		}
		if (GetEffective(EFST_MACRO_DETECTOR_ANSWER_WAITING, 0) != 0)  // EFST_MACRO_DETECTOR_ANSWER_WAITING
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 0x8ae, "[0000]****** [MACRO_DETECTOR] AID=%d GID=%d",
				GetAccountID(), GetCharacterID());
			return 0;
		}
		if (GetRoomID() != 0)
		{
			g_roomMgr.ExitRoom(GetRoomID(), m_characterInfo.characterName);
			SetRoomID(0);
		}
		DisableAllCommand();
		unsigned long partnerAID = GetEffective(EFST_MARIONETTE, 0);
		if (partnerAID != 0)
			g_characterMgr.SendMsg(0, partnerAID, CM_RESETEFFECTIVE, 0x79, 0, 0, MSGpar::CVar());
		else
			ResetEffective(EFST_MARIONETTE_MASTER, 0);
		if (GetEffective(EFST_SG_WARM, 0) != 0 || GetEffective(EFST_DAURA, 0) != 0)
		{
			g_characterMgr.SendMsg(0, this, CM_PLAYSKILL_CANCEL, 0, 0, 0, MSGpar::CVar());
			m_pcSkill.DestroyPlayingSkill();
		}
		ResetEffective(EFST_SIT, 0);
		ResetEffective(EFST_CAMOUFLAGE, 0);
		struct MapMoveInfo
		{
			unsigned long id;
			short xPos;
			short yPos;
			char mapName[16];
		};
		MapMoveInfo* info = (MapMoveInfo*)par1;
		if (!m_pcClientUpdater.MapMove(info->mapName, info->xPos, info->yPos, info->id, par2))
		{
			struct
			{
				short PacketType;
			} packet;
			packet.PacketType = HEADER_ZC_NPCACK_ENABLE;
			Send(sizeof(packet), (char*)&packet);
		}
		m_lockCounter -= m_lockCounter;
		ResetEffective(EFST_BLADESTOP, 0);
		ResetEffective(EFST_BASILICA, 0);
		ResetEffective(EFST_RUN, 0);
		ResetEffective(EFST_WUGDASH, 0);
		// ASB6 0x4b92a9-0x4b945a: every open item window ends as if the player had cancelled it
		// (these three with "not cancelled" and an empty list, so the attempt itself still runs: +0x355, +0x3f0, +0x431)
		if (GetEffective(EFST_GN_CHANGEMATERIAL_OPERATOR, 0) != 0)
			GN_CHANGEMATERIAL_operation(false, std::vector<std::pair<int, int> >());
		if (GetEffective(EFST_GN_MIX_COOKING_OPERATOR, 0) != 0)
			GN_MIX_COOKING_operation(0xffff);
		if (GetEffective(EFST_GN_MAKEBOMB_OPERATOR, 0) != 0)
			GN_MAKEBOMB_operation(0xffff);
		if (GetEffective(EFST_GN_S_PHARMACY_OPERATOR, 0) != 0)
			GN_S_PHARMACY_operation(0xffff);
		if (GetEffective(EFST_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR, 0) != 0)
			SO_EL_ANALYSIS_DISASSEMBLY(false, std::vector<std::pair<int, int> >());
		if (GetEffective(EFST_SO_EL_ANALYSIS_COMBINATION_OPERATOR, 0) != 0)
			SO_EL_ANALYSIS_COMBINATION(false, std::vector<std::pair<int, int> >());
		if (GetEffective(EFST_NC_MAGICDECOY_OPERATOR, 0) != 0)
			NC_MAGICDECOY_operate(0);
		if (GetEffective(EFST_GC_POISONINGWEAPON_OPERATOR, 0) != 0)
			GC_POISONINGWEAPONoperation(0);
		if (GetEffective(EFST_WS_WEAPONREFINE_OPERATOR, 0) != 0)
			ReqWeaponRefine(-1);
		if (GetEffective(EFST_BS_REPAIRWEAPON_OPERATOR, 0) != 0)
		{
			REPAIRITEM_INFO repair = { -1 };
			ReqItemRepair(repair);
		}
		m_isTraderOpen = 0;
		ResetEffective(EFST_OPEN_NPC_MARKET, 0);
		if (g_castleMapMoveCheck == 1 && CMapInfoMgr::GetObj()->IsSiege(std::string(info->mapName)) == true)
		{
#pragma pack(push, 1)
			struct
			{
				short PacketType;
				unsigned long AID;
			} packet;
#pragma pack(pop)
			packet.PacketType = HEADER_ZH_CASTLE_MAP_MOVE;
			packet.AID = m_characterInfo.accountID;
			C2CharacterServerClient::GetObj()->Send(6, (char*)&packet);
		}
		return 0;
	}
	case CM_REFUSE_ENTER:
	{
		int header = 0x74;
		Send(2, (char*)&header);
		return 0;
	}
	case CM_NOTIFY_BAN:
		m_pcClientUpdater.NotifyBan(par1, par2);
		return 0;
	case CM_WARP_BETWEENSERVER:
		OnCM_WARP_BETWEENSERVER();
		return 0;
	case CM_RESTART_HSERVER:
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned char type;
		} packet;
#pragma pack(pop)
		packet.PacketType = HEADER_ZC_RESTART_ACK;
		packet.type = 1;
		Send(3, (char*)&packet);
		return 0;
	}
	case CM_DIALOG:
		m_pcClientUpdater.OnDialog(par1, par2, par3);
		return 0;
	case CM_DIALOG2:
		m_pcClientUpdater.OnDialog2(sender != NULL ? sender->GetAccountID() : 0, par1, par2, par3);
		return 0;
	case CM_WAIT_DIALOG:
		m_pcClientUpdater.OnWaitDialog(par1);
		return 0;
	case CM_WAIT_DIALOG2:
		m_pcClientUpdater.OnWaitDialog2(par1, par2);
		return 0;
	case CM_CLEAR_DIALOG:
		m_pcClientUpdater.OnClearDialog(par1);
		return 0;
	case CM_CLOSE_DIALOG:
		m_pcClientUpdater.OnCloseDialog(par1);
		return 0;
	case CM_NAVIGATION_ACTIVE:
		m_pcClientUpdater.OnNavigationActive((__int64)par1, par2, par3);
		return 0;
	case CM_MENU_LIST:
		m_pcClientUpdater.OnMenuList(par1, par2, par3);
		return 0;
	case CM_EXCHANGE_ITEM:
		m_pcitemInventoryMgr.OnExchangeItem(par1);
		return 0;
	case CM_CHECKPOINT:
		OnCheckPoint(par1);
		return 0;
	case CM_SET_ITEM:
		m_pcitemInventoryMgr.OnSetBodyItem(par1, par2, par3);
		return 0;
	case CM_USER_COUNT:
		m_pcClientUpdater.OnUserCount(par1);
		return 0;
	case CM_SEND_PACKET:
		Send(par1, (char*)par2);
		return 0;
	case CM_CHAT:
		m_pcClientUpdater.OnChat(sender, par1, (char*)par2);
		return 0;
	case CM_DESTROY_ROOM:
		if (GetRoomID() != par1)
			Send(par2, (char*)par3);
		return 0;
	case CM_MULTICAST_DESTROY_ROOM:
		MulticastDestroyRoom();
		return 0;
	case CM_ROOM_NEWENTRY:
		RoomNewEntry(par1);
		return 0;
	case CM_MULTICAST_ROOM_NEWENTRY:
		MulticastRoomNewEntry(par1);
		return 0;
	case CM_SET_ROOMID:
		SetRoomID(par1);
		return 0;
	case CM_EXCHANGE_ITEM_CANCEL:
	{
		m_exchangeItemInfo.AID = 0;
		m_exchangeItemInfo.isPermited = 0;
		m_exchangeItemInfo.isConcluded = 0;
		m_pcitemInventoryMgr.CancelExchangeItem();
		struct
		{
			short PacketType;
		} packet;
		packet.PacketType = HEADER_ZC_CANCEL_EXCHANGE_ITEM;
		Send(sizeof(packet), (char*)&packet);
		return 0;
	}
	case CM_EXEC_EXCHANGE_ITEM:
		OnExecExchangeItem(par1, ((__int64)par2 << 32) + (__int64)par3);  // the exchange's number, 0x5059d2
		return 0;
	case CM_NOTIFY_STOREDITEM:
		if (g_storePasswordCheck == 0)
		{
			m_store.SetTakeOnly(false);  // 0x505a01
			AsyncLoadStore(false, m_pcitemInventoryMgr.m_storeItem.GetStoreNumber(), GetStoreName());
		}
		else
			OnCM_NOTIFY_STOREDITEM();
		return 0;
	case CM_ADD_MEMBER_TO_GROUP:
		OnCM_ADD_MEMBER_TO_GROUP(par1, par2);
		return 0;
	case 43:  // not known: the program calls a function that does nothing
		OnUnknownMsg43(par1, (__int64)par2);
		return 0;
	case CM_DELETE_MEMBER_FROM_GROUP:
		OnDeleteMemberFromGroup(par1, par2);
		return 0;
	case CM_ACK_MAKE_GROUP:
		OnAckMakeGroup(par1, par2);
		return 0;
	case CM_GROUP_LIST:
		OnGroupList(par1, par2, par3);
		return 0;
	case 47:  // not known, an empty function, too
		OnUnknownMsg47(par1, par2, par3);
		return 0;
	case CM_GROUPINFO_CHANGE:
		OnGroupInfoChange(par1);
		return 0;
	case CM_ACK_REQ_JOIN_GROUP:
		OnAckReqJoinGroup(par1, par2);
		return 0;
	case CM_REQ_JOIN_GROUP:
		OnReqJoinGroup(par1, par2);
		return 0;
	case CM_NOTIFY_POSITION_PARTY:
		OnNotifyPositionParty(sender, par1, par2, par3);
		return 0;
	case CM_NOTIFY_POSITION_GUILD:
		OnNotifyPositionGuild(sender, par1, par2, par3);
		return 0;
	case CM_NOTIFY_HP_PARTY:
		OnCM_NOTIFY_HP_PARTY(sender, par1, par2, par3);
		return 0;
	case CM_GRID_UPDATE:
		OnGRIDUpdate(par1, par2);
		return 0;
	case CM_CHAT_PARTY:
		OnChatParty(par1, par2, par3);
		return 0;
	case CM_SAVE_ITEM:
		AsyncSaveBodyItem();
		return 0;
	case CM_ADD_EXP:
		OnAddExp(sender, par1, par2);
		return 0;
	case CM_SHARE_EXP:
		OnShareExp(sender, par1);
		return 0;
	case CM_ADD_VIRTUE:
		OnAddVirtue(par1);
		return 0;
	case CM_ADD_PARTYEXP:
		OnAddPartyExp(par1, par2, par3);
		return 0;
	case CM_ADD_JOBEXP:
		OnAddJobExp(sender, par1, par2, par3);
		return 0;
	case CM_SHARE_JOBEXP:
		OnShareJobExp(sender, par1);
		return 0;
	case CM_ADD_PARTYJOBEXP:
		OnAddPartyJOBExp(par1, par2, par3);
		return 0;
	case CM_ADDSKILL:
		OnAddSkill(par1);
		return 0;
	case CM_SKILL_LEVELUP:
		OnSkillLevelUp(par1);
		return 0;
	case CM_HP_PLUS:
		OnHPPlus(par1, par2, par3);
		return 0;
	case CM_ATTACKSKILL_TOCHARACTER:
		m_pcBattle.ActSkillToChar_ATK(par1, par2, par3);
		return 0;
	case CM_OPERATIONSKILL_TOCHARACTER:
		m_pcBattle.OPSkillToCharacter(par1, par2, par3);
		return 0;
	case CM_SPATTACKSKILL_TOCHARACTER:
		if (m_mapRes == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 0xa5e, "MapRes == NULL, %s, SKILL(%d)",
				m_characterInfo.characterName, par1);
			return 0;
		}
		ActSkillToChar_SpATK(par1, par2, par3);
		return 0;
	case CM_OPERATIONSKILL_TOSELF:
		m_pcBattle.OPSkillToSelf(par1, par2, par3);
		return 0;
	case CM_OPERSKILL_TO_GUILD:
		OPSkillToGuild(par1, par2, par3);
		return 0;
	case CM_OPERSKILL_TO_RANGEGUILD:
		OPSkillToRangeGuild(par1, par2, par3);
		return 0;
	case CM_OPERSKILL_TO_GUILD2:  // 0x505c45
		OPSkillToGuild2(par1, par2, par3, par4);
		return 0;
	case CM_SP_PLUS:
		OnSPPlus(par1, par2, par3);
		return 0;
	case CM_TOUCHED_SKILLOBJECT:
		OnTouchedSkillObject(par1, par2, par3);
		return 0;
	case CM_HEAL_HP:
		OnHealHP(par1);
		return 0;
	case CM_SKILL_GROUNDTYPE:
		OnGroundSkill(par1, par2, par3);
		return 0;
	case CM_AGI_CHANGE:
		OnChangeAGI(par1, par2, par3);
		return 0;
	case CM_DEX_CHANGE:
		OnChangeDEX(par1, par2, par3);
		return 0;
	case CM_INT_CHANGE:
		OnChangeINT(par1, par2, par3);
		return 0;
	case CM_LUK_CHANGE:
		OnChangeLUK(par1, par2, par3);
		return 0;
	case CM_STR_CHANGE:
		OnChangeSTR(par1, par2, par3);
		return 0;
	case CM_VIT_CHANGE:
		OnChangeVIT(par1, par2, par3);
		return 0;
	case CM_TELEPORT_CHARACTER:
		OnTeleportCharacter(par1, par2, par3);
		return 0;
	case CM_WARP_CHARACTER:
		OnWarpCharacter(par1, par2, par3);
		return 0;
	case CM_WARPPOSITION_REMEMBER:
		OnWarpPositionRemember(par1, par2, par3);
		return 0;
	case CM_BLESSING_FROM_ACOLYTE:
		OnBlessingFromAcolyte(sender, par1, par2, par3);
		return 0;
	case CM_CURE_FROM_ACOLYTE:
		OnCureFromAcolyte();
		return 0;
	case CM_SKILL_OWL:
		m_characterInfo.ArcherDex = (short)par3;
		m_pcClientUpdater.NotifyStatusParameter(0x11, GetDefaultDexValue(), GetDexPlusValue());
		return 0;
	case CM_SKILL_VULTURE:
		OnPlusAttRangeOnVulture(par1, par2, par3);
		return 0;
	case CM_SKILL_INCCARRY:
		OnIncCarry(par3);
		return 0;
	case CM_SKILL_SG_KNOWLEDGE:
		if (par3 > 0)
			OnIncCarry2(par1, par2, par3);
		else
			OnIncCarry(0);
		return 0;
	case CM_SKILL_SG_DEVIL:
		if (par3 > 0)
			OnSgDevil(par1, par2, par3);
		return 0;
	case CM_SKILL_SG_FRIEND:
		if (par3 > 0)
			OnSgFriend(par1, par2, par3);
		return 0;
	case CM_SKILL_VENDING:
		OnVending(par1, par2, par3);
		return 0;
	case CM_SKILL_BUYING_STORE:
		OnBuyingStore(par1, par2, par3, par4);
		return 0;
	case CM_NOTIFY_ITEMINFO_INBUYUNG_STORE:
		OnNotifyItemInfoInBuyingStore(par1);
		return 0;
	case CM_OPEN_SEARCH_STORE_INFO:
		OpenSearchStoreInfo(par1, par2);
		return 0;
	case CM_NOTIFY_INFOTOSECTION:
		NotifyInfoToSection();
		return 0;
	case CM_NOTIFY_ITEMINFO_INMCSTORE:
		OnNotifyItemInfoInMCStore(par1);
		return 0;
	case CM_MOVE_STOP:
		OnMoveStop(par1, par2, par3, false);
		return 0;
	case CM_MOVE_STOP_FORCE:
		OnMoveStop(par1, par2, par3, true);
		return 0;
	case CM_USE_SKILL:
		if (m_mapRes != NULL && m_mapRes->IsItPossible(0xc))  // ASB7 0x505e2b
			return 0;
		OnUseSkill(par1, par2, par3, 0, 0);
		m_magicTargetAID = 0;
		m_pcBattle.OnDoubleCasting(par1, par2, par3, 0);
		return 0;
	case CM_ADD_ITEM:
		OnAddItem(par1, par2, par3);
		return 0;
	case CM_ADD_RESERVED_EMPELIUM_ITEM:
		OnAddReservedEmpeliumItem();
		return 0;
	case CM_DLG_WRITE:
		OnDlgWrite(par1);
		return 0;
	case CM_DLG_WRITE_STR:
		OnOpenDialogWriteStr(par1);
		return 0;
	case CM_NUDE:
		m_pcitemInventoryMgr.TakeOffAllEquip();
		CheckWeaponState();
		return 0;
	case CM_HEAL_BYPERCENT:
		OnHealByPercent(par1, par2);
		return 0;
	case CM_NZ_COMPASS:
		OnCompass(par1, par2, par3);
		return 0;
	case CM_SHOW_IMAGE:
		OnShowImage(par1, par2);
		return 0;
	case CM_CHANGEPALETTE:
		OnChangePalette(par1, par2);
		return 0;
	case CM_RESURRECTION:
		OnResurrection(par1, par2);
		if (m_pathInfo.m_moveInfo.state == 1)  // 0x505f2a: alive again; the one who did it gets the achievements
		{
			CCharacter* helper = sender;
			if (sender->GetType() == SKILL_TYPE)  // a skill on the ground: its creator
				helper = CCharacterMgr::GetObj()->FindCharacter(((CSkill*)sender)->GetCreatorAID(), 0);
			else if (sender->GetType() != PC_TYPE)
				return 0;
			if (helper == NULL)
				return 0;
			CAchievementMgr::GetObj()->Update(static_cast<CPC*>(helper)->m_achievementMgr, ACHEVENT_RESURRECTION, 1);
			if (IsMyPartyMember(helper->GetAccountID()))
				CAchievementMgr::GetObj()->Update(static_cast<CPC*>(helper)->m_achievementMgr, ACHEVENT_RESURRECTION_PARTY, 1);
			else if (IsMyGuildMember(helper, 0))
				CAchievementMgr::GetObj()->Update(static_cast<CPC*>(helper)->m_achievementMgr, ACHEVENT_RESURRECTION_GUILD, 1);
			else
				CAchievementMgr::GetObj()->Update(static_cast<CPC*>(helper)->m_achievementMgr, ACHEVENT_RESURRECTION_IRRELEVANT, 1);
		}
		return 0;
	case CM_PUSH_SKILLOBJECT:
	{
		PosInfo myPos;
		myPos.x = m_pathInfo.m_moveInfo.xPos;
		myPos.y = m_pathInfo.m_moveInfo.yPos;
		PosInfo senderPos;
		sender->GetParameterValue(VAR_CURXPOS, senderPos.x);  // VAR_CURXPOS
		sender->GetParameterValue(VAR_CURYPOS, senderPos.y);  // VAR_CURYPOS
		GetPushedPosition(myPos, senderPos, par1, myPos);
		g_characterMgr.SendMsg(this, sender, CM_KNOCKBACK, myPos.x, myPos.y, 1, MSGpar::CVar());
		return 0;
	}
	case CM_SETEFFECTIVE:
		SetEffective(par1, par2, par3, 0, 0, 0);
		return 0;
	case CM_RESETEFFECTIVE:
		ResetEffective(par1, 0);
		return 0;
	case CM_SETINVINCIBLE:
		SetInvincibleTimeInfo(par1, par2);
		return 0;
	case CM_NOTIFY_MANNER_POINT_GIVEN:
		OnNotifyMannerPointGiven(sender, par1, par2);
		return 0;
	case CM_SKILL_ITEMIDENTIFY:
		OnItemIdentifySkill(par1, par2, par3);
		return 0;
	case CM_SKILL_ADDIMITATION3rd:
		m_pcSkill.AddSkillImitation3rd((unsigned short)par1, par2, (unsigned short)par3);
		return 0;
	case CM_SUCCESSOFITEMREF:
		OnSuccessOfItemRef(par1);
		return 0;
	case CM_FAILUREOFITEMREF:
		OnFailureOfItemRef(par1);
		return 0;
	case CM_ENABLEITEMMOVE:
		OnEnableItemMove(0);
		return 0;
	case CM_DISABLEITEMMOVE:
		OnDisableItemMove();
		return 0;
	case CM_SET_EFFFECTSTATE:
	case CM_SET_EFFECTSTATE:
		SetEffectState(par1);
		return 0;
	case CM_RESET_EFFECTSTATE:
		ResetEffectState(par1);
		return 0;
	case CM_TIME_BODYSTATE:
		SetBodyStateTimeInfo(par1, par2, par3);
		return 0;
	case CM_TIME_HEALTHSTATE:
		SetHealthStateTimeInfo(par1, par2, par3);
		return 0;
	case CM_SKILL_BANUMSPLASHER:
	{
		CCharacter* other = g_characterMgr.FastFindCharacter(par1);
		if (other == NULL)
			return 0;
		int state;
		other->GetParameterValue(VAR_STATE, state);  // VAR_STATE
		if (state == 5)
			return 0;
		int x;
		int y;
		other->GetParameterValue(VAR_CURXPOS, x);  // VAR_CURXPOS
		other->GetParameterValue(VAR_CURYPOS, y);  // VAR_CURYPOS
		int damage = (par2 + 4) * 100;  // the same for each target
		struct
		{
			int SKID;
			int level;
			__int64 targetAID;
		} splashMsg;
		splashMsg.SKID = SKID_AS_SPLASHER;
		splashMsg.level = par2;
		splashMsg.targetAID = par1;
		SplashAttack(damage, (short)x, (short)y, 0, 2, 2, m_characterInfo.accountID, &splashMsg, damage, 1);
		return 0;
	}
	case CM_DELETE_FROM_GROUPLIST:
	case CM_SKILL_ADDIMITATION:
	case CM_NPCEVENT_RELOADMOBILEEVENT_EXCULUSIVE:
	case 274:  // these three are not known
	case 276:
	case 277:
		return 0;
	case CM_MODIFY_SKILLCOUNT:
		OnCM_MODIFY_SKILLCOUNT(sender, par1, par2, par3);
		return 0;
	case CM_NOTIFY_GROUNDSKILL:
	{
		struct GroundPos
		{
			__int64 x;
			__int64 y;
		};
		const GroundPos* pos = (const GroundPos*)par3;
		NotifyGroundSkillUsing((unsigned short)par1, (short)par2, (short)pos->x, (short)pos->y, timeGetTime());
		return 0;
	}
	case CM_CHANGE_MONEY:
		UpdateParameterValue(VAR_MONEY, par1);
		return 0;
	case CM_RESET_STAT:
		OnResetStat();
		return 0;
	case CM_RESET_SKILL:
		OnResetSkill3rd();
		return 0;
	case CM_PVP_PLUS_POINT:
		OnPVPPlusPoint(par1);
		return 0;
	case CM_RANKINGINFO:
		OnNotifyRankingInfo(par1, par2);
		return 0;
	case CM_PET_DIE:
	{
		IVItItem* egg = m_pcitemInventoryMgr.SearchPet(par1);
		ITEMID eggID = (egg != NULL) ? egg->GetID() : 0;
		if (egg != NULL && ConsumeItem(0, 1, egg, 0) != 0)
			m_myPetID = 0;
		m_isPetOwner = false;
		g_specialItmMgr.SendMsg(eggID, 4, GetAccountID(), 0);
		return 0;
	}
	case CM_HOMUN_DIE:
		m_pcBattle.m_myHomunID = 0;
		m_pcBattle.SetHomunDBInfo(NULL);
		m_pcBattle.m_Homun.Reset();
		return 0;
	case CM_ELEMENTAL_DELETE:
		m_Elemental.Delete(this);
		return 0;
	case CM_MERCE_DELETE:
		if (par1 == m_pcBattle.m_mercenaryID)
			m_pcBattle.Mercenary_Delete(par2);
		return 0;
	case CM_EMOTION:
		OnEmotion(par1);
		return 0;
	case CM_NPCEVENTADDSKILL:
		m_pcSkill.AddSkillFromNPCEvent((unsigned short)par1, par2, 0);
		m_pcSkill.NotifyAllSkillInfo();
		return 0;
	case CM_NPCEVENTDELETESKILL:
		m_pcSkill.DeleteSkill((unsigned short)par1, 0);
		Skill3rd::Delete(GetAccountID(), GetCharacterID(), par1, 3);
		m_pcSkill.NotifyAllSkillInfo();
		return 0;
	case CM_SHOWDIGIT:
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned char Type;
			int Value;
		} packet;
#pragma pack(pop)
		packet.PacketType = HEADER_ZC_SHOWDIGIT;
		packet.Type = 0;
		packet.Value = par1;
		Send(7, (char*)&packet);
		return 0;
	}
	case CM_CLEAR_EVENT:
		m_eventNo = 0;
		return 0;
	case CM_AUTHORIZE_ITEM:
	{
		CItem* item = (CItem*)par1;
		item->AddPickupablePC(m_characterInfo.accountID, par2);
		if (m_characterInfo.PartyItemPickupRule != 0)
		{
			for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
			{
				CCharacter* member = g_characterMgr.FindCharacter(*it, 0);
				if (member != NULL && member->GetAccountID() != m_characterInfo.accountID)
				{
					int mapID;
					member->GetParameterValue(VAR_MAPID, mapID);  // VAR_MAPID
					if (m_characterInfo.mapID == mapID)
						item->AddPickupablePC(member->GetAccountID(), par2);
				}
			}
		}
		return 0;
	}
	case CM_ATTSKILL_TOCHAR22_1:
		if (m_mapRes == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 0xc2c, "MapRes == NULL, %s, SKILL(%d)",
				m_characterInfo.characterName, par1);
			return 0;
		}
		AttSkillToChar22_1(par1, par2, par3);
		return 0;
	case CM_SPATTSKILL_TOCHAR22_1:
		if (m_mapRes == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 0xc35, "MapRes == NULL, %s, SKILL(%d)",
				m_characterInfo.characterName, par1);
			return 0;
		}
		OnUnknownMsg95(par1, par2, par3);
		return 0;
	case CM_OPERSKILL_TOCHAR22_1:
		if (m_mapRes == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 0xc3e, "MapRes == NULL, %s, SKILL(%d)",
				m_characterInfo.characterName, par1);
			return 0;
		}
		OperSkillToChar22_1(par1, par2, par3);
		return 0;
	case CM_OPERSKILL_TOSELF22_1:
		if (m_mapRes == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 0xc47, "MapRes == NULL, %s, SKILL(%d)",
				m_characterInfo.characterName, par1);
			return 0;
		}
		OperSkillToSelf22_1(par1, par2, par3);
		return 0;
	case CM_SKILL_GROUNDTYPE22_1:
		OnGroundSkill22_1(par1, par2, par3, MSGpar::GetInt(par4));
		return 0;
	case CM_ATTSKILL_TOCHAR22_2:
		AttSkillToChar22_2(par1, par2, par3);
		return 0;
	case CM_SPATTSKILL_TOCHAR22_2:
		SPAttSkillToChar22_2(par1, par2, par3);
		return 0;
	case CM_OPERSKILL_TOCHAR22_2:
		OperSkillToChar22_2(par1, par2, par3 , par4);
		return 0;
	case CM_OPERSKILL_TOSELF22_2:
		OperSkillToSelf22_2(par1, par2, par3);
		return 0;
	case CM_SKILL_GROUNDTYPE22_2:
		OnGroundSkill22_2(par1, par2, par3);
		return 0;
	case CM_AUTOSPELLLIST:
		OnAutoSpellList(par1);
		return 0;
	case CM_PLAYSKILL_CANCEL:
		m_pcSkill.DestroyPlayingSkill();
		return 0;
	case CM_DAMAGE_WEAPON:
		OnDamagedWeapon();
		return 0;
	case CM_DAMAGE_ARMOR:
		OnDamagedArmor();
		return 0;
	case CM_PROCESSEFFECT_ATTACK:
		OnProcessEffectAttack(sender, par1, par2, par3);
		return 0;
	case CM_PROCESSEFFECT_KILL:
		m_pcBattle.ProcessEffectOnKill((CCharacter*)par1, par2, (unsigned short)par3);
		return 0;
	case CM_GETMARRIED:
		OnMakeCouple(par1);
		return 0;
	case CM_CREATE_ITEMOFMYGID:
		m_pcitemInventoryMgr.CreateItemOfMyGID(par1, par2, 0);
		return 0;
	case CM_CREATE_ITEMOFOTHERGID:
		m_pcitemInventoryMgr.CreateItemOfMyGID(par1, par2, par3);
		return 0;
	case CM_REMOVE_ITEMOFMYGID:
		m_pcitemInventoryMgr.RemoveItemOfMyGID(par1, par2);
		return 0;
	case CM_DAMAGE_EQUIPMENT:
		OnDamageEquipment(par1);
		return 0;
	case CM_CHANGE_HAIRSTYLE:
		OnChangePalette(2, par1);
		return 0;
	case CM_CHANGE_BODYSTYLE:  // ASB6 0x4ba249
		OnChangePalette(3, par1);
		return 0;
	case CM_CHANGE_STATUSPARM:
	{
		struct StatusAmount
		{
			__int64 type;
			__int64 amount;
			__int64 time;
		};
		StatusAmount* info = (StatusAmount*)par2;
		OnChangeStatusAmount(par1, (unsigned short)info->type, (unsigned long)info->time, (int)info->amount);
		return 0;
	}
	case CM_EXT_SETEFFECTIVE:
	{
		__int64* val = (__int64*)par3;
		SetEffective(par1, par2, (int)val[0], (int)val[1], (int)val[2], val[3] != 0, 0, -1);  // 0x5065a9
		return 0;
	}
	case CM_SET_ATKPERCENT:
		m_pcBattle.SetATKPercentInfo(par1, par2, par3);
		return 0;
	case CM_SET_DEFPERCENT:
		m_pcBattle.SetDEFPercentInfo(par1, par2, par3);
		return 0;
	case CM_GET_SKILLLEVEL:
		return m_pcSkill.GetSkillLevel((unsigned short)par1, par2);
	case CM_SEND_DAMAGEPACKET:
		// CM_SEND_PACKET to the section: on a map that hides damage, the damage in the act packets is masked
		if (IsItPossible(0x1c) == 1)
		{
			short header;
			memcpy_s(&header, 2, (void*)par2, 2);
			switch (header)
			{
			case HEADER_ZC_NOTIFY_ACT3:
			{
				char packet[0x22] = { 0 };
				memcpy_s(packet, 0x22, (void*)par2, par1);
				if (*(int*)(packet + 0x16) != 0)
					*(int*)(packet + 0x16) = -29999;
				Send(par1, packet);
				MultiCast(packet, par1);
				return 0;
			}
			case HEADER_ZC_NOTIFY_ACT2:
			{
				char packet[0x21] = { 0 };
				memcpy_s(packet, 0x21, (void*)par2, par1);
				if (*(int*)(packet + 0x16) != 0)
					*(int*)(packet + 0x16) = -29999;
				Send(par1, packet);
				MultiCast(packet, par1);
				return 0;
			}
			case HEADER_ZC_NOTIFY_SKILL2:
			{
				char packet[0x21] = { 0 };
				memcpy_s(packet, 0x21, (void*)par2, par1);
				if (*(int*)(packet + 0x18) != 0)
					*(int*)(packet + 0x18) = -29999;
				Send(par1, packet);
				MultiCast(packet, par1);
				return 0;
			}
			case HEADER_ZC_NOTIFY_ACT:
			{
				char packet[0x1d] = { 0 };
				memcpy_s(packet, 0x1d, (void*)par2, par1);
				if (*(short*)(packet + 0x16) != 0)
					*(short*)(packet + 0x16) = -29999;
				Send(par1, packet);
				MultiCast(packet, par1);
				return 0;
			}
			}
		}
		Send(par1, (char*)par2);
		MultiCast((char*)par2, par1);
		return 0;
	case CM_MOVED_SPITEM:
		if (par1 == 2 || par1 == 0x13)
			m_pcItem.OnEquipedSpecialITM(par2, 2);
		else if (par1 == 4 || par1 == 0x14)
			m_pcItem.OnTakeOffSpecialITM(par2, 4);
		return 0;
	case CM_GET_ENEMYAID:
		return m_pcBattle.m_enemyAID;
	case CM_GET_CHARACTERID:
		return GetCharacterID();
	case CM_GET_GRID_IFEXPSHARE:
		return GetGroupIDIFexpShare();
	case CM_MERCE_SETDBINFO:
		m_pcBattle.SetHomunDBInfo((HOMUN_DBINFO*)par1);
		return 0;
	case CM_OPENAUCTION:
		AuctionOpen();
		return 0;
	case CM_OPENMAILING:
		MailOpen();
		return 0;
	case CM_CONSUMESPECIALITEM:
		OnConSumeSpecialItem(par1);
		return 0;
	case CM_HUNTINGLIST:
		OnHuntingList(par1);
		return 0;
	case CM_NOTIFY_BOSSINFO:
		OnNotifyBossInfo((char*)par1);
		return 0;
	case CM_SET_SCRIPT_EVENT_NO:
		m_itemScriptEventNo = par1;
		return 0;
	case CM_OPEN_EDITDLGSTR:
		OnOpenDialogWriteStr(par1);
		return 0;
	case CM_BAN:
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcmsg.cpp", 3401, 4, timeGetTime());
		return 0;
	case CM_UPDATE_SKILL_LIMIT_CNT:
		m_pcSkill.SetLimitedSkill(par1, par2);
		return 0;
	case CM_ADD_SPECIALZONELIST:
		m_pcSkill.m_specialZoneList.push_back(par1);
		return 0;
	case CM_DEL_SPECIALZONELIST:
		DelSpecialZoneList();
		return 0;
	case CM_SET_MDEFPERCENT:
		m_pcBattle.SetMDEFPercentInfo(par1, par2, par3);
		return 0;
	case CM_RESET_DEFPERCENT:
		m_pcBattle.ResetDEFPercentInfo(par1);
		return 0;
	case CM_RESET_MDEFPERCENT:
		m_pcBattle.ResetMDEFPercentInfo(par1);
		return 0;
	case CM_NPCEVENT_RELOADMOBILEEVENT:
		m_mobileEvent.ReLoad(GetAccountID());
		return 0;
	case CM_KNOCKBACK:
		OnCM_KNOCKBACK(par1, par2, par3, false);
		return 0;
	case CM_KNOCKBACK_FORCE:
		OnCM_KNOCKBACK(par1, par2, par3, true);
		return 0;
	case CM_QUEST_EVENTITEM:
		m_questEvent.OnMessage(par1, par2, par3);
		return 0;
	case CM_QUESTMISSION_HUNTINGLIST:
		OnQuestHuntingList(par1);
		return 0;
	case CM_PROGRESSBAR:
		m_pcClientUpdater.OnProgress(par1, par2);
		return 0;
	case CM_PROGRESSBAR_CANCEL:
		m_pcClientUpdater.OnPorgressCancel();
		return 0;
	case CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER:
	case CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER:
	case CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER:
	case CM_ASB6_JOB4_SKILL_ATTACK_TOCHARACTER:
		CPC::OnThirdJobSkillAttackToCharacter((unsigned short)par1, par2, (MSG_TYPE_SKILLDATA*)par3 , par4);
		return 0;
	case CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER:
	case CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER:
	case CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER:
	case CM_ASB6_JOB4_SKILL_OPERATE_TOCHARACTER:
		CPC::OnThirdJobSkillOperateToCharacter((unsigned short)par1, par2, (MSG_TYPE_SKILLDATA*)par3 , par4);
		return 0;
	case CM_THIRDJOB_SKILL_TOGROUND:
	case CM_UPPEREXTENDEDJOB_SKILL_TOGROUND:
	case CM_ASB6_JOB3_SKILL_TOGROUND:
	case CM_ASB6_JOB4_SKILL_TOGROUND:
		OnThirdJobSkillToGround((unsigned short)par1, (MSG_TYPE_SKILLDATA*)par3, MSGpar::GetInt(par4));
		return 0;
	case CM_SET_ITEM_PARTY:
		m_pcitemInventoryMgr.SetItemPartyInMap(par1, par2, par3);
		return 0;
	case CM_REQ_GROUPINFO_CHANGE_V2:
		ReqGroupInfoChangeV2(par1, par2);
		return 0;
	case CM_PLAY_BGM:
		OnSendPlayBgm((const char*)par1);
		return 0;
	case CM_REMOVE_GIVEN_EFST:  // 0x5069a1
		m_givenEfst.Remove(par1, sender);
		return 0;
	case CM_ADD_GIVEN_EFST:  // 0x5069b3
		m_givenEfst.Add(par1, sender);
		return 0;
	case CM_CHANGE_GROUP_MASTER:
		ChangeGroupMaster(this, par1, par2);
		return 0;
	default:
		return CCharacter::OnMsg(sender, receiver, msgID, par1, par2, par3, MSGpar::CVar());
	}
}
