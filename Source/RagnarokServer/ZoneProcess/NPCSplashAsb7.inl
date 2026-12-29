// ASB7 only: a monster's splash attacks and its attack skill on a character, read from 0x550648, 0x55c446, 0x55cab1, 0x55ce53 and
// 0x55d1b6. Included in NPCSkillAttack.cpp.

// Whom a monster's splash skill reaches (0x550648, name ours): Self-destruction everyone, Dark Piercing whom it may target,
// the others only players
// OFFSET: 0x00550648
// FUNCTION: fn_07166
static bool IsMonsterSplashTarget(const int in_SKID, CNPC* const in_cpNPC, CCharacter* const in_cpTarget)
{
	switch (in_SKID)
	{
	case SKID_NPC_SELFDESTRUCTION:
		break;
	case SKID_NPC_DARKPIERCING:
		if (in_cpNPC == in_cpTarget || !in_cpTarget->IsTarget(in_cpNPC, 0))
			return false;
		break;
	default:
		if (in_cpTarget->GetType() != PC_TYPE)
			return false;
		break;
	}
	return true;
}

// OFFSET: 0x0055CAB1
// FUNCTION: fn_07274
int CNPC::SplashAttack2(int in_Damage, const PosInfo in_Dest, int in_IsPush, const int in_Dist, const int in_Range,
	MSG_TYPE1_TWODWORD* in_cpSkillInfo, int in_HitCount, int in_HitPercent, PosInfo* in_cpSpecialSrc)
{
	if (m_mapRes == NULL)
		return 0;
	PosInfo pushed = { 0 };
	PosInfo src;
	src.x = m_pathInfo.m_moveInfo.xPos;
	src.y = m_pathInfo.m_moveInfo.yPos;
	PosInfo pos;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(src.x, src.y, 9, &sections);
	const int SKID = in_cpSkillInfo->data1;
	const int level = in_cpSkillInfo->data2;
	std::vector<CSplashCellPosInfo> cells = GetCharSkill()->GetSplashCells(SKID, src, in_Dest, in_Dist, in_Range);
	std::vector<CCharacter*> targets;
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* characters = sections.section[i];
		if (characters == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = characters->begin(); iter != characters->end();)
		{
			CCharacter* target = *iter++;
			if (target == NULL)
				continue;
			if (GetType() == NPC_MOB_TYPE)
			{
				if (!IsMonsterSplashTarget(SKID, this, target))
					continue;
			}
			else
			{
				if (!target->IsTarget(this, 0))
					continue;
			}
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			for (std::vector<CSplashCellPosInfo>::iterator cell = cells.begin(); cell != cells.end(); ++cell)
			{
				if (cell->m_x == pos.x && cell->m_y == pos.y)
					targets.push_back(target);
			}
		}
	}

	SKILLATTACK_MSG msg;
	if (SKID == SKID_NPC_SELFDESTRUCTION)
	{
		int HP;
		GetParameterValue(VAR_HP, HP);
		msg.par1 = HP;
		msg.msgtype = 1;
	}
	for (std::vector<CCharacter*>::iterator iter = targets.begin(); iter != targets.end(); ++iter)
	{
		CCharacter* target = *iter;
		if (target == NULL)
			continue;
		msg.targetAID = target->GetAccountID();
		msg.SKID = SKID;
		msg.m_SKLevel = -1;
		msg.actionType = ACTION_SPLASH;
		msg.skLevel = level;
		msg.m_HitCount = in_HitCount;
		if (in_IsPush == 1)
		{
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			GetPushedPosition(src, pos, 2, pushed);
			msg.m_Cell1 = pushed.x;
			msg.m_Cell2 = pushed.y;
		}
		else
		{
			msg.m_Cell1 = in_Dest.x;
			msg.m_Cell2 = in_Dest.y;
		}
		int damage = in_Damage;
		if (SKID == SKID_KN_BRANDISHSPEAR || SKID == SKID_ML_BRANDISH)
			damage = GetCharSkill()->GetPlusATTPower_KN_BRANDISHSPEAR(level, in_Dist, in_Range, 0) + in_Damage;
		if (SkillAttack(&msg, damage, in_HitPercent, 0))
		{
			if (in_IsPush == 1)
				CCharacterMgr::GetObj()->SendMsg(this, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, 0);
			switch (SKID)
			{
			case SKID_NPC_ICEBREATH2:
			{
				SK_NPC_ICEBREATH2* skill = static_cast<SK_NPC_ICEBREATH2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ICEBREATH2));
				if (skill != NULL)
					skill->ApplyHandicap(this, target, level);
				break;
			}
			case SKID_NPC_ACIDBREATH2:
			{
				SK_NPC_ACIDBREATH2* skill = static_cast<SK_NPC_ACIDBREATH2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ACIDBREATH2));
				if (skill != NULL)
					skill->ApplyHandicap(this, target, level);
				break;
			}
			case SKID_RK_WINDCUTTER:
				SK_RK_WINDCUTTER::ApplyFEAR(this, target, level);
				break;
			default:
				GetCharSkill()->PostApplySkill(this, target, &msg, 0);
				break;
			}
		}
	}
	targets.clear();
	return 1;
}

