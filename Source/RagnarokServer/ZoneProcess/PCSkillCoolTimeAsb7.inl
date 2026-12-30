// CPCSkill's cool times of ASB7, included by PCSkillP2.inc. The packet numbers are the exe's, the names ours.


// OFFSET: 0x00707F7E
// FUNCTION: fn_19519
void CPCSkill::CCoolTimeList::Load(unsigned long in_Now)
{
	for (std::map<int, SKILL_COOLTIME>::iterator it = m_list.begin(); it != m_list.end(); ++it)
	{
		if (it->second.RemainMS == 0)
			continue;
		if (it->second.TotalMS == 0)
			it->second.TotalMS = it->second.RemainMS;
		it->second.RemainMS += in_Now;
	}
}

// OFFSET: 0x00670425
// FUNCTION: fn_15544
unsigned long CPCSkill::CCoolTimeList::GetEndTime(int in_SKID) const
{
	std::map<int, SKILL_COOLTIME>::const_iterator it = m_list.find(in_SKID);
	if (m_list.end() != it)
		return it->second.RemainMS;
	return 0;
}

// OFFSET: 0x00671292
// FUNCTION: fn_15573
int CPCSkill::CCoolTimeList::GetTotalTime(int in_SKID) const
{
	std::map<int, SKILL_COOLTIME>::const_iterator it = m_list.find(in_SKID);
	if (m_list.end() != it)
		return it->second.TotalMS;
	return 0;
}

#pragma pack(push, 1)
struct PCSKILL_COOLTIME_LIST  // 0x985
{
	short PacketType;
	short PacketLength;
};

struct PCSKILL_COOLTIME
{
	short SKID;
	int TotalMS;
	int RemainMS;
};
#pragma pack(pop)

// OFFSET: 0x0070B5FC
// FUNCTION: fn_19580
void CPCSkill::NotifyCoolTimeList()
{
	std::vector<unsigned char> buffer;
	buffer.reserve(m_skill.size() * sizeof(PCSKILL_COOLTIME) + sizeof(PCSKILL_COOLTIME_LIST));
	buffer.assign(sizeof(PCSKILL_COOLTIME_LIST), 0);
	const unsigned long now = timeGetTime();
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		const unsigned short SKID = it->first;
		const unsigned long endTime = m_coolTimes.GetEndTime(SKID);
		if (now >= endTime)
			continue;
		PCSKILL_COOLTIME data;
		data.SKID = SKID;
		data.RemainMS = endTime - now;
		data.TotalMS = m_coolTimes.GetTotalTime(it->first);
		buffer.insert(buffer.end(), (unsigned char*)&data, (unsigned char*)&data + sizeof(data));
	}
	for (int SKID = SKID_GD_APPROVAL; SKID < 0x2724; ++SKID)  // the guild's skills
	{
		const unsigned long endTime = m_coolTimes.GetEndTime(SKID);
		if (now >= endTime)
			continue;
		PCSKILL_COOLTIME data;
		data.SKID = (short)SKID;
		data.RemainMS = endTime - now;
		data.TotalMS = m_coolTimes.GetTotalTime(SKID);
		buffer.insert(buffer.end(), (unsigned char*)&data, (unsigned char*)&data + sizeof(data));
	}
	if (buffer.size() <= sizeof(PCSKILL_COOLTIME_LIST))
		return;
	PCSKILL_COOLTIME_LIST* packet = (PCSKILL_COOLTIME_LIST*)&buffer[0];
	packet->PacketType = HEADER_ZC_SKILL_POSTDELAY_LIST2;
	packet->PacketLength = (short)buffer.size();
	m_pc->Send(packet->PacketLength, (char*)&buffer[0]);
}

// OFFSET: 0x00709EBF
// FUNCTION: fn_19570
bool CPCSkill::LoadSkill3rd(CLogonPermitADBWork::CSkill3rdData& in_Data)
{
	if (in_Data.m_List.empty())
	{
		m_pc->m_isValid = 0;
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xe45, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xe46,
			" Parse Error Skill (GID=%d) reason: emptyData", m_pc->GetCharacterID());
		return false;
	}
	if (!LoadSkill3rd_Parse(in_Data.m_List))
	{
		m_pc->m_isValid = 0;
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xe4d, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xe4e,
			"Parse Error Skill (GID=%d) - LoadSkill3rd_Parse", m_pc->GetCharacterID());
		return false;
	}
	m_coolTimes.m_list.clear();
	m_coolTimes.m_list = in_Data.m_CoolTime;
	m_coolTimes.Load(timeGetTime());
	NotifyCoolTimeList();
	m_isSkillLoaded = 1;
	return true;
}

// OFFSET: 0x007090FF
// FUNCTION: fn_19540
void CPCSkill::GetSkill3rdDBFormat(CSaveAllADBWork::CSkill3rdData& out_Data)
{
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		const PC_SKILL_INFO& info = it->second;
		const unsigned short SKID = it->first;
		CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
		if (typeInfo == NULL)
			continue;
		if (!g_skillTypeInfoMgr.IsAvailableJob(m_pc->m_characterInfo.job, SKID) && !typeInfo->IsEventSkill())
			continue;
		if (info.bDBupdateWhenLogout == true)
			out_Data.m_List.push_back(CSaveAllADBWork::CSkill3rdData::tagSkill(it->first, info.level, info.Data));
	}
	const unsigned long now = timeGetTime();
	for (std::map<int, SKILL_COOLTIME>::const_iterator it = m_coolTimes.m_list.begin(); it != m_coolTimes.m_list.end(); ++it)
	{
		const std::pair<const int, SKILL_COOLTIME>& cool = *it;
		const SKILL_COOLTIME& time = cool.second;
		if (time.RemainMS > now)
			out_Data.m_CoolTime[cool.first] = SKILL_COOLTIME(time.RemainMS - now, time.TotalMS);
		else
			out_Data.m_CoolTime[cool.first] = SKILL_COOLTIME();
	}
}