// OFFSET: 0x0055D1B6
// FUNCTION: fn_07276
short CNPC::SplashAttack(__int64 in_Damage, short in_X, short in_Y, int in_IsPush, int in_Range, int in_FullRange,
	unsigned long in_ExceptAID, void* in_cpSkillInfo, __int64 in_SplashDamage, int in_HitCount)
{
	const MSG_TYPE2_THREEDWORD* cpSkillInfo = (const MSG_TYPE2_THREEDWORD*)in_cpSkillInfo;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	CMapRes* mapRes = m_mapRes;
	mapRes->m_sectionMgr.GetNeighborhoodSections(in_X, in_Y, in_Range, &sections);
	const int fromCreator = (GetMyCreatorPCAID() == in_ExceptAID);
	int pushDist = 2;
	int hitPercent = 100;
	const int SKID = cpSkillInfo->data1;
	const int level = cpSkillInfo->data2;
	PosInfo pos;
	std::vector<CCharacter*> targets;
	const CCharacter* self = this;
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* characters = sections.section[i];
		if (characters == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = characters->begin(); iter != characters->end();)
		{
			CCharacter* target = *iter++;
			if (target == NULL)
				continue;
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			if (target == self || target->GetAccountID() == in_ExceptAID)
				continue;
			if (abs(in_X - pos.x) <= in_Range && abs(in_Y - pos.y) <= in_Range)
				targets.push_back(target);
		}
	}

	for (std::vector<CCharacter*>::iterator iter = targets.begin(); iter != targets.end(); ++iter)
	{
		CCharacter* target = *iter;
		SKILLATTACK_MSG msg;
		msg.targetAID = target->GetAccountID();
		msg.srcAID = 0;
		msg.SKID = SKID;
		msg.m_SKLevel = -1;
		msg.skLevel = level;
		msg.m_HitCount = in_HitCount;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = in_X;
		msg.m_Cell2 = in_Y;
		int property;
		target->GetParameterValue(VAR_ISMAGICIMMUNE, property);
		target->GetParameterValue(VAR_CURXPOS, pos.x);
		target->GetParameterValue(VAR_CURYPOS, pos.y);
		switch (SKID)
		{
		case SKID_HT_CLAYMORETRAP:
			if (target->GetType() == SKILL_TYPE)
			{
				if (static_cast<CSkill*>(target)->m_property & 1)
				{
					target->UpdateParameterValue(VAR_JOB, 140);
					static_cast<CSkill*>(target)->SetExpireTime(1500);
					continue;
				}
				break;
			}
			msg.par1 = in_Damage;
			msg.msgtype = 1;
			break;
		case SKID_HVAN_EXPLOSION:
			msg.par1 = in_Damage;
			msg.msgtype = 1;
			break;
		case SKID_BS_HAMMERFALL:
			if (target->GetType() == PC_TYPE || target->GetType() == NPC_MERSOL_TYPE)
				SetHandicapState(BODY_STUN, target, in_SplashDamage, 1000, 0, 0, 0);
			continue;
		case SKID_HT_SANDMAN:
		case SKID_MA_SANDMAN:
			SetHandicapState(BODY_SLEEP, target, in_SplashDamage, 1000, 0, 0, 0);
			continue;
		case SKID_WZ_FROSTNOVA:
			if (pos.x == in_X && pos.y == in_Y)
				continue;
			break;
		case SKID_WZ_SIGHTRASHER:
			if (abs(in_X - pos.x) <= in_FullRange && abs(in_Y - pos.y) <= in_FullRange)
			{
			}
			break;
		case SKID_SM_MAGNUM:
		case SKID_MS_MAGNUM:
			msg.m_HitCount = 1;
			if (in_HitCount == 10 && GetType() == NPC_MOB_TYPE)
				hitPercent = 1000;
			break;
		case SKID_NPC_SELFDESTRUCTION:
		{
			if (fromCreator && target->GetType() == PC_TYPE)
				continue;
			msg.msgtype = 1;
			int HP;
			GetParameterValue(VAR_HP, HP);
			msg.par1 = HP;
			pushDist = 4;
			break;
		}
		case SKID_NPC_JACKFROST:
			if (!SK_NPC_JACKFROST::OperationSplashAttackCheckup(this, target, &msg, &hitPercent))
				continue;
			break;
		case SKID_NPC_EARTHQUAKE_K:
		{
			// what a player takes less or more from the caster's race and class
			int plusDamage = 0;
			if (target->GetType() == PC_TYPE)
			{
				CActorFormula_CommonSupport formula(static_cast<CPC*>(target));
				formula.Check_AddRaceTolerace(static_cast<CPC*>(target), this, (int)in_Damage, plusDamage);
				formula.Check_ClassAddDamageUSER(static_cast<CPC*>(target), this, (int)in_Damage, plusDamage);
			}
			msg.par1 = in_Damage + plusDamage;
			msg.msgtype = 1;
			msg.m_Kind = 0;
			break;
		}
		default:
			if (!GetCharSkill()->PreApplySkill(this, target, &msg, cpSkillInfo->data3))
				continue;
			break;
		}

		PosInfo src;
		src.x = in_X;
		src.y = in_Y;
		int isHit;
		if (abs(in_X - pos.x) <= in_FullRange && abs(in_Y - pos.y) <= in_FullRange)
			isHit = SkillAttack(&msg, in_Damage, hitPercent, 0);
		else
			isHit = SkillAttack(&msg, in_SplashDamage, hitPercent, 0);
		if (in_IsPush == 1 && isHit && !IsItPossible(29))
		{
			PosInfo pushed;
			GetPushedPosition(src, pos, pushDist, pushed);
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, 0);
			if (target->GetType() == NPC_MOB_TYPE && static_cast<CNPC*>(target)->m_currentState == RMOVE_ST)
				static_cast<CNPC*>(target)->SetCurrentFSMState(0);
		}
		if (isHit == 1)
		{
			switch (SKID)
			{
			case SKID_WZ_FROSTNOVA:
			case SKID_HT_FREEZINGTRAP:
			case SKID_MA_FREEZINGTRAP:
				SetHandicapState(BODY_FREEZING, target, (m_npcSkill.GetSkillLevel(SKID) + 10) * 30, GetAttackMotionTime() + 100, in_SplashDamage, 1, 0);
				break;
			case SKID_NPC_JACKFROST:
				SK_NPC_JACKFROST::OperationSplashAttackComplete(level, this, target);
				break;
			default:
				GetCharSkill()->PostApplySkill(this, target, &msg, cpSkillInfo->data3);
				break;
			}
		}
	}
	targets.clear();
	return 0;
}

// OFFSET: 0x0055CE53
// FUNCTION: fn_07275
void CNPC::SplashAttack3(int in_Damage, const PosInfo in_Dest, int in_IsPush, int in_SKID, int in_SKLevel, int in_Range, int in_HitCount)
{
	PosInfo pushed = { 0 };
	PosInfo pos;
	const int xPos = m_pathInfo.m_moveInfo.xPos;
	const int yPos = m_pathInfo.m_moveInfo.yPos;
	PosInfo src;
	src.x = xPos;
	src.y = yPos;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, in_Range, &sections);
	PosInfo cells[9];
	memset(cells, 0, sizeof(cells));
	GetSplashCells2(src, in_Dest, in_Range, cells);
	std::vector<CCharacter*> targets;
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* characters = sections.section[i];
		if (characters == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = characters->begin(); iter != characters->end();)
		{
			CCharacter* target = *iter++;
			if (target == NULL)
				continue;
			const int type = target->GetType();
			if (GetType() == NPC_MOB_TYPE)
			{
				if (type != PC_TYPE)
					continue;
			}
			else
			{
				if (!target->IsTarget(this, 0))
					continue;
			}
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			for (int cell = 0; cell < in_Range; ++cell)
			{
				if (cells[cell].x == pos.x && cells[cell].y == pos.y)
					targets.push_back(target);
			}
		}
	}

	SKILLATTACK_MSG msg;
	for (std::vector<CCharacter*>::iterator iter = targets.begin(); iter != targets.end(); ++iter)
	{
		CCharacter* target = *iter;
		msg.SKID = in_SKID;
		msg.targetAID = target->GetAccountID();
		msg.m_SKLevel = -1;
		msg.skLevel = in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = in_HitCount;
		if (in_IsPush == 1)
		{
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			GetPushedPosition(src, pos, 6, pushed);
			msg.m_Cell1 = pushed.x;
			msg.m_Cell2 = pushed.y;
		}
		else
		{
			msg.m_Cell1 = xPos;
			msg.m_Cell2 = yPos;
		}
		if (SkillAttack(&msg, in_Damage, 100, 0) && in_IsPush == 1)
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, 0);
	}
	targets.clear();
}

// OFFSET: 0x0055C446
// FUNCTION: fn_07267
void CNPC::SPAttackSkillToCharacter(int in_SKID, int in_TargetAID, int in_Par)
{
	const MSG_TYPE4_FIVEDWORD* data = (const MSG_TYPE4_FIVEDWORD*)in_Par;
	const unsigned short skillID = (unsigned short)in_SKID;
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(in_TargetAID);
	if (target == NULL)
		return;
	PosInfo pos;
	target->GetParameterValue(VAR_CURXPOS, pos.x);
	target->GetParameterValue(VAR_CURYPOS, pos.y);
	NotifyMissSkill(skillID, in_TargetAID, GetAccountID(), -30000);
	MSG_TYPE1_TWODWORD skillInfo;
	skillInfo.data1 = in_SKID;
	skillInfo.data2 = data->data5;
	ReduceSPByUseSkill(data->data4);
	switch (in_SKID)
	{
	case SKID_SM_MAGNUM:
	case SKID_MS_MAGNUM:
		if (data->data5 == 10 && GetType() == NPC_MOB_TYPE)
		{
			MSG_TYPE2_THREEDWORD splash(in_SKID, (int)data->data5, 0);
			SplashAttack(600, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1, 4, 1, m_characterInfo.accountID, &splash, 600, data->data5);
		}
		else
		{
			MSG_TYPE2_THREEDWORD splash(in_SKID, (int)data->data5, 0);
			SplashAttack(data->data1, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1, 2, 1, m_characterInfo.accountID, &splash, data->data2, 1);
		}
		break;
	case SKID_KN_BRANDISHSPEAR:
		SplashAttack2(data->data1, pos, 1, 2, data->data2, &skillInfo, 1, 100, NULL);
		break;
	case SKID_KN_SPEARSTAB:
		SplashAttack3(data->data1, pos, 1, SKID_KN_SPEARSTAB, data->data5, data->data2, 1);
		break;
	case SKID_NPC_SPLASHATTACK:
	{
		MSG_TYPE2_THREEDWORD splash(SKID_NPC_SPLASHATTACK, (int)data->data5, 0);
		SplashAttack(data->data1, pos.x, pos.y, 0, 3, 3, m_characterInfo.accountID, &splash, data->data2, 1);
		break;
	}
	case SKID_AS_GRIMTOOTH:
	{
		MSG_TYPE2_THREEDWORD splash(SKID_AS_GRIMTOOTH, (int)data->data5, 0);
		SplashAttack(data->data1, pos.x, pos.y, 0, 1, 1, m_characterInfo.accountID, &splash, data->data2, 1);
		break;
	}
	default:
	{
		SKILLATTACK_MSG msg;
		msg.SKID = skillID;
		msg.targetAID = in_TargetAID;
		msg.m_SKLevel = data->data5;
		msg.skLevel = data->data5;
		msg.actionType = ACTION_SKILL;
		msg.m_Cell1 = pos.x;
		msg.m_Cell2 = pos.y;
		GetCharSkill()->AttSkillToChar(this, target, in_SKID, (MSG_TYPE4_FIVEDWORD*)data, &msg);
		break;
	}
	}
	const int motionTime = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
}
