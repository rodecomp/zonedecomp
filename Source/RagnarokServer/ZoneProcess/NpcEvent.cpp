/* CNpcEvent: runs the NPC scripts. The script functions (Func...) are called
   by the interpreter through OnFunc. */
#include "AegisChanges.h"
#include "GameNames.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <mbstring.h>
#include <stdarg.h>
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "NpcEvent.h"
#include "Instant_Map/InstantMapTrace.h"
#include "NpcObj.h"
#include "NpcMgr.h"
#include "SectionLog.h"
#include "AgitMapRes.h"
#include "SiegeTimeAsb6.h"
#include "MapResMgr.h"
#include "NPC.h"
#include "NpcEvt.h"
#include "ZGuildMgr.h"
#include "ZGuildInfo.h"
#include "ZoneEnums.h"
#include "MonParameterMgr.h"
#include "NpcSvr.h"
#include "CZNPC2Msg.h"
#include "MapRes.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "SkillID.h"
#include "MSGpar.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "PresentLog.h"
#include "GlobalVarDB.h"
#include "PEventDB.h"
#include "ExpParameter.h"
#include <malloc.h>
#include "NMemoryHelper.h"
#include "C2InterServerClient.h"
#include "CDateTime.h"
#include "BattleFieldMapRes.h"
#include "MapTypeProperty.h"
#include "PACKET_NZ_NEWNPC.h"
#include "Memorial_Dungeon/MemorialDungeonMgr.h"
#include "Memorial_Dungeon/CMemorialDungeonFileLog.h"
#include "HuntingList.h"
#include "TimeList.h"
#include "CStaticNPCAIDGenerator.h"
#include "CMapInfoMgr.h"
#include "NCriticalErrorLog.h"
#define g_characterMgr (*CCharacterMgr::GetObj())
#include "ZoneProcessStuff.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "ITEM_INFO.h"
#include "MAPMOVE_MSG.h"
#include "ItemLog.h"
#include "PosInfo.h"

extern int g_EventLog;
extern int g_wrIteNpcEventLog;
typedef void (*PFNPTR_TRACE)(const char* str, ...);
extern PFNPTR_TRACE Trace;
extern CITPMgr g_itpMgr;
extern CPresentLog g_presentLog;

void SetMapName(char* out , size_t size, const char* zone);  // defined further down, the cut calls it

int CNpcEvent::m_serverID;
#include "ScriptFunc.h"

void TrimLeft(char *str)
{
	char *p = str;
	while (_ismbcspace(*p))
		p = (char *)_mbsinc((unsigned char *)p);
	if (p != str) {
		int len = strlen(str) - (p - str);
		memmove(str, p, len + 1);
	}
}

void TrimRight(char *str)
{
	char *p = str;
	char *last = NULL;
	while (*p != '\0') {
		if (_ismbcspace(*p)) {
			if (last == NULL)
				last = p;
		} else {
			last = NULL;
		}
		p = (char *)_mbsinc((unsigned char *)p);
	}
	if (last != NULL)
		*last = '\0';
}

#define EventLog(...) ((void)0)  // of these log texts ASB7's exe has only FuncNpc's two, for the critical error log
// OFFSET: 0x00725CF2
// FUNCTION: fn_20336
CNpcEvent::CNpcEvent()
{
	Clear();
	m_interpreter.RegisterHandler(this);
	m_nParamSize = 0;
	m_curInitNpc = 0;
	m_instantID = 0;
	m_DeleteCount = 0;
}

// OFFSET: 0x00725D69
// FUNCTION: fn_20337
CNpcEvent::~CNpcEvent()
{
}

// OFFSET: 0x00725F9B
// FUNCTION: fn_20340
void CNpcEvent::Clear()
{
	m_input = 0;
	m_error = 0;
	m_waitType = 0;
	m_waitTime = 0;
	m_pcId = 0;
	m_npcId = 0;
	m_npc = 0;
	m_npcMgr = 0;
	m_binBuf = 0;
	m_isDisableItemMove = false;
	m_dialogFlag = false;
	m_reserveTime = 0;
	m_initList.clear();
	m_numArray.clear();
	m_DeleteCount = 0;
	m_delayTime = 0;
	m_answerWaitCount = 0;
}

// OFFSET: 0x00735E30
// FUNCTION: fn_20703
bool CNpcEvent::Run_Dungeon(CNpcMgr* in_cpNpcMgr, CBinBuf* in_cpBinBuf, const char* in_Ident, unsigned int in_InstantID,
	int in_PCID, int in_NpcID, int in_Index)
{
	if (in_Ident == NULL)
		return false;
	memset(m_dgIdent, 0, 4);
	memcpy_s(m_dgIdent, 4, in_Ident, 3);
	if (in_PCID == 0 && in_NpcID == 0)
		m_instantID = in_InstantID;
	return Run(in_cpNpcMgr, in_cpBinBuf, in_PCID, in_NpcID, in_Index);
}

char* CNpcEvent::GetDungeonIdent()
{
	return m_dgIdent;
}

// OFFSET: 0x00735D85
// FUNCTION: fn_20702
bool CNpcEvent::Run(CNpcMgr* in_cpNpcMgr, CBinBuf* in_cpBinBuf, int in_PCID, int in_NpcID, int in_Index)
{
	Clear();
	m_npcMgr = in_cpNpcMgr;
	m_npcId = in_NpcID;
	m_binBuf = in_cpBinBuf;
	m_pcId = in_PCID;
	Init(in_PCID);
	if (m_pcId == 0 && m_npcId == 0 && in_Index == 0)
	{
		if (m_interpreter.Run(in_cpBinBuf, 0, true))
		{
			EventLog("restart...\n");
			return true;
		}
		EventLog("CNpcEvnet.Run : Main Script Failure\n");
		return false;
	}
	m_npc = m_npcMgr->Get(m_npcId);
	if (m_npc == 0)
	{
		EventLog("CNpcEvnet.Run : not exist NPC\n");
		return false;
	}
	int pos = m_npc->GetActionScriptPos(in_Index);
	if (pos == 0)
	{
		if (in_Index != 0 || m_pcId != 0)
			EventLog("CNpcEvent.Run : npc=%d act=%d no script\n", m_npcId, in_Index);
		return false;
	}
	if (!m_interpreter.Run(in_cpBinBuf, pos, false))
	{
		EventLog("CNpcEvnet.Run : actIndex=%d script pos error\n", in_Index);
		return false;
	}
	EventLog("script begin pos - hex: %x dec:%d\n", pos, pos);
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc != NULL)
		pc->m_dynamicNpc.SetInUse(m_npcId);
	return true;
}

// OFFSET: 0x00735D08
// FUNCTION: fn_20701
unsigned int CNpcEvent::Proc(bool quit)
{
	if (m_binBuf == 0)
		return 0;
	if (m_answerWaitCount > 0)
		return 2;
	if (m_waitType != 0)
	{
		if (m_waitTime > (int)time(0))
			return 2;
		if (m_waitType == 9)  // npcprogress_bar: the script goes on
		{
			m_waitType = 0;
			m_waitTime = 0;
			return 1;
		}
		Stop();
		return 0;
	}
	if (m_delayTime > timeGetTime())
		return 2;
	if (!m_interpreter.Proc())
	{
		if (m_reserveTime != 0)
			m_npc->OnTimer();
		return 0;
	}
	return 1;
}

void CNpcEvent::TraceCurPos()
{
	EventLog("addr hex[%x] dec[%d]\n", m_interpreter.GetCurPos(), m_interpreter.GetCurPos());
}

// FOLDED: fn_01372
void CNpcEvent::OnError(const char* msg)
{
	TraceCurPos();
	EventLog("Interpreter Error: %s\n", msg);
}

// OFFSET: 0x00735FF8
// FUNCTION: fn_20714
void CNpcEvent::Stop()
{
	if (m_dialogFlag)
	{
		FuncCloseDialog(0);
		m_dialogFlag = false;
	}
	ReleaseItemMove();
	if (m_isDisableItemMove)
	{
		FuncEnableItemMove();
		m_isDisableItemMove = false;
	}
	m_binBuf = 0;
	if (m_pcId != 0)
		g_characterMgr.SendMsg(0, m_pcId, CM_CLEAR_EVENT, 0, 0, 0 , MSGpar::CVar());
	if (m_npcId == 0)
	{
		// The first event is over: tell the NPC server (msg 0x44). par1 1 posts the instant map's
		// MSG_SCRIPT_FIRSTEVENT, par1 0 sets m_clearFirstEvent (base cut NpcEvent.obj 0x541, base 0x5d5e24).
		CZNPC2Msg msg;
		msg.SetMsgID(ZNPC2MSG_CLEARFIRSTEVENT);
		if (m_instantID > 0)
		{
			msg.par1 = 1;
			msg.par2 = m_instantID;
		}
		else
		{
			msg.par1 = 0;
		}
		g_npcSvr.SendMsg(0, 0, &msg);
		for (std::vector<int>::iterator it = m_initList.begin(); it != m_initList.end(); ++it)
		{
			CZNPC2Msg msg;
			msg.SetMsgID(ZNPC2MSG_CALLEVENT);
			msg.par1 = 1;
			g_npcSvr.SendMsg(0, *it, &msg);
		}
		m_initList.clear();
		std::set<std::string>::iterator i = g_npcSvr.m_cmdothernpcNames.begin();
		std::set<std::string>::iterator end = g_npcSvr.m_cmdothernpcNames.end();
		for (; i != end; ++i)
		{
			if (g_npcSvr.m_npcNames.count(*i) > 1)
			{
				char buf[256];
				sprintf_s(buf, sizeof(buf), "find a npc whose name is \"%s\" and is not the target of cmdothernpc. rename!\n", (*i).c_str());
			}
		}
		g_npcSvr.m_npcNames.clear();
		g_npcSvr.m_cmdothernpcNames.clear();
	}
	else if (m_OnInit)
	{
		m_npc->m_OnInit = true;
	}
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc != NULL)
		pc->m_dynamicNpc.ClearInUse(m_npcId);
}

// Stop() without the messages (0x25) to the NPCs of m_initList, for an instant map that ends (base 0x5d5f4e)
// OFFSET: 0x007361BE
// FUNCTION: fn_20715
void CNpcEvent::StopDungern()
{
	if (m_dialogFlag)
	{
		FuncCloseDialog(0);
		m_dialogFlag = false;
	}
	ReleaseItemMove();  // ASB6 0x656ac5, as in Stop
	if (m_isDisableItemMove)
	{
		FuncEnableItemMove();
		m_isDisableItemMove = false;
	}
	m_binBuf = 0;
	if (m_pcId != 0)
		CCharacterMgr::GetObj()->SendMsg(0, m_pcId, CM_CLEAR_EVENT, 0, 0, 0, MSGpar::CVar());
	if (m_npcId == 0)
	{
		CZNPC2Msg msg;
		msg.SetMsgID(ZNPC2MSG_CLEARFIRSTEVENT);
		if (m_instantID > 0)
		{
			msg.par1 = 1;
			msg.par2 = m_instantID;
		}
		else
		{
			msg.par1 = 0;
		}
		g_npcSvr.SendMsg(0, 0, &msg);
		m_initList.clear();
		std::set<std::string>::iterator i = g_npcSvr.m_cmdothernpcNames.begin();
		std::set<std::string>::iterator end = g_npcSvr.m_cmdothernpcNames.end();
		for (; i != end; ++i)
		{
			if (g_npcSvr.m_npcNames.count(*i) > 1)
			{
				char buf[256];
				sprintf_s(buf, sizeof(buf), "find a npc whose name is \"%s\" and is not the target of cmdothernpc. rename!\n", (*i).c_str());
			}
		}
		g_npcSvr.m_npcNames.clear();
		g_npcSvr.m_cmdothernpcNames.clear();
	}
	else if (m_OnInit)
	{
		m_npc->m_OnInit = true;
	}
}

// OFFSET: 0x00725E24
// FUNCTION: fn_20339
void CNpcEvent::Answer(int in_Value, int in_Kind)
{
	// written from the base build: the progress bar texts, BanPlayer on a mismatch or a bad answer, and the
	// cancel paths that still reset the wait state
	EventLog("Answer %d %d\n", in_Value, in_Kind);
	if (m_waitType != in_Value)
	{
		if (m_waitType == 8)
		{
			Stop();
			CCharacterMgr::GetObj()->SendMsg(0, m_pcId, CM_PROGRESSBAR_CANCEL, 0, 0, 0, MSGpar::CVar());
			EventLog("progress cancel \n");
		}
		else
		{
			Stop();
			EventLog("Mismatch Answer. m_waitType[%d] Answer(%d, %d)\n", m_waitType, in_Value, in_Kind);
			m_error = 1;
			BanPlayer();
		}
		return;
	}
	if (m_waitType == 5)
	{
		m_input = in_Kind;
		if (in_Kind < m_min)
		{
			EventLog("dlgwrite :%d < %d\n", in_Kind, m_min);
			m_error = 1;
		}
		else if (in_Kind > m_max)
		{
			EventLog("dlgwrite :%d > %d\n", in_Kind, m_max);
			m_error = 1;
		}
		else
		{
			EventLog("dlgwrite :%d\n", in_Kind);
		}
	}
	else if (m_waitType == 7)
	{
		if (in_Kind != -1)
		{
			m_inputstr = (char*)in_Kind;
			EventLog("dlgwritestr :%s\n", (char*)in_Kind);
		}
	}
	else
	{
		switch (m_waitType)
		{
		case 1:
			EventLog("answer:next\n");
			break;
		case 2:
			if (in_Kind == 0xff)
			{
				Stop();
				EventLog("choosemenu cancel button \n");
				return;
			}
			if (in_Kind > m_nParamSize || in_Kind <= 0)
			{
				EventLog("over choosemenu select number\n");
				Stop();
				m_error = 1;
				BanPlayer();
				return;
			}
			EventLog("menu answer:%d\n", in_Kind);
			m_varMap->data["$case"] = in_Kind;
			break;
		case 4:
			if (in_Kind == 3)
			{
				EventLog("get:ok\n");
			}
			else
			{
				EventLog("get:cancel\n");
				Stop();
				m_error = 1;
			}
			break;
		case 6:
			m_dialogFlag = false;
			EventLog("answer:close\n");
			break;
		case 8:
			if ((int)time(0) < m_waitTime - 5)
			{
				EventLog("progress anser early arrival\n");
				Stop();
				m_error = 1;
				BanPlayer();
			}
			else
			{
				EventLog("progress\n");
			}
			break;
		}
	}
	m_waitTime = 0;
	m_waitType = 0;
}

// the name is ours: the original evaluates these arguments before it pushes any, so the call of GetNum is inlined
static inline int GetParmNum(ParmQ& parm, int index)
{
	return parm[index].GetNum();
}

// the flag that FuncNpc and FuncMDungeon_Npc take
#define IS_2010 false
// the number of a script function (and the flag that FuncNpc takes): the later zones' and the 2005 zone's
#define FUNC_NO(in_later, in_2005) in_later

// OFFSET: 0x00735C28
// FUNCTION: fn_20700
bool CNpcEvent::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	ret = 0;
	switch (func)
	{
	case FUNC_NO(0x93, 0x1):
		if (!CheckFixedVarNum(parm, 1))
			break;
		return FuncTrace(parm[0].GetStr());
	case SF_error:
		if (CheckFixedVarNum(parm, 0))
			return FuncError(ret);
		break;
	case SF_rand:
		return CScriptEventHandler::OnFunc(func, parm, ret);
	case SF_lot:
		if (CheckFixedVarNum(parm, 2))
			return FuncLot(GetParmNum(parm, 0), GetParmNum(parm, 1), ret);
		break;
	}
	if (m_npcId != 0)
		return DefaultNpcFunc(func, parm, ret);
	return GlobalFunc(func, parm, ret);
}

#define NUM(i) parm[i].GetNum()
#define STR(i) parm[i].GetStr()
#define CHECK(n) if (!CheckFixedVarNum(parm, n)) return false

// OFFSET: 0x007260C8
// FUNCTION: fn_20342
bool CNpcEvent::DefaultNpcFunc(int func, ParmQ& parm, TokenData& ret)
{
	switch (func)
	{
	case FUNC_NO(0xb9, 0x6d):
		if (CheckFixedVarNum(parm, 1))
			return FuncDialog(parm[0], 0);
		return false;
	case FUNC_NO(0xbc, 0x70):
		CHECK(1);
		return FuncDialog(parm[0], 0);
	case FUNC_NO(0xa3, 0x11):
	case FUNC_NO(0xa5, 0x13):
	case FUNC_NO(0xa6, 0x14):
	case FUNC_NO(0xa7, 0x15):
	case FUNC_NO(0xa9, 0x17):
	case FUNC_NO(0xaa, 0x18):
	case FUNC_NO(0xaf, 0x1d):
	case FUNC_NO(0xb0, 0x1e):
	case FUNC_NO(0xb1, 0x65):
	case FUNC_NO(0xb2, 0x66):
	case FUNC_NO(0xb3, 0x67):
	case FUNC_NO(0xb4, 0x68):
	case FUNC_NO(0xb5, 0x69):
	case FUNC_NO(0xb6, 0x6a):
	case FUNC_NO(0xb7, 0x6b):
	case FUNC_NO(0xba, 0x6e):
	case FUNC_NO(0x10b, 0xc1):
		return false;
	case FUNC_NO(0xc3, 0x79):
		return FuncWaitDialog(0);
	case FUNC_NO(0xc4, 0x7a):
		return FuncCloseDialog(0);
	case FUNC_NO(0xbb, 0x6f):
		CHECK(3);
		return FuncMapMove(parm[0], parm[1], parm[2]);
	case FUNC_NO(0xbd, 0x71):
	case FUNC_NO(0xfc, 0xb2):
		if (parm.size() < 1)
			break;
		{
			std::string menu = "";
			for (ParmQ::iterator i = parm.begin(); i != parm.end(); ++i) {
				if ((*i).IsStr()) {
					menu.append((*i).GetStr());
					menu += ':';
				}
			}
			m_nParamSize = (int)parm.size() - 1;
			return FuncMenu(menu.c_str(), func == FUNC_NO(0xfc, 0xb2));
		}
	case FUNC_NO(0x94, 0x2):
		CHECK(1);
		return FuncVar(parm[0], ret);
	case FUNC_NO(0x95, 0x3):
		CHECK(1);
		return FuncLV(STR(0), ret);
	case FUNC_NO(0x96, 0x4):
		return FuncNpcV(STR(0), parm[1], ret);
	case FUNC_NO(0x97, 0x5):
		return FuncIncLocalVar(STR(0), parm[1]);
	case FUNC_NO(0x98, 0x6):
		return FuncDecLocalVar(STR(0), parm[1]);
	case FUNC_NO(0x99, 0x7):
		return FuncSetLocalVar(STR(0), parm[1]);
	case FUNC_NO(0x9a, 0x8):
		return FuncGetEquipIsIdentify(parm[0], ret);
	case FUNC_NO(0x9b, 0x9):
		return FuncGetEquipRefineryCnt(parm[0], ret);
	case FUNC_NO(0x9c, 0xa):
		return FuncGetEquipPercentRefinery(parm[0], ret, false);
	case FUNC_NO(0x9d, 0xb):
		return FuncGetEquipRefineryCost(parm[0], ret);
	case FUNC_NO(0x9e, 0xc):
		return FuncGetEquipIsSuccessRefinery(parm[0], ret, false);
	case FUNC_NO(0xa1, 0xf):
		return FuncGetEquipWeaponLv(parm[0], ret);
	case FUNC_NO(0xa2, 0x10):
		return FuncGetEquipIsEnableRef(parm[0], ret);
	case FUNC_NO(0xe2, 0x98):
		return FuncInitTimer();
	case FUNC_NO(0xbe, 0x72):
		CHECK(1);
		return FuncGetMoney(parm[0]);
	case FUNC_NO(0xbf, 0x73):
		CHECK(1);
		return FuncDropMoney(parm[0], ret);
	case FUNC_NO(0xc2, 0x76):
		CHECK(2);
		return FuncSetItem(parm[0], parm[1]);
	case FUNC_NO(0xc0, 0x74):
		CHECK(2);
		return FuncGetItem(parm[0], parm[1]);
	case FUNC_NO(0xc1, 0x75):
		CHECK(2);
		return FuncDropItem(parm[0], parm[1]);
	case FUNC_NO(0x4, 0x77):
		CHECK(2);
		return FuncInc(parm[0], parm[1]);
	case FUNC_NO(0x5, 0x78):
		CHECK(2);
		return FuncDec(parm[0], parm[1]);
	case FUNC_NO(0xc5, 0x7b):
		return FuncHeal(5, 100);
	case FUNC_NO(0xc6, 0x7c):
		return FuncHeal(7, 100);
	case FUNC_NO(0xc7, 0x7d):
		CHECK(1);
		return FuncHeal(5, parm[0]);
	case FUNC_NO(0xc8, 0x7e):
		CHECK(1);
		return FuncHeal(7, parm[0]);
	case FUNC_NO(0xc9, 0x7f):
		return FuncHeal(0x1a, 100);
	case FUNC_NO(0xca, 0x80):
		return FuncHeal(0x1b, 100);
	case FUNC_NO(0xcb, 0x81):
		return FuncHeal(0x1c, 100);
	case FUNC_NO(0xcc, 0x82):
		return FuncHeal(0x1d, 100);
	case FUNC_NO(0xcd, 0x83):
		return FuncHeal(0x1e, 100);
	case FUNC_NO(0xce, 0x84):
		return FuncHeal(0x1f, 100);
	case FUNC_NO(0xd2, 0x88):
		CHECK(4);
		return FuncExchangeItem(parm[0], parm[1], parm[2], parm[3]);
	case FUNC_NO(0xd1, 0x87):
		CHECK(1);
		return FuncJobChange(parm[0]);
	case FUNC_NO(0xd4, 0x8a):
		CHECK(3);
		return FuncCheckPoint(parm[0], parm[1], parm[2]);
	case FUNC_NO(0xd6, 0x8c):
		CHECK(1);
		return FuncCart(parm[0]);
	case FUNC_NO(0xd7, 0x8d):
		return FuncDlgWrite(parm[0], parm[1]);
	case FUNC_NO(0xd5, 0x8b):
		return FuncStore();
	case FUNC_NO(0xdb, 0x91):
		return FuncNude();
	case FUNC_NO(0xcf, 0x85):
		CHECK(1);
		return FuncRegSellItem(parm[0]);
	case FUNC_NO(0xda, 0x90):
		return FuncCompass(parm[0], parm[1], parm[2], parm[3], parm[4]);
	case FUNC_NO(0xd8, 0x8e):
		return FuncInput(ret);
	case FUNC_NO(0xdd, 0x93):
		CHECK(2);
		return FuncChangePallete(parm[0], parm[1]);
	case FUNC_NO(0xde, 0x94):
		{
			int a5 = 0;
			int a6 = 0;
			int a7 = 1;
			if (parm.size() > 5)
				a5 = parm[5];
			if (parm.size() > 6)
				a6 = parm[6];
			if (parm.size() > 7)
				a7 = parm[7];
			bool b8 = false;
			if (parm.size() > 8 && NUM(8) > 0)
				b8 = true;
			return FuncCallMonster(STR(0), parm[1], STR(2), parm[3], parm[4], a5, a6, a7, b8);
		}
	case FUNC_NO(0xe0, 0x96):
		CHECK(2);
		return FuncOtherNpcCmd(STR(0), STR(1));
	case FUNC_NO(0xe1, 0x97):
		CHECK(2);
		return FuncStrLocalVar(parm[0], STR(1));
	case FUNC_NO(0xe3, 0x99):
		CHECK(1);
		return FuncSetArenaEventSize(parm[0]);
	case FUNC_NO(0xe4, 0x9a):
		CHECK(2);
		return FuncMakeWaitingRoom(STR(0), parm[1]);
	case FUNC_NO(0xe5, 0x9b):
		return FuncEnableArena();
	case FUNC_NO(0xe6, 0x9c):
		return FuncDisableArena();
	case FUNC_NO(0xe7, 0x9d):
		CHECK(3);
		return FuncWarpWaitingPcToArena(STR(0), parm[1], parm[2]);
	case FUNC_NO(0xe8, 0x9e):
		return FuncResetMyMob();
	case FUNC_NO(0xe9, 0x9f):
		CHECK(3);
		return FuncWarpAllPcInTheMap(STR(0), parm[1], parm[2]);
	case FUNC_NO(0xea, 0xa0):
		CHECK(1);
		return FuncBroadcastInTheMap(STR(0));
	case FUNC_NO(0xeb, 0xa1):
		{
			CNpc* npc = m_npcMgr->Get(m_npcId);
			if (npc != NULL) {
				npc->PauseTimer();
				EventLog("PauseTimer\n");
				return true;
			}
			EventLog("PauseTimer failed %s\n", m_npc->m_name.c_str());
			return false;
		}
	case SF_SavePosition:
	case SF_MovotoSavePosition:
		return true;
	case FUNC_NO(0xec, 0xa2):
		CHECK(2);
		return FuncAddNpcTimer(STR(0), parm[1]);
	case FUNC_NO(0xed, 0xa3):
		CHECK(2);
		return FuncSubNpcTimer(STR(0), parm[1]);
	case FUNC_NO(0xee, 0xa4):
		CHECK(1);
		return FuncEnableNpc(STR(0));
	case FUNC_NO(0xef, 0xa5):
		CHECK(1);
		return FuncDisableNpc(STR(0));
	case FUNC_NO(0xf0, 0xa6):
		CHECK(6);
		return FuncCallNpc(STR(0), parm[1], STR(2), parm[3], parm[4], parm[5]);
	case FUNC_NO(0xf1, 0xa7):
		CHECK(1);
		return FuncSetFeeZeny(parm[0]);
	case FUNC_NO(0xf2, 0xa8):
		CHECK(1);
		return FuncSetFeeItem(parm[0], parm[1]);
	case FUNC_NO(0xf3, 0xa9):
		CHECK(2);
		return FuncSetReqLevel(parm[0], parm[1]);
	case FUNC_NO(0xf4, 0xaa):
		CHECK(1);
		return FuncSetTexJob(parm[0]);
	case FUNC_NO(0xf5, 0xab):
		return HoldItemMove();
	case FUNC_NO(0xf6, 0xac):
		return ReleaseItemMove();
	case FUNC_NO(0xf7, 0xad):
		CHECK(1);
		return FuncSuccessRefItem(parm[0]);
	case FUNC_NO(0xf8, 0xae):
		CHECK(1);
		return FuncFailedRefItem(parm[0]);
	case FUNC_NO(0xfa, 0xb0):
		return FuncResetStat();
	case FUNC_NO(0xae, 0x1c):
		CHECK(1);
		return FuncGetPcCount(STR(0), ret);
	case FUNC_NO(0xfd, 0xb3):
		CHECK(1);
		return FuncShowDigit(NUM(0));
	case FUNC_NO(0xfe, 0xb4):
		CHECK(2);
		return FuncEnableSkill(NUM(0), NUM(1));
	case FUNC_NO(0xff, 0xb5):
		CHECK(1);
		return FuncDisableSkill(NUM(0));
	case FUNC_NO(0x100, 0xb6):
		CHECK(2);
		return FuncSetParameter(NUM(0), NUM(1));
	case FUNC_NO(0x101, 0xb7):
		CHECK(2);
		return FuncEmotion(STR(0), NUM(1));
	case FUNC_NO(0x102, 0xb8):
		CHECK(2);
		return FuncChangeSpr(STR(0), NUM(1));
	case FUNC_NO(0x103, 0xb9):
		CHECK(1);
		return FuncGetEquipCount(NUM(0), ret);
	case FUNC_NO(0x104, 0xba):
		CHECK(1);
		return FuncAgitGet(NULL, NUM(0), ret);
	case FUNC_NO(0x105, 0xbb):
		CHECK(2);
		return FuncAgitGet(STR(0), NUM(1), ret);
	case FUNC_NO(0x106, 0xbc):
		CHECK(2);
		return FuncAgitSet(NUM(0), NUM(1));
	case FUNC_NO(0x107, 0xbd):
		CHECK(3);
		return FuncAgitFunc(NUM(0), NUM(1), NUM(2));
	case FUNC_NO(0x108, 0xbe):
		CHECK(2);
		return FuncAgitNpcGet(NUM(0), NUM(1), ret);
	case FUNC_NO(0x109, 0xbf):
		CHECK(3);
		return FuncAgitNpcSet(NUM(0), NUM(1), NUM(2));
	case FUNC_NO(0x10a, 0xc0):
		CHECK(1);
		return FuncIsGuildMaster(NUM(0), ret);
	case FUNC_NO(0x10c, 0xc2):
		CHECK(1);
		return FuncAgitRegister(STR(0));
	case FUNC_NO(0x10d, 0xc3):
		CHECK(6);
		return FuncBroadcast(false, STR(0), NUM(1), NUM(2), NUM(3), NUM(4), STR(5));
	case FUNC_NO(0x10f, 0xc5):
		CHECK(4);
		return FuncSound(parm[0], parm[1], parm[2], parm[3]);
	case FUNC_NO(0x110, 0xc6):
		return FuncDlgWriteStr(0);
	case FUNC_NO(0x111, 0xc7):
		return FuncGetDamagedItemNum(ret);
	case FUNC_NO(0x112, 0xc8):
		return FuncRepairDamagedItem();
	case FUNC_NO(0x113, 0xc9):
		if (!CheckFixedVarNum(parm, 1)) {
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 0x478, "SavePPL Parameter Error!!!");
			return false;
		}
		return FuncSavePPL(parm[0]);
	case FUNC_NO(0x114, 0xca):
		CHECK(1);
		return FuncAgitEmblemFlag(STR(0));
	case FUNC_NO(0x115, 0xcb):
		CHECK(1);
		return FuncHeal(5, -(int)parm[0]);
	case FUNC_NO(0x116, 0xcc):
		CHECK(1);
		return FuncHeal(7, -(int)parm[0]);
	case FUNC_NO(0x117, 0xcd):
		CHECK(1);
		return FuncChangeEXP(parm[0]);
	case FUNC_NO(0x118, 0xce):
		CHECK(1);
		return FuncChangeEXP(-(int)parm[0]);
	case FUNC_NO(0x119, 0xcf):
		return FuncServerTime(ret);
	case FUNC_NO(0x11a, 0xd0):
		CHECK(1);
		return FuncGetLocalVarName(parm[0], ret);
	case FUNC_NO(0x11b, 0xd1):
		return FuncGetMarried(ret);
	case FUNC_NO(0x11d, 0xd3):
		return FuncGetGuildName(ret);
	case FUNC_NO(0x11c, 0xd2):
		CHECK(1);
		return FuncCountDown(parm[0]);
	case FUNC_NO(0x11e, 0xd4):
		return FuncGetNeighborPcNumber(parm[0], ret);
	case FUNC_NO(0x11f, 0xd5):
		CHECK(2);
		return FuncGetNamedItem(parm[0], parm[1]);
	case FUNC_NO(0x120, 0xd6):
		CHECK(2);
		return FuncDropNamedItem(parm[0], parm[1]);
	case FUNC_NO(0x121, 0xd7):
		CHECK(1);
		return FuncGetCountOfMyNameItem(parm[0], ret);
	case FUNC_NO(0x122, 0xd8):
		CHECK(1);
		return FuncChangeHairStyle(parm[0]);
	case FUNC_NO(0x123, 0xd9):
		CHECK(2);
		return FuncShowEffect(parm[0], parm[1]);
	case FUNC_NO(0x124, 0xda):
		CHECK(1);
		return FuncFalcon(parm[0]);
	case FUNC_NO(0x125, 0xdb):
		CHECK(1);
		return FuncPeco(parm[0]);
	case FUNC_NO(0x126, 0xdc):
		CHECK(2);
		return FuncCheckMaxWeight(parm[0], parm[1], ret);
	case FUNC_NO(0x127, 0xdd):
		CHECK(2);
		return FuncCheckMaxCount(parm[0], parm[1], ret);
	case FUNC_NO(0x128, 0xde):
		CHECK(1);
		return FuncCheckMaxZeny(parm[0], ret);
	case FUNC_NO(0x129, 0xdf):
		CHECK(1);
		return FuncMGetEventZenyName(parm[0], ret);
	case FUNC_NO(0x12a, 0xe0):
		CHECK(1);
		return FuncMGetEventItemName(parm[0], ret);
	case FUNC_NO(0x12b, 0xe1):
		CHECK(1);
		return FuncMGetEventZeny(parm[0], ret);
	case FUNC_NO(0x12c, 0xe2):
		CHECK(1);
		return FuncMGetEventItem(parm[0], ret);
	case FUNC_NO(0x12d, 0xe3):
		CHECK(1);
		return FuncCreateGuild(STR(0));
	case FUNC_NO(0x12e, 0xe4):
		CHECK(2);
		return FuncCreateGlobalVar(STR(0), parm[1]);
	case FUNC_NO(0x12f, 0xe5):
		CHECK(1);
		return FuncGetGlobalVar(STR(0), ret);
	case FUNC_NO(0x130, 0xe6):
		CHECK(2);
		return FuncSetGlobalVar(STR(0), parm[1]);
	case FUNC_NO(0x131, 0xe7):
		CHECK(2);
		return FuncStrCmp(STR(0), STR(1), ret);
	case FUNC_NO(0x132, 0xe8):
		CHECK(2);
		return FuncStrStr(STR(0), STR(1), ret);
	case FUNC_NO(0x133, 0xe9):
		return FuncUpgradeGuildLevel();
	case FUNC_NO(0x134, 0xea):
		CHECK(2);
		return FuncCreateGlobalStr(STR(0), STR(1));
	case FUNC_NO(0x135, 0xeb):
		CHECK(1);
		return FuncGetGlobalStr(STR(0), ret);
	case FUNC_NO(0x136, 0xec):
		CHECK(2);
		return FuncSetGlobalStr(STR(0), STR(1));
	case FUNC_NO(0x137, 0xed):
		return FuncDivorce();
	case FUNC_NO(0x138, 0xee):
		return FuncPEventGet(ret);
	case FUNC_NO(0x139, 0xef):
		CHECK(1);
		return FuncPEventAdd(NUM(0), ret);
	case FUNC_NO(0x13a, 0xf0):
		CHECK(1);
		return FuncPEventDel(NUM(0), ret);
	case FUNC_NO(0x13b, 0xf1):
		return FuncPCDataMoveToPVP();
	case FUNC_NO(0x13e, 0xf4):
		CHECK(1);
		return FuncMGetEventItemID(parm[0], ret);
	case FUNC_NO(0x13f, 0xf5):
		CHECK(1);
		return FuncGetJobExp(parm[0]);
	case FUNC_NO(0x140, 0xf6):
		CHECK(1);
		return FuncDropJobExp(parm[0]);
	case FUNC_NO(0x141, 0xf7):
		CHECK(1);
		return FuncChkSkill(parm[0], ret);
	case FUNC_NO(0x142, 0xf8):
		CHECK(2);
		return FuncGetBodyState(parm[0], parm[1]);
	case FUNC_NO(0x143, 0xf9):
		CHECK(2);
		return FuncGetHealthState(parm[0], parm[1]);
	case FUNC_NO(0x144, 0xfa):
		CHECK(4);
		return FuncUseSkillToPC(parm[0], parm[1], parm[2], parm[3]);
	case FUNC_NO(0x145, 0xfb):
		return FuncIsBaby(ret);
	case FUNC_NO(0x146, 0xfc):
		CHECK(1);
		return FuncGetLotto(parm[0], ret);
	case FUNC_NO(0x147, 0xfd):
		CHECK(6);
		return FuncSetLotto(parm[0], parm[1], parm[2], parm[3], parm[4], parm[5]);
	case FUNC_NO(0x148, 0xfe):
		return FuncInitLotto();
	case FUNC_NO(0x149, 0xff):
		return FuncOpenAuction();
	case FUNC_NO(0x14a, 0x100):
		return FuncOpenMailing();
	case FUNC_NO(0x14b, 0x101):
		CHECK(1);
		return FuncStripPC(parm[0]);
	case FUNC_NO(0x14c, 0x102):
		CHECK(2);
		return FuncPushPC(parm[0], parm[1]);
	case FUNC_NO(0x14d, 0x103):
		CHECK(4);
		return FuncItemDown(parm[0], parm[1], parm[2], parm[3]);
	case FUNC_NO(0x14e, 0x104):
		CHECK(2);
		return FuncSetNumArray(parm[0], parm[1]);
	case FUNC_NO(0x14f, 0x105):
		CHECK(1);
		return FuncGetNumArray(parm[0], ret);
	case FUNC_NO(0x150, 0x106):
		CHECK(2);
		return FuncShuffleNumbers(parm[0], parm[1]);
	case FUNC_NO(0x151, 0x107):
		return FuncPartyName(ret);
	case FUNC_NO(0x152, 0x108):
		CHECK(2);
		return FuncChangeSpeed(parm[0], parm[1]);
	case SF_IsSiegeTime:
		return FuncIsSiegeTime(ret);
	case SF_ConsumeSpecialItem:
		CHECK(1);
		return FuncConsumeSpecialItem(parm[0]);
	case SF_SetItemPartyInMap:
		CHECK(2);
		return FuncSetItemPartyInMap(parm[0], parm[1]);
	case SF_IsHuntingListFull:
		return FuncIsHuntingListFull(ret);
	case SF_FindHuntingList:
		CHECK(1);
		return FuncFindHuntingList(parm[0], ret);
	case SF_AddHuntingList:
		CHECK(1);
		return FuncAddHuntingList(parm[0]);
	case SF_DeleteHuntingList:
		CHECK(1);
		return FuncDeleteHuntingList(parm[0]);
	case SF_DisplayHuntingList:
		return FuncDisplayHuntingList(ret);
	case SF_DisplayHuntingList2:
		return FuncDisplayHuntingList2(ret);
	case SF_SetHuntingList:
		CHECK(2);
		return FuncSetHuntingList(parm[0], parm[1]);
	case SF_ClearHuntingList:
		return FuncClearHuntingList();
	case SF_IsTimeListFull:
		return FuncIsTimeListFull(ret);
	case SF_FindTimeList:
		CHECK(1);
		return FuncFindTimeList(parm[0], ret);
	case SF_AddTimeList:
		CHECK(1);
		return FuncAddTimeList(parm[0]);
	case SF_DeleteTimeList:
		CHECK(1);
		return FuncDeleteTimeList(parm[0]);
	case SF_DisplayTimeList:
		return FuncDisplayTimeList(ret);
	case SF_SetTimeList:
		CHECK(2);
		return FuncSetTimeList(parm[0], parm[1]);
	case SF_ClearTimeList:
		return FuncClearTimeList();
	case SF_ChangeCellType:
		CHECK(3);
		return FuncChangeCellType(parm[0], parm[1], parm[2]);
	case SF_GetCellType:
		CHECK(2);
		return FuncGetCellType(parm[0], parm[1], ret);
	case SF_CashShop:
		CHECK(1);
		return FuncCashItem(STR(0));
	case SF_GetPayType:
		return FuncGetPayType(ret);
	// base has no break after these two: area runs into state, and state into the pet egg's argument check
	case SF_GetConnectionArea:
		FuncGetConnectionArea(ret);
	case SF_GetConnectionState:
		FuncGetConnectionState(ret);
	case SF_GetPetEgg:
		CHECK(1);
		FuncGetPetEgg(NUM(0));
		break;
	case SF_dialog2:
		CHECK(2);
		return FuncDialog2(parm[0], parm[1], 0);
	case SF_wait2:
		CHECK(1);
		return FuncWaitDialog2(parm[0], 0);
	case SF_getitem2:
		CHECK(4);
		return FuncGetItem2(parm[0], parm[1], parm[2], parm[3]);
	case SF_getarenaeventsize:
		return FuncGetArenaEventSize(ret);
	case SF_GetMarried2:
		CHECK(1);
		return FuncGetMarried2(parm[0], ret);
	case SF_SetPlayerBody:
		CHECK(1);
		return FuncSetPlayerBody(parm[0]);
	case SF_UseHuntingList:
		return FUNCUseHuntingList(ret);
	case SF_CheckHuntingList:
		CHECK(1);
		return FUNCCheckHuntingList(parm[0], ret);
	case SF_Refinery:
		return FuncRefinery(parm[0], ret);
	case SF_ReLoadMobileEvent:
		return FuncRelaodMobileEvent();
	case SF_SetTempTime:
		return FuncSetTempTime(parm[0]);
	case SF_ElapseTempTime:
		return FuncElapseTempTime(parm[0], ret);
	case SF_GetInventoryRemainCount:
		CHECK(2);
		return FuncGetInventoryRemainCount(parm[0], parm[1], ret);
	case SF_setquest:
		CHECK(1);
		return FuncSetQuest(parm[0]);
	case SF_completequest:
		CHECK(1);
		return FuncComplateQuest(parm[0]);
	case SF_erasequest:
		CHECK(1);
		return FuncEraseQuest(parm[0]);
	case SF_checkquest_hunting:
		CHECK(1);
		return FuncCheckQuest_Hunting(parm[0], ret);
	case SF_checkquest_playtime:
		CHECK(1);
		return FuncCheckQuest_PlayTime(parm[0], ret);
	case SF_isbegin_quest:
		CHECK(1);
		return FuncIsBeginQuest(parm[0], ret);
	case SF_changequest:
		CHECK(2);
		return FuncChangQuest(parm[0], parm[1]);
	case SF_completequest_between:
		CHECK(2);
		return FuncCompleteQuest_Between(parm[0], parm[1]);
	case SF_recall_completequest:
		CHECK(1);
		return FuncRecall_CompleteQuest(parm[0]);
	case SF_DataMoveTo_Sakray:
		return FuncPCDataMoveTo_Sakray();
	case SF_callguardian:
		CHECK(5);
		return FuncCallGuardian(STR(0), parm[1], STR(2), parm[3], parm[4]);
	case SF_CampCode:
		CHECK(3);
		return FuncCampCode(STR(0), NUM(1), NUM(2));
	case SF_GetCampCode:
		return FuncGetCampCode(ret);
	case SF_CallCampMob:
		CHECK(5);
		return FuncCallCampMob(NUM(0), NUM(1), NUM(2), STR(3), STR(4));
	case SF_SetRP2:
		CHECK(2);
		return FuncSetRP2(NUM(0), NUM(1));
	case SF_MassSetRP2:
		CHECK(3);
		return FuncMassSetRP2(STR(0), NUM(1), NUM(2));
	case SF_PlayerToRP:
		return FuncPlayerToRP(parm[0]);
	case SF_PlusCampPoint:
		CHECK(2);
		return FuncUpdateCampPoint(STR(0), parm[1]);
	case SF_MinusCampPoint:
		CHECK(2);
		return FuncUpdateCampPoint(STR(0), -(int)parm[1]);
	case SF_GetCampPoint:
		return FuncGetCampPoint(STR(0), ret);
	case SF_ResetCampPoint:
		return FuncResetCampPoint();
	case SF_GetLastSiegeMsg:
		CHECK(1);
		return FuncGetLastSiegeMsg(STR(0), ret);
	case SF_MD_Subscription:
		return FuncMdungeon_Subscription(parm[0], ret);
	case SF_MD_Enter:
		return FuncMdungeon_Enter(parm[0], ret);
	case SF_MD_Exist:
		CHECK(1);
		return FuncMDExist(parm[0], ret);
	case SF_MD_List:
		return FuncMdungeon_List(STR(0), STR(1), STR(2));
	case SF_MD_Destroy:
		return FuncMdungeon_Destroy(STR(0));
	case SF_MD_OpenState:
		return FuncMdungeon_OpenState(NUM(0), ret);
	case SF_CheckSiegeTime:
		CHECK(1);
		return FuncCheckSiegeTime(parm[0], ret);
	case SF_GetMDNpcName:
		CHECK(1);
		return FuncMDungeon_NpcName(parm[0], ret);
	case SF_GetMDMapName:
		CHECK(1);
		return FuncMDungeon_MapName(parm[0], ret);
	case SF_Mymobskilluse:
		CHECK(5);
		return FuncMyMobSkillUse(parm[0], parm[1], parm[2], parm[3], parm[4]);
	case SF_WhereMymobX:
		CHECK(1);
		return FuncWhereMyMob_X(parm[0], ret);
	case SF_WhereMymobY:
		CHECK(1);
		return FuncWhereMyMob_Y(parm[0], ret);
	case SF_WideMobskilluse:
		CHECK(7);
		return FuncWideMobSkillUse(parm[0], parm[1], parm[2], parm[3], parm[4], parm[5], parm[6]);
	case SF_WideMobskilluse2:
		{
			CHECK(8);
			MSG_TYPE7_EIGHTWORD par;
			par.xPos = parm[0];
			par.yPos = parm[1];
			par.range = parm[2];
			par.mobName = STR(3);
			par.skill = parm[4];
			par.level = parm[5];
			par.time = parm[6];
			par.chatNo = parm[7];
			return FuncWideMobSkillUse2(&par);
		}
	case SF_IsBender:
		return FuncIsBender(ret);
	case SF_GetNpcPosition:
		CHECK(2);
		return FuncGetNpcPosition(parm[0], ret);
	case SF_progress_bar:
		CHECK(2);
		return FuncProgressBar(parm[0], parm[1]);
	case SF_npcprogress_bar:
		CHECK(2);
		return FuncNpcProgressBar(parm[0], parm[1]);
	case SF_MercenaryCheck:
		return FuncMercenaryCheck(ret);
	case SF_MercenaryType:
		return FuncMercenaryType(ret);
	case SF_IsFreeServer:
		return FuncIsFreeServer(ret);
	case SF_check_partyjob:
		return FuncCheckPartyJob(ret);
	case SF_clearbuff:
		return FuncClearBuff();
	case SF_check_alive:
		CHECK(1);
		return FuncCheckAlive(parm[0], ret);
	case SF_kvm_start_alivecheck:
		return FuncKVMStartAliveCheck();
	case SF_pvprankcheck:
		return FuncPVPRankCheck(ret);
	case SF_kvm_npc_noti:
		CHECK(1);
		return FuncKvm_Npc_Noti(STR(0));
	case SF_GetItemSocket:
		CHECK(5);
		return FuncGetItemSocket(parm[0], parm[1], parm[2], parm[3], parm[4]);
	case SF_GetNonSlotItemSock:
		CHECK(5);
		return FuncGetNonSlotItemSocket(parm[0], parm[1], parm[2], parm[3], parm[4]);
	case SF_GetNonSlotItemSock2:
		CHECK(6);
		return FuncGetNonSlotItemSocket2(parm[0], parm[1], parm[2], parm[3], parm[4], parm[5]);
	case SF_GetMyMercenary:
		return FuncGetMyMercenary(ret);
	case SF_ErrorLog:
		CHECK(1);
		return FuncErrorLog(STR(0));
	case SF_IsMadogear:
		return FuncIsMadogear(ret);
	case SF_SetMadogear:
		CHECK(1);
		return FuncSetMadogear(STR(0));
	case SF_IsAllianceGuild:
		CHECK(1);
		return FuncIsAllianceGuild(parm[0], ret);
	case SF_OpenHour_SiegeMode:
		CHECK(2);
		return FuncOpenHour_SiegeMode(parm[0], parm[1], ret);
	case SF_SetBattleFieldMovePosition:
		CHECK(3);
		return FuncSetBattleFieldMovePosition(parm[0], parm[1], parm[2], parm[3]);
	case SF_GetEquipcompositionType:
		CHECK(2);
		return FuncGetEquipcompositionType(parm[0], parm[1], ret);
	case SF_GetEquipDBName:
		CHECK(1);
		return FuncGetEquipDBName(parm[0], ret);
	case SF_GetEquipcardID:
		CHECK(2);
		return FuncGetEquipcardID(parm[0], parm[1], ret);
	case SF_dropequipitem:
		CHECK(1);
		return Funcdropequipitem(parm[0]);
	case SF_getrefitem:
		CHECK(2);
		return Funcgetrefitem(parm[0], parm[1]);
	case SF_AddQuestInfo:
		return OnFUNC_ADDQUESTINFO(parm);
	case SF_AddQuestInfo2:
		return OnFUNC_ADDQUESTINFO2(parm);
	case SF_SetQuestJob:
		return OnFUNC_SETQUESTJOB(parm);
	case SF_SetQuestSex:
		return OnFUNC_SETQUESTSEX(parm);
	case SF_SetQuestLevel:
		return OnFUNC_SETQUESTLEVEL(parm);
	case SF_SetQuestJobLevel:
		return OnFUNC_SETQUESTJOBLEVEL(parm);
	case SF_SetQuestItem:
		return OnFUNC_SETQUESTITEM(parm);
	case SF_SetQuestHomunLevel:
		return OnFUNC_SETQUESTHOMUNLEVEL(parm);
	case SF_SetQuestHomunType:
		return OnFUNC_SETQUESTHOMUNTYPE(parm);
	case SF_SetQuestQuestItem:
		return OnFUNC_SETQUESTQUESTITEM(parm);
	case SF_SetQuestQuest:
		return OnFUNC_SETQUESQUEST(parm);
	case SF_AddQuestIDCondition:
		CHECK(1);
		return FuncAddQuestIDCondition(NUM(0));
	case SF_AddQuestIDCondition2:
		CHECK(4);
		return FuncAddQuestIDCondition2(parm[0], STR(1), parm[2], parm[3]);
	case SF_SetQuestConditionBegin:
		CHECK(3);
		return FuncSetQuestConditionBegin(parm[0], parm[1], parm[2]);
	case SF_SetQuestConditionEnd:
		return FuncSetQuestConditionEnd();
	case SF_SetQuestConditionJob:
		CHECK(1);
		return FuncSetQuestConditionJob(NUM(0));
	case SF_SetQuestConditionSex:
		CHECK(1);
		return FuncSetQuestConditionSex(parm[0]);
	case SF_SetQuestConditionLevel:
		CHECK(2);
		return FuncSetQuestConditionLevel(parm[0], parm[1]);
	case SF_SetQuestConditionItem:  // without a fourth argument the script compiler gives a 0
		CHECK(3);
		return FuncSetQuestConditionItem(parm[0], (int)parm[1], STR(2), (int)parm[3]);
	case SF_SetQuestConditionHomunLevel:
		CHECK(2);
		return FuncSetQuestConditionHomunLevel(parm[0], parm[1]);
	case SF_SetQuestConditiontHomunType:
		CHECK(1);
		return FuncSetQuestConditionHomunType(parm[0]);
	case SF_SetQuestConditionJobLevel:
		CHECK(2);
		return FuncSetQuestConditionJobLevel(parm[0], parm[1]);
	case SF_SetQuestConditionQuest:
		CHECK(2);
		return FuncSetQuestConditionQuest((int)parm[0], (int)parm[1]);
	case SF_TalkShow:
		CHECK(2);
		return FuncTalkShow(STR(0), STR(1));
	case SF_RentItem:
		CHECK(7);
		return FuncRentItem(parm[0], parm[1], parm[2], parm[3], parm[4], parm[5], parm[6]);
	case SF_GetMonsterHP:
		CHECK(1);
		return FuncGetMonsterHP(STR(0), ret);
	case SF_MonsterTalkShow:
		CHECK(2);
		return FuncMonsterTalkShow(STR(0), STR(1));
	case SF_JoinClan:
		return FuncJoinClan(ret);
	case SF_LeaveClan:
		return FuncLeaveClan(ret);
	case SF_SetClanMaster:
		return FuncSetClanMaster();
	case SF_ChkMyClan:
		return FuncChkMyClan(ret);
	case SF_PlayTimeGet:
		return FuncPlayTimeGet(ret);
	case SF_PlayTimeAttendedDayCntLoad:
		return FuncPlayTimeAttendedDayCntLoad(parm[0], parm[1]);
	case SF_PlayTimeAttendedDayCntGet:
		return FuncPlayTimeAttendedDayCntGet(ret);
	case SF_PlayTimeOriginDateGet:
		return FuncPlayTimeOriginDateGet(ret, parm[0], parm[1], parm[2]);
	case SF_SetMonsterHP:
		CHECK(2);
		return FuncSetMonsterHP(STR(0), parm[1], ret);
	case SF_ItemDown2:
		CHECK(8);
		return FuncItemDown2(parm[0], parm[1], parm[2], parm[3], parm[4], parm[5], parm[6], parm[7]);
	case SF_GetElapsedTimer:
		return FuncGetElapsedTimer(ret);
	case SF_IsEnableNpc:
		CHECK(1);
		return FuncIsEnableNpc(STR(0), ret);
	case SF_GetNpcMonster_X:
		CHECK(2);
		return FuncGetNpcMonsterX(STR(0), STR(1), ret);
	case SF_GetNpcMonster_Y:
		CHECK(2);
		return FuncGetNpcMonsterY(STR(0), STR(1), ret);
	case SF_DelayTime:
		CHECK(1);
		return FuncDelayTime(parm[0]);
	case SF_SetMonsterHP2:
		CHECK(3);
		return FuncSetMonsterHP2(STR(0), STR(1), parm[2], ret);
	case SF_GetRankingPoint:
		CHECK(1);
		return FuncGetRankingPoint(parm[0], ret);
	case SF_IncRankingPoint:
		CHECK(2);
		return FuncIncRankingPoint(parm[0], parm[1]);
	case SF_DecRankingPoint:
		CHECK(2);
		return FuncDecRankingPoint(parm[0], parm[1]);
	case SF_NPC_Montransform:
		CHECK(2);
		return FuncNpcMontransform(parm[0], parm[1]);
	case SF_PartyMapMove:
		CHECK(4);
		return FuncPartyMapMove(parm[0], STR(1), parm[2], parm[3]);
	case SF_SkillOrder:
		CHECK(6);
		return FuncSkillOrder(STR(0), parm[1], parm[2], parm[3], parm[4], parm[5]);
	case SF_ReducePCCafePlayTime:
		CHECK(1);
		return FuncReducePCCafePlayTime(parm[0], ret);
	case SF_GetPCCafePlayTime:
		return FuncGetPCCafePlayTime(ret);
	case SF_GoldPCCafePointGet:
		return FuncGoldPCCafePointGet(ret);
	case SF_GoldPCCafePointReduce:
		CHECK(1);
		return FuncGoldPCCafePointReduce(parm[0], ret);
	case SF_GetMEventItemName_V2:
		CHECK(1);
		return FuncGetMEventItemName_V2(parm[0], ret);
	case SF_GetNonSlotItemSock3:
		CHECK(6);
		return FuncGetNonSlotItemSocket3(parm[0], STR(1), parm[2], parm[3], parm[4], parm[5]);
	case SF_tradeitem:
		CHECK(2);
		return FuncTradeItem(parm[0], parm[1]);
	case SF_tradebuy:
		CHECK(1);
		return FuncTradeBuy(NUM(0));
	case SF_tradesell:
		return FuncTradeSell();
	case SF_GetCntTradeitem:
		return FuncGetCntTradeItem(parm[0], ret);
	case SF_ClearTradeitem:
		return FuncClearTradeItem(NUM(0));
	case SF_marketitem:
		CHECK(4);
		return FuncMarketItem(parm[0], parm[1], parm[2], parm[3]);
	case SF_market:
		CHECK(1);
		return FuncMarket(NUM(0));
	case SF_IsPermGuildStorage:
		return FuncIsPermGuildStorage();
	case SF_GetPermGuildStorage:
		return FuncGetPermGuildStorage(ret);
	case SF_SetRoDex:
		CHECK(4);
		return FuncSetRoDex(STR(0), STR(1), STR(2), NUM(3));
	case SF_AddItemInRoDex:
		CHECK(2);
		return FuncAddItemInRoDex(NUM(0), (short)NUM(1), parm.size() > 2 ? NUM(2) : 0, parm.size() > 3 ? NUM(3) : 0,
			parm.size() > 4 ? NUM(4) : 0, parm.size() > 5 ? NUM(5) : 0, parm.size() > 6 ? NUM(6) : 0);
	case SF_SendRoDex:
		return FuncSendRoDex();
	case SF_showmobhp:
		return FuncShowMobHP();
	case SF_SetCinematicNpc:
		CHECK(1);
		return FuncSetCinematicNpc(0 != NUM(0));
	case SF_ShowCinematicNpc:
		CHECK(2);
		return FuncShowCinematicNpc(STR(0), 0 != NUM(1));
	case SF_Talk2me:
		CHECK(2);
		return FuncTalk2me(STR(0), STR(1));
	case SF_separateCard:
		CHECK(2);
		return FuncSeparateCard(NUM(0), NUM(1));
	case SF_mergeCard:
		CHECK(3);
		return FuncMergeCard(NUM(0), NUM(1), NUM(2));
	case SF_ConsumePackageItem:
		CHECK(1);
		return FuncConsumePackageItem(NUM(0), ret);
	case SF_GetBabyDays:
		return FuncGetBabyDays(ret);
	case SF_BabyIndependence:
		return FuncBabyIndependence(true);
	case SF_BabyIndependence2:
		return FuncBabyIndependence(false);
	case SF_GetMyPar1:
		return FuncGetMyPar1(ret);
	case SF_GetMyPar2:
		return FuncGetMyPar2(ret);
	case SF_GetMyBaby:
		return FuncGetMyBaby(ret);
	case SF_GetNamedItem2:
		CHECK(2);
		return FuncGetNamedItem2(NUM(0), NUM(1));
	case SF_GetPartnerNamedItem:
		CHECK(1);
		return FuncGetPartnerNamedItem(NUM(0), ret);
	case SF_SetMonsterStat:
		CHECK(3);
		return FuncSetMonsterStat(STR(0), parm[1], parm[2], ret);
	case SF_refiningUI:
		return FuncRefiningUI();
	case SF_LivePlayerCount:
		return FuncLivePlayerCount(ret);
	case SF_PickToNpc:
		CHECK(9);
		return FuncPickToNpc(parm[0], parm[1], parm[2], parm[3], parm[4], parm[5], parm[6], parm[7], parm[8]);
	case SF_warp_color:
		CHECK(3);
		return FuncWarpColor(parm[0], parm[1], parm[2]);
	case SF_AgitEmblemNpc:
		CHECK(1);
		return FuncAgitEmblemNpc(STR(0));
	case SF_NpcSecondName:
		CHECK(1);
		return FuncNpcSecondName(STR(0));
	case SF_NpcOverBMP:
		CHECK(1);
		return FuncNpcOverBMP(STR(0));
	case SF_callmonsterBMP:
	{
		CHECK(6);
		int xSize = 0;
		int ySize = 0;
		int count = 1;
		if (parm.size() > 6)
			xSize = parm[6];
		if (parm.size() > 7)
			ySize = parm[7];
		if (parm.size() > 8)
			count = parm[8];
		bool tomb = false;
		if (parm.size() > 9 && NUM(9) > 0)
			tomb = true;
		return FuncCallMonsterBMP(STR(0), parm[1], STR(2), STR(3), parm[4], parm[5], xSize, ySize, count, tomb);
	}
	case SF_SetZoneStr:
		CHECK(2);
		return FuncSetZoneStr(STR(0), STR(1));
	case SF_GetZoneStr:
		CHECK(1);
		return FuncGetZoneStr(STR(0), ret);
	case SF_SetMapStr:
		CHECK(2);
		return FuncSetMapStr(STR(0), STR(1));
	case SF_GetMapStr:
		CHECK(1);
		return FuncGetMapStr(STR(0), ret);
	// the commands below read their arguments and do nothing in this build
	case SF_ScriptLog:
		CHECK(2);
		return FuncScriptLog(NUM(0), NUM(1), (int)parm.size() - 1 > 2 ? std::string(STR(2)) : std::string(""));  // 0x72a8c4: the text only if one more argument follows it
	case SF_BroadcastMapExceptDead:
		CHECK(6);
		return FuncBroadcastExceptDead(STR(0), NUM(1), NUM(2), NUM(3), NUM(4), STR(5));
	case SF_AccountValueSync:
		CHECK(1);
		return FuncAccountValueSync(STR(0));
	case SF_AccountValueGet:
		CHECK(1);
		return FuncAccountValueGet(STR(0), ret);
	case SF_AccountValueSet:
		CHECK(2);
		return FuncAccountValueSet(STR(0), STR(1));
	case SF_EmotionMe:
		CHECK(2);
		return FuncEmotionMe(STR(0), NUM(1));
	case SF_ShowEffectMe:
		CHECK(2);
		return FuncShowEffectMe(STR(0), NUM(1));
	case SF_ClearEffect2PC:
		CHECK(2);
		return FuncClearEffect2PC(STR(0), NUM(1));
	case SF_ClearEffectNPC:
		CHECK(2);
		return FuncClearEffectNPC(STR(0), NUM(1));
	case SF_callmonsterSecondNameBMP:
	{
		CHECK(7);
		int xSize = 0;
		int ySize = 0;
		int count = 1;
		if (parm.size() > 7)  // 0x72acc9: it asks for one argument and reads the one before it
			xSize = parm[6];
		if (parm.size() > 8)
			ySize = parm[7];
		if (parm.size() > 9)
			count = parm[8];
		bool tomb = false;
		if (parm.size() > 10 && NUM(10) > 0)
			tomb = true;
		return FuncCallMonsterSecondNameBMP(STR(0), parm[1], STR(2), STR(3), STR(4), parm[5], parm[6], xSize, ySize, count, tomb);
	}
	case SF_BarterMarketItem:
		CHECK(5);
		return FuncBarterMarketItem(NUM(0), NUM(1), NUM(2), NUM(3), NUM(4));
	default:
		return CScriptEventHandler::OnFunc(func, parm, ret);
	case SF_BarterMarket:
		CHECK(1);
		return FuncBarterMarket(NUM(0));
	case SF_Move_npc:
	case SF_Move_MDNPC:
		return false;
	case SF_OnMoveClick:
	case SF_OnMoveEnd:
		return false;
	}
	EventLog("===========================================================================\n");
	TraceCurPos();
	EventLog("CNpcEvent::DefaultFunc - unknown function type:%d\n", func);
	return false;
}

// npcevent67: the script commands that run outside an NPC (m_npcId == 0):
// event labels, NPC/monster definitions and the global variables.

// OFFSET: 0x00733F03
// FUNCTION: fn_20668
__int64 CNpcEvent::GetCharacterVar(int id, int var)  // 64 bits in ASB7 (0x733f03)
{
	__int64 value = -1;
	CMsg in;
	CMsg out;
	if (var < 500) {
		in.SetMsgID(MSG_REQVAR);
		in.par1 = var;
		CCharacterMgr::GetObj()->GetVar(id, &in, &out);
		value = out.par1;
		if (var == 0x13) {
			if (g_mapBabyJob2Normal.find(value) != g_mapBabyJob2Normal.end())
				value = g_mapBabyJob2Normal[value];
		}
	} else {
		in.SetMsgID(MSG_REQITEMCOUNT);
		in.par1 = var;
		CCharacterMgr::GetObj()->GetVar(id, &in, &out);
		value = out.par1;
	}
	return value;
}

// FOLDED: fn_00123
bool CNpcEvent::FuncTrace(char *msg)
{
	TraceCurPos();
	EventLog("Trace: %s\n", msg);
	return true;
}

// OFFSET: 0x0073377D
// FUNCTION: fn_20656
bool CNpcEvent::FuncVar(int var, TokenData &out)
{
	out = GetCharacterVar(m_pcId, var);
	return true;
}

// OFFSET: 0x0072F9D4
// FUNCTION: fn_20523
bool CNpcEvent::FuncLV(char *name, TokenData &out)
{
	CNpc *npc = m_npc;
	int idx = npc->GetLocalVarIdx(name);
	if (idx == -1) {
		EventLog("FuncLV : can't find %s\n", name);
		return false;
	}
	out = npc->m_param[idx];
	return true;
}

// OFFSET: 0x0073102A
// FUNCTION: fn_20560
bool CNpcEvent::FuncNpcV(char *name, int var, TokenData &out)
{
	out = GetCharacterVar(m_npcId, var);
	return true;
}

// OFFSET: 0x0072F33E
// FUNCTION: fn_20501
bool CNpcEvent::FuncIncLocalVar(char *name, int value)
{
	CNpc *npc = m_npc;
	int idx = npc->GetLocalVarIdx(name);
	if (idx == -1) {
		EventLog("FuncIncLocalVar : can't find %s\n", name);
		return false;
	}
	npc->m_param[idx] += value;
	if (npc->m_param[idx] < 0) {
		npc->m_param[idx] = 0;
	}
	EventLog("FuncIncLocalVar : %s %d\n", name, value);
	return true;
}

// OFFSET: 0x0072CC37
// FUNCTION: fn_20407
bool CNpcEvent::FuncDecLocalVar(char *name, int value)
{
	CNpc *npc = m_npc;
	int idx = npc->GetLocalVarIdx(name);
	if (idx == -1) {
		EventLog("FuncDecLocalVar : can't find %s\n", name);
		return false;
	}
	npc->m_param[idx] -= value;
	if (npc->m_param[idx] < 0) {
		npc->m_param[idx] = 0;
	}
	EventLog("FuncDecLovalVar : %s %d\n", name, value);
	return true;
}

// OFFSET: 0x007320DC
// FUNCTION: fn_20605
bool CNpcEvent::FuncSetLocalVar(char *name, int value)
{
	CNpc *npc = m_npc;
	int idx = npc->GetLocalVarIdx(name);
	if (idx == -1) {
		EventLog("FuncSetLocalVar : can't find %s\n", name);
		return false;
	}
	npc->m_param[idx] = value;
	if (value < 0) {
		npc->m_param[idx] = 0;
	}
	EventLog("FuncSetLocalVar : %s %d\n", name, value);
	return true;
}

// OFFSET: 0x0072DC8C
// FUNCTION: fn_20456
bool CNpcEvent::FuncGetEquipIsIdentify(int part, TokenData &out)
{
	int loc = 0;
	switch (part) {
	case 1:
		loc = LOCATION_HEAD;
		break;
	case 2:
		loc = LOCATION_BODY;
		break;
	case 3:
		loc = LOCATION_LARM;
		break;
	case 4:
		loc = LOCATION_RARM;
		break;
	case 5:
		loc = LOCATION_ROBE;
		break;
	case 6:
		loc = LOCATION_SHOES;
		break;
	case 7:
		loc = LOCATION_ACCESSORY1;
		break;
	case 8:
		loc = LOCATION_ACCESSORY2;
		break;
	case 10:
		loc = LOCATION_HEAD2;
		break;
	case 11:
		loc = LOCATION_HEAD3;
		break;
	// ASB6: the costume (20-23) and shadow (30-35) slots
	case 20:
		loc = LOCATION_COSTUME_HEAD2;
		break;
	case 21:
		loc = LOCATION_COSTUME_HEAD3;
		break;
	case 22:
		loc = LOCATION_COSTUME_HEAD;
		break;
	case 23:
		loc = LOCATION_COSTUME_ROBE;
		break;
	case 30:
		loc = LOCATION_ARMOR_SHADOW;
		break;
	case 31:
		loc = LOCATION_WEAPON_SHADOW;
		break;
	case 32:
		loc = LOCATION_SHIELD_SHADOW;
		break;
	case 33:
		loc = LOCATION_SHOES_SHADOW;
		break;
	case 34:
		loc = LOCATION_R_ACCESSORY_SHADOW;
		break;
	case 35:
		loc = LOCATION_L_ACCESSORY_SHADOW;
		break;
	default:
		break;
	}
	IVItEquipItem *item = CCharacterMgr::GetObj()->GetEquipItem(m_pcId, loc);
	if (item != NULL) {
		out = item->m_isIdentified;
		EventLog("FuncGetEquipIsIdentify:part:%d%d\n", part, out);
	}
	return true;
}

// OFFSET: 0x0072DDB0
// FUNCTION: fn_20457
bool CNpcEvent::FuncGetEquipRefineryCnt(int part, TokenData &out)
{
	int loc = 0;
	switch (part) {
	case 1:
		loc = LOCATION_HEAD;
		break;
	case 2:
		loc = LOCATION_BODY;
		break;
	case 3:
		loc = LOCATION_LARM;
		break;
	case 4:
		loc = LOCATION_RARM;
		break;
	case 5:
		loc = LOCATION_ROBE;
		break;
	case 6:
		loc = LOCATION_SHOES;
		break;
	case 7:
		loc = LOCATION_ACCESSORY1;
		break;
	case 8:
		loc = LOCATION_ACCESSORY2;
		break;
	case 10:
		loc = LOCATION_HEAD2;
		break;
	case 11:
		loc = LOCATION_HEAD3;
		break;
	// ASB6: the costume (20-23) and shadow (30-35) slots
	case 20:
		loc = LOCATION_COSTUME_HEAD2;
		break;
	case 21:
		loc = LOCATION_COSTUME_HEAD3;
		break;
	case 22:
		loc = LOCATION_COSTUME_HEAD;
		break;
	case 23:
		loc = LOCATION_COSTUME_ROBE;
		break;
	case 30:
		loc = LOCATION_ARMOR_SHADOW;
		break;
	case 31:
		loc = LOCATION_WEAPON_SHADOW;
		break;
	case 32:
		loc = LOCATION_SHIELD_SHADOW;
		break;
	case 33:
		loc = LOCATION_SHOES_SHADOW;
		break;
	case 34:
		loc = LOCATION_R_ACCESSORY_SHADOW;
		break;
	case 35:
		loc = LOCATION_L_ACCESSORY_SHADOW;
		break;
	default:
		break;
	}
	IVItEquipItem *item = CCharacterMgr::GetObj()->GetEquipItem(m_pcId, loc);
	if (item != NULL) {
		out = item->GetRefiningLevel();
		EventLog("FuncGetEquipRefineryCnt : part:%d %d\n", part, out);
	}
	return true;
}

// OFFSET: 0x0072DED8
// FUNCTION: fn_20458
bool CNpcEvent::FuncGetEquipRefineryCost(int part, TokenData &out)
{
	out = 1;
	EventLog("FuncGetEquipRefineryCost : part:%d %d\n", part, out);
	return true;
}

// OFFSET: 0x0072DEEC
// FUNCTION: fn_20459
bool CNpcEvent::FuncGetEquipWeaponLv(int part, TokenData &out)
{
	int loc = 0;
	switch (part) {
	case 1:
		loc = LOCATION_HEAD;
		break;
	case 2:
		loc = LOCATION_BODY;
		break;
	case 3:
		loc = LOCATION_LARM;
		break;
	case 4:
		loc = LOCATION_RARM;
		break;
	case 5:
		loc = LOCATION_ROBE;
		break;
	case 6:
		loc = LOCATION_SHOES;
		break;
	case 7:
		loc = LOCATION_ACCESSORY1;
		break;
	case 8:
		loc = LOCATION_ACCESSORY2;
		break;
	case 10:
		loc = LOCATION_HEAD2;
		break;
	case 11:
		loc = LOCATION_HEAD3;
		break;
	// ASB6: the costume (20-23) and shadow (30-35) slots
	case 20:
		loc = LOCATION_COSTUME_HEAD2;
		break;
	case 21:
		loc = LOCATION_COSTUME_HEAD3;
		break;
	case 22:
		loc = LOCATION_COSTUME_HEAD;
		break;
	case 23:
		loc = LOCATION_COSTUME_ROBE;
		break;
	case 30:
		loc = LOCATION_ARMOR_SHADOW;
		break;
	case 31:
		loc = LOCATION_WEAPON_SHADOW;
		break;
	case 32:
		loc = LOCATION_SHIELD_SHADOW;
		break;
	case 33:
		loc = LOCATION_SHOES_SHADOW;
		break;
	case 34:
		loc = LOCATION_R_ACCESSORY_SHADOW;
		break;
	case 35:
		loc = LOCATION_L_ACCESSORY_SHADOW;
		break;
	default:
		break;
	}
	IVItEquipItem *item = CCharacterMgr::GetObj()->GetEquipItem(m_pcId, loc);
	if (item != NULL) {
		ITEMID id = item->m_ID;
		out = g_itpMgr.GetITP(id)->GetItemLevel();
		EventLog("FuncGetEquipWeaponLv : part:%d %d\n", part, out);
	}
	return true;
}

// OFFSET: 0x0072DB58
// FUNCTION: fn_20455
bool CNpcEvent::FuncGetEquipIsEnableRef(int part, TokenData &out)
{
	int loc = 0;  // 0x72db5e: an unknown place is none
	switch (part) {
	case 1:
		loc = LOCATION_HEAD;
		break;
	case 2:
		loc = LOCATION_BODY;
		break;
	case 3:
		loc = LOCATION_LARM;
		break;
	case 4:
		loc = LOCATION_RARM;
		break;
	case 5:
		loc = LOCATION_ROBE;
		break;
	case 6:
		loc = LOCATION_SHOES;
		break;
	case 7:
		loc = LOCATION_ACCESSORY1;
		break;
	case 8:
		loc = LOCATION_ACCESSORY2;
		break;
	case 10:
		loc = LOCATION_HEAD2;
		break;
	case 11:
		loc = LOCATION_HEAD3;
		break;
	// ASB6: the costume (20-23) and shadow (30-35) slots
	case 20:
		loc = LOCATION_COSTUME_HEAD2;
		break;
	case 21:
		loc = LOCATION_COSTUME_HEAD3;
		break;
	case 22:
		loc = LOCATION_COSTUME_HEAD;
		break;
	case 23:
		loc = LOCATION_COSTUME_ROBE;
		break;
	case 30:
		loc = LOCATION_ARMOR_SHADOW;
		break;
	case 31:
		loc = LOCATION_WEAPON_SHADOW;
		break;
	case 32:
		loc = LOCATION_SHIELD_SHADOW;
		break;
	case 33:
		loc = LOCATION_SHOES_SHADOW;
		break;
	case 34:
		loc = LOCATION_R_ACCESSORY_SHADOW;
		break;
	case 35:
		loc = LOCATION_L_ACCESSORY_SHADOW;
		break;
	default:
		break;
	}
	IVItEquipItem *item = CCharacterMgr::GetObj()->GetEquipItem(m_pcId, loc);
	if (item != NULL) {
		ITEMID id = item->m_ID;
		out = g_itpMgr.GetITP(id)->IsRefinable();
		EventLog("FuncGetEquipIsEnableRef : part:%d %d\n", part, out);
	}
	return true;
}

// OFFSET: 0x0072F37D
// FUNCTION: fn_20503
bool CNpcEvent::FuncInitTimer()
{
	m_npc->InitTimer();
	EventLog("FuncInitTimer\n");
	return true;
}

// OFFSET: 0x0072D3FF
// FUNCTION: fn_20435
bool CNpcEvent::FuncError(TokenData &out)
{
	out = m_error;
	return true;
}

// OFFSET: 0x0072FB0B
// FUNCTION: fn_20527
bool CNpcEvent::FuncLot(int numerator, int denominator, TokenData &out)
{
	if (numerator > denominator) {
		EventLog("lot:\tnumerator > denominator.\n");
		return false;
	}
	if (denominator == 0) {
		EventLog("lot: denominator is zero.\n");
		return false;
	}
	if (rand() % denominator < numerator)
		out = 1;
	else
		out = 0;
	return true;
}

// OFFSET: 0x0073631C
// FUNCTION: fn_20716
void CNpcEvent::Wait(int type, int seconds)
{
	m_waitType = type;
	m_waitTime = time(0) + seconds;
	switch (type)
	{
	case 4:
	case 5:
	case 7:
	case 8:
		m_error = 0;
		break;
	}
}

// OFFSET: 0x0072C414
// FUNCTION: fn_20378
bool CNpcEvent::FuncChangePallete(int a, int b)
{
	CMsg msg;
	msg.par1 = a;
	msg.SetMsgID(NPC2ZMSG_CHANGEPALLETE);
	msg.par2 = b;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("change pallete %d %d\n", msg.par1, msg.par2);
	return true;
}

bool CNpcEvent::FuncAddSkill(int a, int b, int c, int d)
{
	CMsg msg;
	msg.par1 = a;
	msg.par2 = b;
	msg.par3 = c;
	msg.par4 = d;
	msg.SetMsgID(NPC2ZMSG_ADDSKILL);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("add skill %d %d %d %d\n", msg.par1, msg.par2, msg.par3, msg.par4);
	return true;
}

// OFFSET: 0x007310CB
// FUNCTION: fn_20564
bool CNpcEvent::FuncOtherNpcCmd(const char *name, char *cmd)
{
	CNpc *npc = m_npcMgr->GetFromName(name);
	if (npc == 0) {
		EventLog("command other npc failed find named npc %s\n", name);
		return false;
	}
	CZNPC2Msg msg;
	msg.SetMsgID(ZNPC2MSG_CALLEVENT);
	msg.par1 = 6;
	msg.par2 = (int)cmd;
	g_npcSvr.SendMsg(0, npc->m_id, &msg);
	EventLog("command other npc %s %s\n", name, cmd);
	return true;
}

// OFFSET: 0x00732ECB
// FUNCTION: fn_20643
bool CNpcEvent::FuncStrLocalVar(int index, char *name)
{
	CNpc *npc = m_npcMgr->Get(m_npcId);
	if (npc == 0) {
		EventLog("strLocalVar : couldn't find npcId: %d\n", m_npcId);
		return false;
	}
	if (name == 0) {
		EventLog("strLocalVar : NULL str name\n");
		return false;
	}
	if (!npc->SetLocalVarName(index, name)) {
		return false;
	}
	EventLog("strLocalVar %d %s\n", index, name);
	return true;
}

// OFFSET: 0x0072C910
// FUNCTION: fn_20397
bool CNpcEvent::FuncCompass(int id, int x, int y, int type, char const *color)
{
	CMsg msg;
	unsigned int r = 0;
	unsigned int g = 255;
	unsigned int b = 255;
	unsigned int a = 255;
	sscanf(color + 2, "%2x%2x%2x%2x", &r, &g, &b, &a);
	unsigned int argb = (((r << 8 | g) << 8) | b) << 8 | a;
	msg.SetMsgID(NPC2ZMSG_COMPASS);
	msg.par1 = id;
	msg.par2 = x;
	msg.par3 = y;
	msg.par4 = type;
	msg.par5 = argb;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("compass id=%d type=%d pos=(%d, %d) color=(%d, %d, %d, %d : %x)\n", id, type, x, y, r, g, b, a, argb);
	return true;
}

// OFFSET: 0x0072C64D
// FUNCTION: fn_20386
bool CNpcEvent::FuncCheckPoint(char const *mapName, int x, int y)
{
	char buf[256] = { 0 };
	CMsg msg;
	SetMapName(buf , sizeof(buf), mapName);
	msg.par1 = x;
	msg.par2 = y;
	msg.SetMsgID(NPC2ZMSG_CHECKPOINT);
	msg.par3 = (int)buf;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("check point %s %d %d\n", buf, x, y);
	return true;
}

// OFFSET: 0x0072CD52
// FUNCTION: fn_20412
bool CNpcEvent::FuncDialog(char *text, int id)
{
	char pkt[12];
	CMsg msg;
	int len = strlen(text) + 1;
	*(short *)pkt = HEADER_NZ_DIALOG_ACK;
	*(short *)(pkt + 6) = (short)(len + 12);
	*(int *)(pkt + 2) = m_npcId;
	*(int *)(pkt + 8) = m_pcId;
	msg.SetMsgID(NPC2ZMSG_OPENDIALOG);
	msg.par1 = 12;
	msg.par2 = (int)pkt;
	msg.par3 = len;
	msg.par4 = (int)text;
	g_characterMgr.SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	m_dialogFlag = true;
	EventLog("dialog : %s\n", text);
	return true;
}

// OFFSET: 0x007337E0
// FUNCTION: fn_20658
bool CNpcEvent::FuncWaitDialog(int id)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_WAITDIALOG);
	g_characterMgr.SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	Wait(1, 60);
	EventLog("Wait - wait REQ_NEXT_ANS\n");
	return true;
}

// OFFSET: 0x0072C8CC
// FUNCTION: fn_20396
bool CNpcEvent::FuncCloseDialog(int id)
{
	if (m_dialogFlag) {
		CMsg msg;
		msg.SetMsgID(NPC2ZMSG_CLOSEDIALOG);
		g_characterMgr.SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
		Wait(6, 60);
		EventLog("close - wait REQ_CLOSE_ANS\n");
	}
	return true;
}

// OFFSET: 0x0072CCEF
// FUNCTION: fn_20411
bool CNpcEvent::FuncDialog2(const char* const text, int id, int type)
{
	CMsg msg;
	// the base build: par1..par4 = pc, text, length, the second parameter; the third parameter is unused
	msg.SetMsgID(NPC2ZMSG_OPENDIALOG2);
	msg.par1 = m_pcId;
	msg.par2 = (int)text;
	msg.par3 = strlen(text) + 1;
	msg.par4 = id;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	m_dialogFlag = true;
	EventLog("dialog2 : %s type:%d\n", text, id);
	return true;
}

// OFFSET: 0x0073379B
// FUNCTION: fn_20657
bool CNpcEvent::FuncWaitDialog2(int id, int type)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_WAITDIALOG2);
	msg.par1 = id;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	Wait(1, 60);
	EventLog("Wait2 - wait REQ_NEXT_ANS\n");
	return true;
}

// OFFSET: 0x0072D077
// FUNCTION: fn_20422
bool CNpcEvent::FuncDlgWriteStr(int id)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_DLGWRITESTR);
	g_characterMgr.SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("DlgWriteStr\n");
	Wait(7, 180);
	return true;
}

#undef EventLog
void CNpcEvent::EventLog(char* format, ...)
{
	char buf[1024];
	if (g_EventLog != 0)
	{
		va_list args;
		va_start(args, format);
		vsprintf(buf, format, args);
		va_end(args);
		if (g_wrIteNpcEventLog == 1)
			CNpcEventLog::GetObj()->Log("NpcServer\\NpcEvent.Cpp", 0x61, "%s", buf);
		else
			Trace(buf);
	}
}
#define EventLog(...) ((void)0)

// OFFSET: 0x0072EAA0
// FUNCTION: fn_20477
bool CNpcEvent::FuncGetMoney(int money)
{
	if (money < 0) {
		EventLog("get money: %d - minus value not allowed.\n", money);
		return false;
	}
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_CHANGE_MONEY);
	msg.par1 = money;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("get money %d\n", money);
	return true;
}

// OFFSET: 0x0072D15E
// FUNCTION: fn_20425
bool CNpcEvent::FuncDropMoney(int money, TokenData &ret)
{
	if (money < 0) {
		EventLog("drop money %d - minus value not allowed.\n", money);
		return false;
	}
	CCharacter *pc = g_characterMgr.FindCharacter(m_pcId, 0);
	if (pc == 0) {
	} else if (((CPC *)pc)->CheckZeny(money) == true) {
		CMsg msg;
		msg.par1 = -money;
		msg.SetMsgID(NPC2ZMSG_CHANGE_MONEY);
		g_characterMgr.SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
		ret = 1;
		UpdateAchievement((CPC *)pc, ACHEVENT_SCRIPT_DROP_MONEY, money);  // 0x72d1db
		EventLog("drop money %d\n", money);
	} else {
		ret = 0;
		EventLog("FuncDropMoney  short of money  %d\n", money);
	}
	return true;
}

// OFFSET: 0x00731FDA
// FUNCTION: fn_20603
bool CNpcEvent::FuncSetItem(int a, int b)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_SETITEM);
	msg.par1 = a;
	msg.par2 = b;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("set item [%d] = (%d)\n", a, b);
	return true;
}

// OFFSET: 0x0072E6D5
// FUNCTION: fn_20468
bool CNpcEvent::FuncGetItem(int item, int count)
{
	CMsg msg;
	if (count <= 0) {
		EventLog("get item [%d] + (%d) - zero or minus value not allowed\n", item, count);
		return false;
	}
	Wait(4, 5);
	msg.SetMsgID(NPC2ZMSG_CHANGEITEM);
	msg.par1 = item;
	msg.par2 = count;
	msg.par3 = (int)this;
	msg.par4 = 0;
	msg.par5 = 0;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("getitem [%d] + (%d)\n", item, count);
	return true;
}

// OFFSET: 0x0072D0B5
// FUNCTION: fn_20423
bool CNpcEvent::FuncDropItem(int item, int count)
{
	CMsg msg;
	if (count < 0) {
		EventLog("dropitem [%d] [%d] : minus value not allowed.\n", item, count);
		return false;
	}
	Wait(4, 5);
	msg.SetMsgID(NPC2ZMSG_CHANGEITEM);
	msg.par1 = item;
	msg.par2 = -count;
	msg.par3 = (int)this;
	msg.par4 = 0;
	msg.par5 = 0;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("dropitem [%d] - [%d]\n", item, count);
	return true;
}

// OFFSET: 0x0072F2AD
// FUNCTION: fn_20499
bool CNpcEvent::FuncHeal(int a, int b)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_HEAL);
	msg.par1 = a;
	msg.par2 = b;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("heal [%d] (%d)\n", a, b);
	return true;
}

// OFFSET: 0x0072F8A6
// FUNCTION: fn_20518
bool CNpcEvent::FuncJobChange(int job)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_CHANGEVAR);
	msg.par1 = 0x13;
	msg.par2 = job;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("job change [%d]\n", job);
	return true;
}

// OFFSET: 0x0072F2ED
// FUNCTION: fn_20500
bool CNpcEvent::FuncInc(int var, int value)
{
	CMsg msg;
	if (value < 0) {
		EventLog("inc [%d] [%d] minus value not allowed.\n", var, value);
		return false;
	}
	if (var < 500 && var >= 0) {
		msg.SetMsgID(NPC2ZMSG_CHANGEVAR);
		msg.par1 = var;
		msg.par2 = value;
		CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
		EventLog("inc [%d] + (%d)\n", var, value);
		return true;
	}
	EventLog("inc [%d] + (%d) - out of range.\n", var, value);
	return false;
}

// OFFSET: 0x0072CBE2
// FUNCTION: fn_20406
bool CNpcEvent::FuncDec(int var, int value)
{
	CMsg msg;
	if (value < 0) {
		EventLog("dec [%d] [%d] minus value not allowed.\n", var, value);
		return false;
	}
	if (var < 500 && var >= 0) {
		msg.par1 = var;
		msg.SetMsgID(NPC2ZMSG_CHANGEVAR);
		msg.par2 = -value;
		CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
		EventLog("dec [%d] + (%d)\n", var, value);
		return true;
	}
	EventLog("dec [%d] + (%d) - out of range\n", var, value);
	return false;
}

// OFFSET: 0x0072F388
// FUNCTION: fn_20504
bool CNpcEvent::FuncInput(TokenData &out)
{
	out = m_input;
	return true;
}

// OFFSET: 0x0072D027
// FUNCTION: fn_20421
bool CNpcEvent::FuncDlgWrite(int min, int max)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_DLGWRITE);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("DlgWrite\n");
	Wait(5, 180);
	m_min = min;
	m_max = max;
	return true;
}

// OFFSET: 0x00731048
// FUNCTION: fn_20561
bool CNpcEvent::FuncNude()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_NUDE);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("Nude\n");
	return true;
}

// OFFSET: 0x0072C299
// FUNCTION: fn_20372
bool CNpcEvent::FuncCart(int on)
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	if (on != 0)
		static_cast<CPC*>(pc)->AsyncLoadCart(true);
	else
		static_cast<CPC*>(pc)->CartOff();
	return true;
}

// OFFSET: 0x00732E7D
// FUNCTION: fn_20641
bool CNpcEvent::FuncStore()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_STORE);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("store\n");
	return true;
}

// OFFSET: 0x007308AE
// FUNCTION: fn_20547
bool CNpcEvent::FuncMenu(char const *text, bool flag)
{
	CMsg msg;
	msg.par1 = (int)strlen(text) + 1;
	msg.SetMsgID(NPC2ZMSG_MENU);
	msg.par2 = (int)text;
	if (flag) {
		msg.par3 = 1;
	}
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	m_dialogFlag = true;
	Wait(2, 60);
	EventLog("menu %s\n", text);
	return true;
}

// OFFSET: 0x0073168B
// FUNCTION: fn_20581
bool CNpcEvent::FuncRegSellItem(int item)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_TRADERCMD);
	msg.par1 = 0;
	msg.par2 = 0;
	msg.par3 = item;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("register sell item %d\n", item);
	return true;
}

// OFFSET: 0x007302AD
// FUNCTION: fn_20538
bool CNpcEvent::FuncMapMove(char const *mapName, int x, int y)
{
	char buf[256] = { 0 };
	CMsg msg;
	SetMapName(buf , sizeof(buf), mapName);
	msg.SetMsgID(NPC2ZMSG_MAPMOVE);
	msg.par1 = strlen((char *)buf);
	msg.par2 = (int)buf;
	msg.par3 = x;
	msg.par4 = y;
	msg.par5 = m_pcId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("mapmove %s %d %d\n", buf, x, y);
	return true;
}

// OFFSET: 0x00731C5D
// FUNCTION: fn_20593
bool CNpcEvent::FuncSetArenaEventSize(int value)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_SETARENAEVENTSIZE);
	msg.par1 = value;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncSetArenaEventSize : %d\n", value);
	return true;
}

// OFFSET: 0x0073025C
// FUNCTION: fn_20537
bool CNpcEvent::FuncMakeWaitingRoom(char *name, int num)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_MAKEWAITINGROOM);
	msg.par1 = strlen(name);
	msg.par2 = (int)name;
	msg.par3 = num;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncMakeWaitingRoom : %s %d\n", name, num);
	return true;
}

// OFFSET: 0x0072D2C6
// FUNCTION: fn_20429
bool CNpcEvent::FuncEnableArena()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_ENABLEARENA);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncEnableArena\n");
	return true;
}

// OFFSET: 0x0072CDED
// FUNCTION: fn_20413
bool CNpcEvent::FuncDisableArena()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_DISABLEARENA);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncDisableArena\n");
	return true;
}

// OFFSET: 0x007338DD
// FUNCTION: fn_20660
bool CNpcEvent::FuncWarpWaitingPcToArena(char *mapName, int x, int y)
{
	char buf[256] = { 0 };
	CMsg msg;
	SetMapName(buf , sizeof(buf), mapName);
	msg.SetMsgID(NPC2ZMSG_WARPWAITINGPCTOARENA);
	msg.par1 = strlen((char *)buf);
	msg.par2 = (int)buf;
	msg.par3 = x;
	msg.par4 = y;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncWarpWaitingPcToArena : %s %d %d\n", buf, x, y);
	return true;
}

// OFFSET: 0x0072BE12
// FUNCTION: fn_20364
bool CNpcEvent::FuncBroadcastInTheMap(char *text)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_BROADCASTINTHEMAP);
	msg.par1 = strlen(text);
	msg.par2 = (int)text;
	msg.par3 = 0;
	msg.par4 = 0;
	if (msg.par1 > 0xff) {
		EventLog("FuncBroadcastInTheMap : too long string\n");
		return true;
	}
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncBroadcastInTheMap : %s\n", text);
	return true;
}

// OFFSET: 0x0073190B
// FUNCTION: fn_20586
bool CNpcEvent::FuncResetMyMob()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_RESETMYMOB);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncResetMyMob\n");
	return true;
}

// OFFSET: 0x0073381B
// FUNCTION: fn_20659
bool CNpcEvent::FuncWarpAllPcInTheMap(char *mapName, int x, int y)
{
	char buf[256] = { 0 };
	CMsg msg;
	SetMapName(buf , sizeof(buf), mapName);
	msg.SetMsgID(NPC2ZMSG_WARPALLPCINTHEMAP);
	msg.par1 = strlen((char *)buf);
	msg.par2 = (int)buf;
	msg.par3 = x;
	msg.par4 = y;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncWarpAllPcInTheMap : %s %d %d\n", buf, x, y);
	return true;
}

// OFFSET: 0x0072B937
// FUNCTION: fn_20350
bool CNpcEvent::FuncAddNpcTimer(char *name, int time)
{
	CNpc *npc = m_npcMgr->GetFromName(name);
	if (npc == 0) {
		EventLog("FuncAddNpcTimer npc failed find named npc %s\n", name);
		return false;
	}
	npc->m_baseTime += time;
	EventLog("FuncAddNpcTimer %d\n", time);
	return true;
}

// OFFSET: 0x00733019
// FUNCTION: fn_20646
bool CNpcEvent::FuncSubNpcTimer(char *name, int time)
{
	CNpc *npc = m_npcMgr->GetFromName(name);
	if (npc == 0) {
		EventLog("FuncSubNpcTimer npc failed find named npc %s\n", name);
		return false;
	}
	npc->m_baseTime -= time;
	EventLog("FuncSubNpcTimer %d\n", time);
	return true;
}

// OFFSET: 0x0072D322
// FUNCTION: fn_20431
bool CNpcEvent::FuncEnableNpc(char *name)
{
	CNpc *npc = m_npcMgr->GetFromName(name);
	if (npc == 0) {
		EventLog("FuncEnableNpc npc failed find named npc %s\n", name);
		return false;
	}
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_ENABLENPC);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, npc->m_id, &msg, 0, 0);
	EventLog("FuncEnableNpc : %s\n", name);
	return true;
}

// OFFSET: 0x0072CE15
// FUNCTION: fn_20414
bool CNpcEvent::FuncDisableNpc(char *name)
{
	CNpc *npc = m_npcMgr->GetFromName(name);
	if (npc == 0) {
		EventLog("FuncDisableNpc npc failed find named npc %s\n", name);
		return false;
	}
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_DISABLENPC);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, npc->m_id, &msg, 0, 0);
	EventLog("FuncDisableNpc : %s\n", name);
	return true;
}

// OFFSET: 0x00731DA6
// FUNCTION: fn_20599
bool CNpcEvent::FuncSetFeeZeny(int value)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_ARENAROOM_SETFEEZENY);
	msg.par1 = value;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncSetFeeZeny : %d\n", value);
	return true;
}

// OFFSET: 0x00731D66
// FUNCTION: fn_20598
bool CNpcEvent::FuncSetFeeItem(int a, int b)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_ARENAROOM_SETFEEITEM);
	msg.par1 = a;
	msg.par2 = b;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncSetFeeItem : %d %d\n", a, b);
	return true;
}

// OFFSET: 0x00732949
// FUNCTION: fn_20629
bool CNpcEvent::FuncSetReqLevel(int a, int b)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_ARENAROOM_SETLEVEL);
	msg.par1 = a;
	msg.par2 = b;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncSetReqLevel : %d ~ %d\n", a, b);
	return true;
}

// OFFSET: 0x007329B4
// FUNCTION: fn_20631
bool CNpcEvent::FuncSetTexJob(int value)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_ARENAROOM_SETEXJOB);
	msg.par1 = value;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncSetTexJob : %d\n", value);
	return true;
}

// ASB6 0x65df3b and 0x65df60: the script commands switch the player's item move count directly
// OFFSET: 0x0072D35E
// FUNCTION: fn_20432
bool CNpcEvent::ReleaseItemMove()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc != NULL)
		pc->ChangeItemMoveCount(true);
	return true;
}

// OFFSET: 0x0072CE51
// FUNCTION: fn_20415
bool CNpcEvent::HoldItemMove()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc != NULL)
		pc->ChangeItemMoveCount(false);
	return true;
}

bool CNpcEvent::FuncDisableItemMove()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_DISABLEITEMMOVE);
	msg.par1 = m_pcId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	m_isDisableItemMove = true;
	EventLog("FuncDisableItemMove\n");
	return true;
}

// OFFSET: 0x0072D2EE
// FUNCTION: fn_20430
bool CNpcEvent::FuncEnableItemMove()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_ENABLEITEMMOVE);
	msg.par1 = m_pcId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("EnableItemMove\n");
	return true;
}

// OFFSET: 0x00733040
// FUNCTION: fn_20647
bool CNpcEvent::FuncSuccessRefItem(int part)
{
	CMsg msg;
	int location = 0;
	switch (part)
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
	msg.SetMsgID(NPC2ZMSG_SUCCESSREFITEM);
	msg.par1 = location;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("SuccessRefItem : %d\n", part);
	return true;
}

// OFFSET: 0x0072D43F
// FUNCTION: fn_20437
bool CNpcEvent::FuncFailedRefItem(int part)
{
	CMsg msg;
	int location = 0;
	switch (part)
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
	msg.SetMsgID(NPC2ZMSG_FAILEDREFITEM);
	msg.par1 = location;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FailedRefItem : %d\n", part);
	return true;
}

// OFFSET: 0x00731D26
// FUNCTION: fn_20597
bool CNpcEvent::FuncSetEffectStatus(int status)
{
	CMsg msg;
	msg.par1 = m_pcId;
	msg.SetMsgID(NPC2ZMSG_SETEFFECTSTATE);
	msg.par2 = status;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncSetEffectStatus : %d\n", status);
	return true;
}

// OFFSET: 0x00731933
// FUNCTION: fn_20587
bool CNpcEvent::FuncResetStat()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_RESET_STAT);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("ResetStat\n");
	return true;
}

// OFFSET: 0x0072FA01
// FUNCTION: fn_20524
bool CNpcEvent::FuncLabel(int event, std::deque<TokenData> &args)
{
	int npcId = m_curInitNpc;
	if (npcId == 0)
		return true;

	CNpc *npc = m_npcMgr->Get(npcId);
	if (npc == 0) {
		EventLog("FuncLabel: null npc pointer\n", event);
		return false;
	}
	if (npc->SetActionScript(event, m_interpreter.GetCurPos(), args) == 0) {
		EventLog("FuncLabel: too many label.\n");
		return false;
	}
	if (event == 1 || event == 10) {
		m_initList.push_back(npcId);
		npc->m_OnInit = false;
	}
	EventLog("FuncLabel: action[%d] addr %x\n", event, m_interpreter.GetCurPos());
	return true;
}

// OFFSET: 0x0072F188
// FUNCTION: fn_20495
bool CNpcEvent::FuncGetPcCount(const char *mapName, TokenData &out)
{
	if (mapName != 0) {
		int count = CCharacterMgr::GetObj()->GetPCCountIntheMap((char *)mapName);
		if (count >= 0) {
			out = count;
			EventLog("GetPCCount(%s) = %d\n", mapName, count);
			return true;
		}
		EventLog("GetPCCount(%s) check map name\n", mapName);
	}
	return false;
}

// OFFSET: 0x00732B13
// FUNCTION: fn_20635
bool CNpcEvent::FuncShowDigit(int value)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_SHOWDIGIT);
	msg.par1 = value;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncShowDigit %d\n", value);
	return true;
}

// OFFSET: 0x0072D37E
// FUNCTION: fn_20433
bool CNpcEvent::FuncEnableSkill(int a, int b)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_ENABLESKILL);
	msg.par1 = a;
	msg.par2 = b;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncEnableSkill %d %d\n", a, b);
	return true;
}

// OFFSET: 0x0072CE71
// FUNCTION: fn_20416
bool CNpcEvent::FuncDisableSkill(int value)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_DISABLESKILL);
	msg.par1 = value;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncDisableSkill %d\n", value);
	return true;
}

// OFFSET: 0x00732538
// FUNCTION: fn_20615
bool CNpcEvent::FuncSetParameter(int id, int value)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	((CPC *)pc)->SetParameterValue((unsigned short)id, value);
	EventLog("FuncSetParameterValue %d %d\n", id, value);
	return true;
}

// OFFSET: 0x0072D283
// FUNCTION: fn_20428
bool CNpcEvent::FuncEmotion(char *name, int emotion)
{
	unsigned long id;
	if (*name != 0) {
		CNpc *npc = m_npcMgr->GetFromName(name);
		if (npc != 0) {
			id = npc->m_id;
		} else {
			EventLog("FuncEmotion %s can't find\n", name);
			return false;
		}
	} else {
		id = m_pcId;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, id, CM_EMOTION, emotion, 0, 0, MSGpar::CVar());
	EventLog("FuncEmotion %s %d\n", name, emotion);
	return true;
}

// OFFSET: 0x0072C4CB
// FUNCTION: fn_20380
bool CNpcEvent::FuncChangeSpr(char *name, int spr)
{
	if (*name == '\0') {
		return false;
	}
	CNpc *npc = m_npcMgr->GetFromName(name);
	if (npc == 0) {
		return false;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, npc->GetId(), CM_CHANGE_SPRITE, spr, 0, 0, MSGpar::CVar());
	EventLog("FuncChangeSpr %s %d\n", name, spr);
	return true;
}

// OFFSET: 0x0072D9DF
// FUNCTION: fn_20453
bool CNpcEvent::FuncGetEquipCount(int item, TokenData &out)
{
	out = 0;
	int count = 0;
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	((CPC *)pc)->GetEquipItemCount((ITEMID)item, count);
	out = count;
	EventLog("FuncGetEquipCount %d, ret:%d\n", item, count);
	return true;
}

// OFFSET: 0x0072F50B
// FUNCTION: fn_20510
bool CNpcEvent::FuncIsGuildMaster(int guild, TokenData &out)
{
	out = 0;
	int ret = 0;
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	if (((CPC *)pc)->IsGuildMaster(guild)) {
		ret = 1;
	}
	out = ret;
	EventLog("FuncIsGuildMaster %d, ret:%d\n", guild, ret);
	return true;
}

// OFFSET: 0x00732E13
// FUNCTION: fn_20640
bool CNpcEvent::FuncSound(char *file, int act, int range, int term)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_SOUND);
	msg.par1 = (int)file;
	msg.par2 = act;
	msg.par3 = range;
	msg.par4 = term;
	if (act < 0 && act > 2) {
		EventLog("FuncSound  range: %d, range should be 1~3\n", act);
		return false;
	}
	if (strlen(file) >= 24) {
		EventLog("FuncSound  filename:%s too long\n", file);
		return false;
	}
	EventLog("sound file:%s,act:%d,range:%d,term:%d\n", file, range, act, term);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	return true;
}

// OFFSET: 0x0072D986
// FUNCTION: fn_20451
bool CNpcEvent::FuncGetDamagedItemNum(TokenData &out)
{
	out = 0;
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	out = ((CPC *)pc)->GetDamagedItemNum();
	EventLog("GetDamagedItemNum: ret:%d\n", out.GetNum());
	return true;
}

// OFFSET: 0x007318D4
// FUNCTION: fn_20584
bool CNpcEvent::FuncRepairDamagedItem()
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	((CPC *)pc)->RepairDamagedItem();
	EventLog("RepairDamagedItem\n");
	return true;
}

// OFFSET: 0x0073195D
// FUNCTION: fn_20588
bool CNpcEvent::FuncSavePPL(int value)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 5722, "Func SavePPL Find PC Failed!!");
		return false;
	}
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPresentLogDB"));
	CPresentLogDB* presentLogDB = static_cast<CPresentLogDB*>(logWork.get());
	if (presentLogDB != NULL)
	{
		presentLogDB->SetPresentLog((CPC *)pc, value);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	EventLog("SavePPL: %d\n", value);
	return true;
}

// OFFSET: 0x0072C3A2
// FUNCTION: fn_20376
bool CNpcEvent::FuncChangeEXP(int value)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_CHANGE_EXP);
	msg.par1 = value;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("get exp %d\n", value);
	return true;
}

// OFFSET: 0x00731C29
// FUNCTION: fn_20592
bool CNpcEvent::FuncServerTime(TokenData &out)
{
	time_t now = time(0);
	struct tm *t = localtime(&now);
	int value = t->tm_sec + (t->tm_min + t->tm_hour * 100) * 100;
	out = value;
	EventLog("FuncTime %d\n", value);
	return true;
}

// OFFSET: 0x0072E844
// FUNCTION: fn_20472
bool CNpcEvent::FuncGetLocalVarName(int index, TokenData &out)
{
	char *name;
	if (index >= 0 && index < 16) {
		name = m_npc->m_ParamName[index];
	} else {
		name = 0;
	}
	if (name) out = name;
	else out = "";
	EventLog("FuncGetLocalVarName %d, %s\n", index, out.GetStr());
	return true;
}

// OFFSET: 0x0072E9F3
// FUNCTION: fn_20476
bool CNpcEvent::FuncGetMarried(TokenData &out)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	int sex;
	pc->GetParameterValue(VAR_SEX, sex);
	char *name;
	if (sex == 0)
		name = m_npc->m_ParamName[1];
	else
		name = m_npc->m_ParamName[2];
	if (name == 0) {
		out = 0;
		return true;
	}
	int myMarriage;
	pc->GetParameterValue(VAR_MAPID, myMarriage);
	CPC *other = CCharacterMgr::GetObj()->FindCharacter(name);
	if (other == 0) {
		out = 0;
		return true;
	}
	int otherMarriage;
	other->GetParameterValue(VAR_MAPID, otherMarriage);
	if (myMarriage != otherMarriage) {
		out = 0;
		return true;
	} else {
		CCharacterMgr::GetObj()->SendMsg(0, pc, CM_GETMARRIED, other->GetCharacterID(), 0, 0 , MSGpar::CVar());
		out = 1;
	}
	return true;
}

// OFFSET: 0x0072E4F3
// FUNCTION: fn_20464
bool CNpcEvent::FuncGetGuildName(TokenData &out)
{
	if (m_pcId != 0) {
		char *name = CCharacterMgr::GetObj()->GetGuildName(m_pcId);
		if (name) out.Set(name);
		else out.Set("");
	}
	EventLog("FuncGetGuildName %d\n", out.GetStr());
	return true;
}

// OFFSET: 0x0072CAE1
// FUNCTION: fn_20402
bool CNpcEvent::FuncCountDown(int count)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc != 0) {
#pragma pack(push, 1)
		struct { short PacketType; char type; int value; } packet;  // PACKET_ZC_SHOWDIGIT
#pragma pack(pop)
		packet.PacketType = HEADER_ZC_SHOWDIGIT;
		packet.type = 3;
		packet.value = count;
		((CPC *)pc)->Send(7, (char *)&packet);
		EventLog("FuncCountDown %d, to %d\n", count, m_pcId);
		return true;
	}
	EventLog("FuncCountDown  %d, to %d invalid pcid\n", count, m_pcId);
	return true;
}

// OFFSET: 0x0072ED1A
// FUNCTION: fn_20484
bool CNpcEvent::FuncGetNamedItem(int a, int b)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, pc, CM_CREATE_ITEMOFMYGID, a, b, 0, MSGpar::CVar());
	EventLog("FuncGetNamedItem %d, %d\n", a, b);
	return true;
}

// OFFSET: 0x0072D1F3
// FUNCTION: fn_20426
bool CNpcEvent::FuncDropNamedItem(int a, int b)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, pc, CM_REMOVE_ITEMOFMYGID, a, b, 0, MSGpar::CVar());
	EventLog("FuncDropNamedItem %d, %d\n", a, b);
	return true;
}

// OFFSET: 0x0072D952
// FUNCTION: fn_20450
bool CNpcEvent::FuncGetCountOfMyNameItem(int item, TokenData &out)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	out = ((CPC *)pc)->GetCountOfMyNameItem(item);
	EventLog("FuncGetCountOfMyNameItem %d, %d\n", item, out.GetNum());
	return true;
}

// OFFSET: 0x0072C3D8
// FUNCTION: fn_20377
bool CNpcEvent::FuncChangeHairStyle(int style)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, pc, CM_CHANGE_HAIRSTYLE, style, 0, 0, MSGpar::CVar());
	EventLog("FuncChangeHairStyle %d\n", style);
	return true;
}

// OFFSET: 0x00732B49
// FUNCTION: fn_20636
bool CNpcEvent::FuncShowEffect(char const *name, int effect)
{
	CCharacter *target;
	if (*name != 0) {
		CNpc *npc = m_npcMgr->GetFromName(name);
		if (npc != 0)
			target = CCharacterMgr::GetObj()->FindCharacter(npc->GetId(), 1);
		else
			target = CCharacterMgr::GetObj()->FindCharacter(name);
	} else {
		target = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	}
	if (target == 0) {
		EventLog("FuncShowEffect There is no NPC or PC of the name[%s]", name);
		return true;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, target, CM_SHOWEFFECT, effect, 0, 0, MSGpar::CVar());
	EventLog("FuncShowEffect  %s %d\n", name, effect);
	return true;
}

// OFFSET: 0x0072D56B
// FUNCTION: fn_20438
bool CNpcEvent::FuncFalcon(int on)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	if (on)
		CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, pc, CM_SET_EFFFECTSTATE, 0x10, 0, 0, MSGpar::CVar());
	else
		static_cast<CPC*>(pc)->CartOff();
	EventLog("FuncFalcon[ON/OFF] %d\n", on);
	return true;
}

// OFFSET: 0x0073134E
// FUNCTION: fn_20572
bool CNpcEvent::FuncPeco(int on)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	if (on)
		CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, pc, CM_SET_EFFFECTSTATE, 0x20, 0, 0, MSGpar::CVar());
	else
		static_cast<CPC*>(pc)->CartOff();
	EventLog("FuncPeco[ON/OFF] %d\n", on);
	return true;
}

// OFFSET: 0x0072C58E
// FUNCTION: fn_20383
bool CNpcEvent::FuncCheckMaxWeight(int a, int b, TokenData &out)
{
	out = 0;
	if ((unsigned int)b > 30000) {  // the base build compares unsigned: a negative count fails too
		return false;
	}
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	out = ((CPC *)pc)->IsMaxWeight(a, b);
	EventLog("FuncCheckMaxWeight %d\n", out.GetNum());
	return true;
}

// OFFSET: 0x0072C540
// FUNCTION: fn_20382
bool CNpcEvent::FuncCheckMaxCount(int a, int b, TokenData &out)
{
	out = 0;
	if ((unsigned int)b > 30000) {  // the base build compares unsigned: a negative count fails too
		return false;
	}
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	out = ((CPC *)pc)->IsMaxCount(a, b);
	EventLog("FuncCheckMaxCount %d\n", out.GetNum());
	return true;
}

// OFFSET: 0x0072C5DF
// FUNCTION: fn_20384
bool CNpcEvent::FuncCheckMaxZeny(int zeny, TokenData &out)
{
	out = 0;
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	out = ((CPC *)pc)->IsMaxZeny(zeny);
	EventLog("FuncCheckMaxZeny %d\n", out.GetNum());
	return true;
}

extern short g_mEventMaxCount;

// OFFSET: 0x007301DF
// FUNCTION: fn_20536
bool CNpcEvent::FuncMGetEventZenyName(int index, TokenData &out)
{
	if (index < 1 || index > g_mEventMaxCount) {
		EventLog("FuncMGetEventZenyName index error: %d\n", index);
		return false;
	}
	std::string name = "";
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0)
		return false;
	((CPC *)pc)->GetMEventZenyName(index, name);
	out = name;
	EventLog("FuncMGetEventZenyName %s\n", out.GetStr());
	return true;
}

// OFFSET: 0x00730115
// FUNCTION: fn_20534
bool CNpcEvent::FuncMGetEventItemName(int index, TokenData &out)
{
	if (index < 1 || index > g_mEventMaxCount) {
		EventLog("FuncMGetEventItemName index error: %d\n", index);
		return false;
	}
	std::string name = "";
	CPC *pc = (CPC *)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0)
		return false;
	pc->GetMEventItemName(index, name);
	out = name;
	EventLog("FuncMGetEventItemName %s\n", out.GetStr());
	return true;
}

// OFFSET: 0x007300C4
// FUNCTION: fn_20533
bool CNpcEvent::FuncMGetEventItemID(int index, TokenData &out)
{
	if (index < 1 || index > g_mEventMaxCount) {
		EventLog("FuncMGetEventItemID index error: %d\n", index);
	} else {
		int id = 0;
		CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
		if (pc != 0) {
			((CPC *)pc)->GetMEventItemID(index, id);
			out = id;
			EventLog("FuncMGetEventItemID %d\n", id);
			return true;
		}
	}
	return false;
}

// OFFSET: 0x00730192
// FUNCTION: fn_20535
bool CNpcEvent::FuncMGetEventZeny(int index, TokenData &out)
{
	if (index < 1 || index > g_mEventMaxCount) {
		EventLog("FuncMGetEventZeny index error: %d\n", index);
	} else {
		CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
		if (pc != 0) {
			bool zeny = ((CPC *)pc)->GetMEventZeny(index);
			out = zeny;
			EventLog("FuncMGetEventZeny %d\n", zeny);
			return zeny;
		}
	}
	return false;
}

// OFFSET: 0x00730065
// FUNCTION: fn_20532
bool CNpcEvent::FuncMGetEventItem(int index, TokenData &out)
{
	if (index < 1 || index > g_mEventMaxCount) {
		EventLog("FuncMGetEventItem index error: %d\n", index);
	} else {
		CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
		if (pc != 0) {
			int id = 0;
			short count = 0;
			bool ok = ((CPC *)pc)->GetMEventItem(index, id, count);
			out = ok ? 1 : 0;
			return true;  // 0x7300ba: also when the item wasn't found
		}
	}
	return false;
}

// OFFSET: 0x0072CB94
// FUNCTION: fn_20405
bool CNpcEvent::FuncCreateGuild(char *name)
{
	if (strlen(name) < 24 && strlen(name) != 0) {
		CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
		if (pc != 0) {
			if (!((CPC *)pc)->ReqNpcCreateGuild(name)) {
				EventLog("FuncCreateGuild Fail %s\n", name);
				return false;
			}
			EventLog("FuncCreateGuild Success %s\n", name);
			return true;
		}
	}
	return false;
}

// OFFSET: 0x0072CB5D
// FUNCTION: fn_20404
bool CNpcEvent::FuncCreateGlobalVar(char const *name, int value)
{
	if (name != 0) {
		if (strlen(name) > 24) {
			EventLog("too long globalvar name");
			return false;
		}
		if (InstanceCGlobalVarDB()->CreateGlobalVar(name, value) == 1) {
			EventLog("FuncCreateGlobalVar %s, %d\n", name, value);
			return true;
		}
		EventLog("FuncCreateGlobalVar failed! %s, %d\n", name, value);
	}
	return false;
}

// OFFSET: 0x0072E407
// FUNCTION: fn_20463
bool CNpcEvent::FuncGetGlobalVar(char const *name, TokenData &out)
{
	if (name != 0) {
		if (strlen(name) > 24) {
			char buf[128] = { 0 };
			sprintf_s(buf, sizeof(buf), "too long globalvar name (getglobalvar) %s\n", name);
			EventLog(buf);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 6255, buf);
			return false;
		}
		int value;
		int ret = InstanceCGlobalVarDB()->GetGlobalVar(name, value);
		if (ret == 1) {
			out = value;
			EventLog("FuncGetGlobalVar %s, %d\n", name, value);
			return true;
		}
		if (ret == 0) {
			char buf[128];
			sprintf_s(buf, sizeof(buf), "FuncGetGlobalVar failed! no %s in db \n", name);
			EventLog(buf);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 6274, buf);
			return false;
		}
		EventLog("FuncGetGlobalVar failed! \n", name);
	}
	return false;
}

// OFFSET: 0x00731EC7
// FUNCTION: fn_20601
bool CNpcEvent::FuncSetGlobalVar(char const *name, int value)
{
	if (name != 0) {
		if (strlen(name) > 24) {
			char buf[128] = { 0 };
			sprintf_s(buf, sizeof(buf), "too long globalvar name (setglobalvar) %s\n", name);
			EventLog(buf);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 6297, buf);
			return false;
		}
		int ret = InstanceCGlobalVarDB()->SetGlobalVar(name, value);
		if (ret == 1) {
			EventLog("FuncSetGlobalVar %s, %d\n", name, value);
			return true;
		}
		if (ret == 0) {
			char buf[128];
			sprintf_s(buf, sizeof(buf), "FuncSetGlobalVar failed! no %s in db \n", name);
			EventLog(buf);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 6314, buf);
			return false;
		}
		EventLog("FuncSetGlobalVar failed! %s\n", name);
	}
	return false;
}

// OFFSET: 0x00732EA7
// FUNCTION: fn_20642
bool CNpcEvent::FuncStrCmp(const char *a, const char *b, TokenData &out)
{
	if (strcmp(a, b) == 0) {
		out = 1;
	} else {
		out = 0;
	}
	EventLog("FuncStrCmp %s, %s, %d\n", a, b, out.GetNum());
	return true;
}

// OFFSET: 0x00732EFE
// FUNCTION: fn_20644
bool CNpcEvent::FuncStrStr(const char *a, const char *b, TokenData &out)
{
	if (strstr(a, b)) {
		out = 1;
	} else {
		out = 0;
	}
	EventLog("FuncStrStr %s, %s, %d\n", a, b, out.GetNum());
	return true;
}

// OFFSET: 0x0072CB20
// FUNCTION: fn_20403
bool CNpcEvent::FuncCreateGlobalStr(char const *name, char *value)
{
	if (name != 0 && value != 0) {
		if (strlen(name) <= 24 && strlen(value) <= 24) {
			bool ok = InstanceCGlobalVarDB()->CreateGlobalStr(name, value);
			if (ok) {
				EventLog("FuncCreateGlobalStr %s, %s\n", name, value);
			} else {
				EventLog("FuncCreateGlobalStr failed! %s, %s\n", name, value);
			}
			return ok;
		}
		EventLog("too long glovalStr name or value");
	}
	return false;
}

// OFFSET: 0x0072E300
// FUNCTION: fn_20462
bool CNpcEvent::FuncGetGlobalStr(char const *name, TokenData &out)
{
	if (name == 0) {
		return false;
	}
	// the base build caps the name at 24 chars and logs the failures to the critical log too
	if (strlen(name) > 24) {
		char buf[128] = { 0 };
		sprintf_s(buf, sizeof(buf), "too long setglobalstr name = %s\n", name);
		EventLog(buf);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 6414, buf);
		return false;
	}
	char value[24];
	memset(value, 0, sizeof(value));
	bool ok = InstanceCGlobalVarDB()->GetGlobalStr(name, value);
	if (ok) {
		out = value;
		EventLog("FuncGetGlobalStr %s, %s\n", name, value);
	} else {
		char buf[128];
		memset(buf, 0, sizeof(buf));
		sprintf_s(buf, sizeof(buf), "FuncGetGlobalStr failed! no %s in db \n", name);
		EventLog(buf);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 6431, buf);
	}
	return ok;
}

// OFFSET: 0x00731DDC
// FUNCTION: fn_20600
bool CNpcEvent::FuncSetGlobalStr(char const *name, char *value)
{
	if (name != 0 && value != 0) {
		if (strlen(name) > 24 || strlen(value) > 24) {
			char buf[128] = { 0 };
			sprintf_s(buf, sizeof(buf), "too long setglobalStr name = %s  value = %s\n", name, value);
			EventLog(buf);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 6451, buf);
			return false;
		}
		bool ok = InstanceCGlobalVarDB()->SetGlobalStr(name, value);
		if (ok) {
			EventLog("FuncSetGlobalStr %s, %s\n", name, value);
		} else {
			char buf[128];
			sprintf_s(buf, sizeof(buf), "FuncSetGlobalStr failed! no %s in db \n", name);
			EventLog(buf);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 6466, buf);
		}
		return ok;
	}
	return false;
}

// OFFSET: 0x0072D009
// FUNCTION: fn_20420
bool CNpcEvent::FuncDivorce()
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	bool ok = ((CPC *)pc)->Divorce();
	if (ok) {
		EventLog("FuncDivorce Success\n");
	} else {
		EventLog("FuncDivorce Fail\n");
	}
	return ok;
}

// OFFSET: 0x0073113B
// FUNCTION: fn_20566
bool CNpcEvent::FuncPEventAdd(int point, TokenData &out)
{
	out = 0;
	if (point <= 0) {
		return false;
	}
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	bool ok = InstanceCPEventDB()->AddPointEvent(pc->GetAccountID(), point);
	if (ok) {
		EventLog("FuncPEventAdd Success\n");
	} else {
		EventLog("FuncPEventAdd Fail\n");
	}
	out = ok;
	return ok;
}

// OFFSET: 0x00731198
// FUNCTION: fn_20567
bool CNpcEvent::FuncPEventDel(int point, TokenData &out)
{
	out = 0;
	if (point <= 0) {
		return false;
	}
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	bool ok = InstanceCPEventDB()->DelPointEvent(pc->GetAccountID(), point);
	if (ok) {
		EventLog("FuncPEventDel Success\n");
	} else {
		EventLog("FuncPEventDel Fail\n");
	}
	out = ok;
	return ok;
}

// OFFSET: 0x0072E7B6
// FUNCTION: fn_20470
bool CNpcEvent::FuncGetJobExp(int exp)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	if (exp < 0) {
		EventLog("FuncGetJobExp failed invalid jobexp:%d\n", exp);
		return false;
	}
	// the base build sends message 0x40 to the PC instead of updating the parameter directly
	CCharacterMgr::GetObj()->SendMsg(0, pc, CM_ADD_JOBEXP, exp, 0, 0, MSGpar::CVar());
	EventLog("FuncGetJobExp jobexp:%d\n", exp);
	return true;
}

// OFFSET: 0x0072D126
// FUNCTION: fn_20424
bool CNpcEvent::FuncDropJobExp(int exp)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	if (exp < 0) {
		EventLog("FuncDropJobExp failed invalid jobexp:%d\n", exp);
		return false;
	}
	pc->UpdateParameterValue(VAR_JOBEXP, -exp);
	EventLog("FuncDropJobExp jobexp:%d\n", -exp);
	return true;
}

// OFFSET: 0x0072C7E7
// FUNCTION: fn_20391
bool CNpcEvent::FuncChkSkill(int skill, TokenData &out)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	if (skill < 0) {
		EventLog("FuncChkSkill failed invalid SKID:%d\n", skill);
		return false;
	}
	out = pc->OnMsg(0, 0, CM_GET_SKILLLEVEL, skill, 0, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x0072D704
// FUNCTION: fn_20443
bool CNpcEvent::FuncGetBodyState(int state, int time)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 4);
	if (pc == 0) {
		return false;
	}
	int type = pc->GetType();
	if (type == PC_TYPE) {
		if (time < 0 || time > 600) {
			return false;
		}
		CMsg msg;
		msg.par1 = state;
		msg.par2 = time * 1000;
		msg.SetMsgID(NPC2ZMSG_HEAL);
		CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	} else if (type == NPC_MOB_TYPE) {
		switch (state) {
	case 0xaf:
		state = 0;
		break;
	case 0x1b:
		state = 1;
		break;
	case 0x1d:
		state = 2;
		break;
	case 0xb1:
		state = 3;
		break;
	case 0xb2:
		state = 4;
		break;
	case 0xb3:
		state = 5;
		break;
		default:
			EventLog("GetBODYSTATE [%d] (%d) parameter 1 is not defined\n", state, time);
			return false;
		}
		CCharacterMgr::GetObj()->SendMsg(0, pc, CM_TIME_BODYSTATE, 0, time * 1000, state, MSGpar::CVar());
	}
	EventLog("GetBODYSTATE [%d] (%d)\n", state, time);
	return true;
}

// OFFSET: 0x0072E524
// FUNCTION: fn_20465
bool CNpcEvent::FuncGetHealthState(int state, int time)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 4);
	if (pc == 0) {
		return false;
	}
	int type = pc->GetType();
	if (type == PC_TYPE) {
		if (time < 0 || time > 600) {
			return false;
		}
		CMsg msg;
		msg.par1 = state;
		msg.par2 = time * 1000;
		msg.SetMsgID(NPC2ZMSG_HEAL);
		CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	} else if (type == NPC_MOB_TYPE) {
		switch (state) {
	case 0xb0:
		state = 0;
		break;
	case 0x1a:
		state = 1;
		break;
	case 0x1c:
		state = 2;
		break;
	case 0x1e:
		state = 4;
		break;
	case 0x1f:
		state = 8;
		break;
	case 0xb4:
		state = 16;
		break;
	case 0xb5:
		state = 64;
		break;
		default:
			EventLog("GetHEALTHSTATE [%d] (%d) parameter 1 is not defined\n", state, time);
			return false;
		}
		CCharacterMgr::GetObj()->SendMsg(0, pc, CM_TIME_HEALTHSTATE, 0, time * 1000, state, MSGpar::CVar());
	}
	EventLog("GetHEALTHSTATE [%d] (%d)\n", state, time);
	return true;
}

// OFFSET: 0x00733701
// FUNCTION: fn_20655
bool CNpcEvent::FuncUseSkillToPC(int skill, int level, int b, int c)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc != 0 && level <= 10 && c <= 99) {
		CMsg msg;
		msg.par1 = skill;
		msg.par2 = level;
		msg.par3 = b;
		msg.SetMsgID(NPC2ZMSG_USESKILL_TO_PC);
		msg.par4 = c;
		CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
		return true;
	}
	return false;
}

// OFFSET: 0x0072F3FC
// FUNCTION: fn_20506
bool CNpcEvent::FuncIsBaby(TokenData &out)
{
	CMsg in;
	CMsg res;
	in.SetMsgID(MSG_REQVAR);
	in.par1 = 0x13;
	CCharacterMgr::GetObj()->GetVar(m_pcId, &in, &res);
	if (g_mapBabyJob2Normal.find(res.par1) != g_mapBabyJob2Normal.end())
		out = 1;
	else
		out = 0;
	EventLog("FuncIsBaby [%d]\n", out.GetNum());
	return true;
}

// OFFSET: 0x0072E877
// FUNCTION: fn_20473
bool CNpcEvent::FuncGetLotto(int index, TokenData &out)
{
	int value;
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc != 0) {
		if (index >= 1 && index <= 6) {
			value = 0;
			if (((CPC *)pc)->GetLotto(index, value) == 1) {
				out = value;
				EventLog("FuncGetLotto [%d] return %d\n", index, value);
				return true;
			}
			EventLog("FuncGetLotto [%d] db error\n", index);
			return false;
		}
		EventLog("FuncGetLotto [%d] index error\n", index);
	}
	return false;
}

// OFFSET: 0x0073210D
// FUNCTION: fn_20606
bool CNpcEvent::FuncSetLotto(int a, int b, int c, int d, int e, int f)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc != 0) {
		if (a > 0 && b > 0 && c > 0 && d > 0 && e > 0 && f > 0) {
			if (((CPC *)pc)->SetLotto(a, b, c, d, e, f) == true) {
				EventLog("FuncSetLotto (%d,%d,%d,%d,%d,%d) AID:%d success\n", a, b, c, d, e, f, m_pcId);
				return true;
			}
			EventLog("FuncSetLotto (%d,%d,%d,%d,%d,%d) AID:%d DB error\n", a, b, c, d, e, f, m_pcId);
			return false;
		}
		EventLog("FuncSetLotto (%d,%d,%d,%d,%d,%d) AID:%d parameter error\n", a, b, c, d, e, f, m_pcId);
	}
	return false;
}

// OFFSET: 0x0072F36F
// FUNCTION: fn_20502
bool CNpcEvent::FuncInitLotto()
{
	CCharacterMgr::GetObj()->InitLotto();
	return true;
}

// OFFSET: 0x00731072
// FUNCTION: fn_20562
bool CNpcEvent::FuncOpenAuction()
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, m_pcId, CM_OPENAUCTION, 0, 0, 0, MSGpar::CVar());
	EventLog("OpenAuction\n");
	return true;
}

// FOLDED: fn_00608
bool CNpcEvent::FuncOpenMailing()
{
	return true;
}

// OFFSET: 0x00732F23
// FUNCTION: fn_20645
bool CNpcEvent::FuncStripPC(int time)
{
	CPC *pc = (CPC *)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == 0) {
		return false;
	}
	if (pc->GetEquipItem(LOCATION_RARM))
		pc->TakeOffEquip(LOCATION_RARM);
	if (pc->GetEquipItem(LOCATION_LARM))
		pc->TakeOffEquip(LOCATION_LARM);
	if (pc->GetEquipItem(LOCATION_BODY))
		pc->TakeOffEquip(LOCATION_BODY);
	if (pc->GetEquipItem(LOCATION_HEAD2))
		pc->TakeOffEquip(LOCATION_HEAD2);
	int ms = time * 1000;
	pc->SetEffective(EFST_NOEQUIPWEAPON, ms, 1, 0, 0, 0);
	pc->SetEffective(EFST_NOEQUIPSHIELD, ms, 1, 0, 0, 0);
	pc->SetEffective(EFST_NOEQUIPARMOR, ms, 1, 0, 0, 0);
	pc->SetEffective(EFST_NOEQUIPHELM, ms, 1, 0, 0, 0);
	pc->CheckWeaponState();
	EventLog("StriptPC %d\n", time);
	return true;
}

// OFFSET: 0x00732511
// FUNCTION: fn_20614
bool CNpcEvent::FuncSetNumArray(int index, int value)
{
	m_numArray[index] = value;
	EventLog("SetNumArray %d %d\n", index, value);
	return true;
}

// OFFSET: 0x0072F0BD
// FUNCTION: fn_20492
bool CNpcEvent::FuncGetNumArray(int index, TokenData &out)
{
	out = m_numArray[index];
	EventLog("GetNumArray %d return %d\n", index, out.GetNum());
	return true;
}

// OFFSET: 0x00732BD2
// FUNCTION: fn_20638
bool CNpcEvent::FuncShuffleNumbers(int from, int to)
{
	if (from >= to) {
		EventLog("ShuffleNumbers %d %d illegal parameters\n", from, to);
		return false;
	}
	std::vector<int> numbers;
	int count = to - from + 1;
	int i;
	for (i = 0; i < count; i++)
		numbers.push_back(from + i);
	std::random_shuffle(numbers.begin(), numbers.end());
	for (i = 0; i < count; i++)
		m_numArray[i + 1] = numbers[i];
	EventLog("ShuffleNumbers %d %d\n", from, to);
	return true;
}

void TrimLeft(char* str);  // NpcEvent.cpp
void TrimRight(char* str);

// a map name with the ".gat" ending, lower case
// OFFSET: 0x00735E92
// FUNCTION: fn_20704
void SetMapName(char* out , size_t size, const char* zone)
{
	 _snprintf_s(out, size, _TRUNCATE, "%s.gat", zone);  // 0x735e92
	_mbslwr((unsigned char*)out);
}

// OFFSET: 0x0072C06D
// FUNCTION: fn_20367
bool CNpcEvent::FuncCallMonster(char* zone, int mobId, char* name, int x, int y, int xSize, int ySize, int count,
	bool tomb)
{
	int type = g_monParameter.GetMonsterType(mobId);
	if (type == -1) {
		EventLog("callmonster invalid mobID[%d] %s %s\n", mobId, zone, name);
		return false;
	}
	PACKET_NZ_NEWNPC pkt = {0};
	pkt.NAID = 0;
	pkt.xPos = (short)x;
	pkt.yPos = (short)y;
	pkt.xSize = (unsigned char)xSize;
	pkt.ySize = (unsigned char)ySize;
	pkt.force = true;
	pkt.spriteType = (short)mobId;
	pkt.direction = 0;
	pkt.npcType = (unsigned char)type;
	pkt.RegenMinTime = 1;
	pkt.RegenMaxTime = 1;
	pkt.RegenType = 0;
	SetMapName(pkt.mapName , sizeof(pkt.mapName), zone);
	memcpy_s(pkt.NPCName, 0x18, name, 0x18);
	pkt.NPCName[0x17] = 0;
	if (count == 0)
		count = 1;
	for (int i = 0; i < count; ++i) {
		CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&pkt, m_npcId, 0);
		if (npc != NULL)
			npc->m_TombInfo.bUse = tomb;
	}
	EventLog("callmonster %s %d %s %d %d parent:%d\n", zone, mobId, name, x, y, m_npcId);
	return true;
}

// OFFSET: 0x00730615
// FUNCTION: fn_20545
bool CNpcEvent::FuncMdungeon_OpenState(int type, TokenData& ret)
{
	switch (type) {
	case 0: {
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
		if (pc != NULL)
			MemorialDungeon::SendPacket_ZI_MEMORIALDUNGEON_OPENSTATE(PACKET_ZI_MEMORIALDUNGEON_OPENSTATE::REQUEST_CLOSE,
				pc->GetCharacterID(), pc->GetAccountID());
		break;
	}
	case 1: {
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
		if (pc != NULL)
			MemorialDungeon::SendPacket_ZI_MEMORIALDUNGEON_OPENSTATE(PACKET_ZI_MEMORIALDUNGEON_OPENSTATE::REQUEST_OPEN,
				pc->GetCharacterID(), pc->GetAccountID());
		break;
	}
	case 3: {
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
		if (pc != NULL)
			MemorialDungeon::SendPacket_ZI_MEMORIALDUNGEON_OPENSTATE(PACKET_ZI_MEMORIALDUNGEON_OPENSTATE::REQUEST_UPDATE,
				pc->GetCharacterID(), pc->GetAccountID());
		break;
	}
	}
	switch (CMemorialDungeonMgr::GetObj()->GetOpenState()) {
	case CMemorialDungeonMgr::OPENSTATE_UNKNOWN:
		ret = 3;
		break;
	case CMemorialDungeonMgr::OPENSTATE_OPEN:
		ret = 1;
		break;
	default:
		ret = 0;
		break;
	}
	return true;
}

// OFFSET: 0x007305A4
// FUNCTION: fn_20544
bool CNpcEvent::FuncMdungeon_List(const char* name, const char*, const char*)
{
	char buf[261] = { 0 };
	_snprintf(buf, 260, "%s(%d)", name, CMemorialDungeonMgr::GetObj()->GetCount());
	FuncDialog(buf, 0);
	return true;
}

// OFFSET: 0x0072E661
// FUNCTION: fn_20467
bool CNpcEvent::FuncGetItem2(int item, int count, int par4, int par5)
{
	CMsg msg;
	if (count <= 0) {
		EventLog("get item(2) [%d] + (%d) - zero or minus value not allowed\n", item, count);
		return false;
	}
	Wait(4, 5);
	msg.SetMsgID(NPC2ZMSG_CHANGEITEM);
	msg.par1 = item;
	msg.par2 = count;
	msg.par3 = (int)this;
	msg.par4 = par4;
	msg.par5 = par5;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("getitem2 [%d] + (%d)\n", item, count);
	return true;
}

// OFFSET: 0x0072D621
// FUNCTION: fn_20441
bool CNpcEvent::FuncGetArenaEventSize(TokenData& ret)
{
	ret = 0;
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, 1);
	if (npc != NULL)
		ret = npc->GetRoomSize();
	EventLog("FuncGetArenaEventSize : %d\n", ret.GetNum());
	return true;
}

// OFFSET: 0x00730F4B
// FUNCTION: fn_20556
bool CNpcEvent::FuncNpc(NpcSvrNpcInfo* info, bool flag)
{
	return FuncNpc2(info, flag) >= 1 ? true : false;
}

// OFFSET: 0x00730B05
// FUNCTION: fn_20551
bool CNpcEvent::FuncMob(int id, NpcSvrNpcInfo* info)  // ASB7: 0x730b05
{
	g_monParameter.SetMonsterNameAndAIType(id, info->name.c_str(), info->type);
	return true;
}

// OFFSET: 0x00733E6D
// FUNCTION: fn_20667
CAgitMapRes* CNpcEvent::GetAgit(char* name)
{
	CMapRes* mapRes;
	if (name == NULL) {
		CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, 1);
		if (npc == NULL)
			return NULL;
		mapRes = npc->m_mapRes;
	} else {
		char mapName[256] = { 0 };
		SetMapName(mapName , sizeof(mapName), name);
		mapRes = InstanceCMapResMgr()->GetMapRes(mapName);
		if (mapRes == NULL)
			return NULL;
	}
	if (mapRes->IsAgit() == true)
		return (CAgitMapRes*)mapRes;
	return NULL;
}

// OFFSET: 0x0072BB81
// FUNCTION: fn_20357
bool CNpcEvent::FuncAgitGet(char* name, int key, TokenData& ret)
{
	if (name != NULL && (key == 8 || key == 9 || key == 10 || key == 11))
	{
		char mapName[256] = { 0 };
		SetMapName(mapName, sizeof(mapName), name);
		int type;
		const int value = CAgitMapRes::GetProPertyByMapName(mapName, key, type);
		if (type == 0)
			ret = value;
		else
			ret = (const char*)value;
	}
	else
	{
		CAgitMapRes* agit = GetAgit(name);
		if (agit == NULL)
			return false;
		const CAgitMapRes::PROPERTY property = agit->GetProperty(key);
		if (property.type == 0)
			ret = property.value;
		else
			ret = (const char*)(int)property.value;
	}
	return true;
}

// OFFSET: 0x0072BD1C
// FUNCTION: fn_20361
bool CNpcEvent::FuncAgitSet(int key, int value)
{
	CAgitMapRes* agit = GetAgit(NULL);
	if (agit == NULL)
		return false;
	return agit->SetProperty(key, value) == 1;
}

// OFFSET: 0x0072BB54
// FUNCTION: fn_20356
bool CNpcEvent::FuncAgitFunc(int func, int a, int b)
{
	CAgitMapRes* agit = GetAgit(NULL);
	if (agit == NULL)
		return false;
	return agit->Method(func, a, b) == 1;
}

// OFFSET: 0x0072BC60
// FUNCTION: fn_20358
bool CNpcEvent::FuncAgitNpcGet(int npc, int key, TokenData& ret)
{
	CAgitMapRes* agit = GetAgit(NULL);
	if (agit != NULL) {
		int value;
		int type;
		if (agit->NpcGetProperty(npc, key, &value, &type) != 0) {
			if (type == 0)
				ret = (int)value;
			else
				ret = (const char*)value;
			return true;
		}
		ret = 0;
	}
	return false;
}

// OFFSET: 0x0072BCB2
// FUNCTION: fn_20359
bool CNpcEvent::FuncAgitNpcSet(int npc, int key, int value)
{
	CAgitMapRes* agit = GetAgit(NULL);
	if (agit == NULL)
		return false;
	return agit->NpcSetProperty(npc, key, value) == 1;
}

// OFFSET: 0x0072BCDF
// FUNCTION: fn_20360
bool CNpcEvent::FuncAgitRegister(char* name)
{
	CAgitMapRes* agit = GetAgit(name);
	if (agit == NULL)
		return false;
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, 1);
	if (npc == NULL)
		return false;
	agit->RegisterNPC(npc);
	return true;
}

// OFFSET: 0x0072BA44
// FUNCTION: fn_20354
bool CNpcEvent::FuncAgitEmblemFlag(char* name)
{
	char mapName[256] = { 0 };
	SetMapName(mapName , sizeof(mapName), name);
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, 1);
	if (npc == NULL)
		return false;
	return CAgitMapRes::RegisterFlag(mapName, npc);
}

// OFFSET: 0x0072BD71
// FUNCTION: fn_20363
bool CNpcEvent::FuncBroadcast(bool blue, char *color, int fontType, int fontSize, int fontAlign, int fontY, char *text)
{
	BROADCAST_INFO info;
	CMsg msg;
	info.flag = 0;
	if (blue) {
		info.command = HEADER_ZI_BROADCAST;
		msg.SetMsgID(NPC2ZMSG_BROADCASTINSERVER);
	} else {
		info.command = HEADER_ZC_BROADCAST2;
		msg.SetMsgID(NPC2ZMSG_BROADCASTINTHEMAP2);
	}
	msg.par1 = (int)&info;
	sscanf(color, "%x", &info.color);
	info.fontType = (short)fontType;
	info.fontSize = (short)fontSize;
	info.fontAlign = (short)fontAlign;
	info.fontY = (short)fontY;
	info.text = text;
	if (strlen(text) > 0x100) {
		EventLog("FuncBroadcast : too long string\n");
		return true;
	}
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncBroadcast : %s\n", text);
	return true;
}

// OFFSET: 0x0072ED58
// FUNCTION: fn_20485
bool CNpcEvent::FuncGetNeighborPcNumber(int range, TokenData& ret)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, 1);
	if (npc == NULL)
		return false;
	ret.Set((int)npc->GetNeighborPcNumber(range));
	EventLog("FuncGetNeighborPcNumber %d, %d\n", range, ret.GetNum());
	return true;
}

// OFFSET: 0x0073368C
// FUNCTION: fn_20654
bool CNpcEvent::FuncUpgradeGuildLevel()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	unsigned long gid = pc->GetCharacterID();
	int gdid = 0;
	pc->GetParameterValue(VAR_GDID, gdid);
	CGuild* guild = g_ZGuildMgr.SearchGuild(gdid);
	if (guild == NULL)
		return false;
	int level = guild->GetLevel();
	if (level >= 2)
		return false;
	int exp = g_expParameter.GetGuildNextExp((short)level);
	g_ZGuildMgr.AddGuildExp(gdid, gid, exp);
	EventLog("FuncUpgradeGuildLevel gid:%d, gdid:%d, level:%d, exp:%d\n", gid, gdid, level, exp);
	return true;
}

// OFFSET: 0x007311F5
// FUNCTION: fn_20568
bool CNpcEvent::FuncPEventGet(TokenData& ret)
{
	ret = 0;
	int point = 0;
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	if (pc->m_noPointEvent != 0)
		return false;
	int result = InstanceCPEventDB()->GetPointEvent(pc->GetAccountID(), point);
	if (result == -1)
		pc->m_noPointEvent = 1;
	if (result == 1)
		EventLog("FuncPEventGet Success(AID : %d, Point : %d)\n", pc->GetAccountID(), point);
	else if (result == -1)
		EventLog("FuncPEventGet NotExist(AID : %d)\n", pc->GetAccountID());
	else
		EventLog("FuncPEventGet Fail(AID : %d)\n", pc->GetAccountID());
	ret = point;
	return true;
}

// FOLDED: fn_20565
bool CNpcEvent::FuncPCDataMoveTo_Sakray()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	pc->PCDataMoveToPVP();
	return true;
}

// OFFSET: 0x007314D0
// FUNCTION: fn_20577
bool CNpcEvent::FuncPushPC(int dir, int dist)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	int y;
	int x;
	PosInfo pos;
	pc->GetParameterValue(VAR_CURXPOS, x);
	pc->GetParameterValue(VAR_CURYPOS, y);
	pc->GetPushedPosition2(x, y, dir, dist, pos);
	CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MOVE_STOP, pos.x, pos.y, 1, MSGpar::CVar());
	EventLog("PushPC %d %d\n", dir, dist);
	return true;
}

// OFFSET: 0x0072F872
// FUNCTION: fn_20517
bool CNpcEvent::FuncItemDown(int item, int count, int x, int y)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, 1);
	if (npc == NULL)
		return false;
	npc->CreateItemOnMap((ITEMID)item, count, x, y);
	EventLog("ItemDown %d %d %d %d\n", item, count, x, y);
	return true;
}

// OFFSET: 0x0073131F
// FUNCTION: fn_20571
bool CNpcEvent::FuncPartyName(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	ret = (const char*)pc->m_characterInfo.partyID;
	EventLog("PartyName %s\n", ret.GetStr());
	return true;
}

// OFFSET: 0x0072C454
// FUNCTION: fn_20379
bool CNpcEvent::FuncChangeSpeed(int speed, int sec)
{
	if (speed <= 0) {
		EventLog("ChangeSpeed %d %% %d sec. invalid parameter!\n", speed, sec);
		return false;
	}
	if (sec < 0)
		sec = 0;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 4);
	if (ch == NULL)
		return false;
	int type = ch->GetType();
	if (type == NPC_MOB_TYPE || type == PC_TYPE) {
		ch->UpdateParameterValue(VAR_CHANGESPEED, speed);  // the speed amount in percent
		ch->UpdateParameterValue(VAR_CHANGESPEEDTIME, timeGetTime() + sec * 1000);  // until when
		EventLog("ChangeSpeed %d %% %d sec\n", speed, sec);
	}
	return true;
}

// OFFSET: 0x0072F667
// FUNCTION: fn_20514
bool CNpcEvent::FuncIsSiegeTime(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc != NULL)
	{
		ret = CSiegeMgr::GetObj()->IsSiege(pc->IsItPossible(0x20));
	}
	// the cut passes the TokenData itself by value to the log, not its number
	EventLog("IsSiegeTime %d \n", ret);
	return true;
}

// OFFSET: 0x0072C769
// FUNCTION: fn_20389
bool CNpcEvent::FuncCheckSiegeTime(int type, TokenData& ret)
{
	ret = CSiegeMgr::GetObj()->IsSiege(type);
	return true;
}

// OFFSET: 0x0072CAA5
// FUNCTION: fn_20401
bool CNpcEvent::FuncConsumeSpecialItem(int item)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_CONSUMESPECIALITEM, item, 0, 0, MSGpar::CVar());
	EventLog("ConsumeSpecialItem %d \n", item);
	return true;
}

// OFFSET: 0x0073201A
// FUNCTION: fn_20604
bool CNpcEvent::FuncSetItemPartyInMap(int item, int count)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	int mapId;
	pc->GetParameterValue(VAR_MAPID, mapId);
	for (std::list<unsigned long>::iterator it = pc->m_groupMember.begin(); it != pc->m_groupMember.end(); ++it) {
		CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member == NULL)
			continue;
		int memberMapId;
		member->GetParameterValue(VAR_MAPID, memberMapId);
		if (memberMapId == mapId) {
			CMsg msg;
			msg.SetMsgID(NPC2ZMSG_SETITEM);
			msg.par1 = item;
			msg.par2 = count;
			CCharacterMgr::GetObj()->SendMsgFromNPCServer(member->GetAccountID(), m_npcId, &msg, 0, 0);
		}
	}
	EventLog("SetItemPartyInMap %d %d \n", item, count);
	return true;
}

// OFFSET: 0x0072F559
// FUNCTION: fn_20511
bool CNpcEvent::FuncIsHuntingListFull(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	if (pc->m_huntingList.IsHuntingListFull() == true)
		ret = 1;
	else
		ret = 0;
	EventLog("IsHuntingListFull return %d \n", ret.GetNum());
	return true;
}

// OFFSET: 0x0072D5B1
// FUNCTION: fn_20439
bool CNpcEvent::FuncFindHuntingList(int mobId, TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	ret = pc->m_huntingList.FindHuntingList(mobId);
	EventLog("FindHuntingList %d return %d \n", mobId, ret.GetNum());
	return true;
}

// OFFSET: 0x0072B908
// FUNCTION: fn_20349
bool CNpcEvent::FuncAddHuntingList(int mobId)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	int result = pc->m_huntingList.AddHuntingList(mobId);
	if (result == 0)
		EventLog("AddHuntingList %d success \n", mobId);
	else if (result == 1)
		EventLog("AddHuntingList %d fail. list full\n", mobId);
	else if (result == 2)
		EventLog("AddHuntingList %d fail. already exist\n", mobId);
	return true;
}

// OFFSET: 0x0072CC91
// FUNCTION: fn_20409
bool CNpcEvent::FuncDeleteHuntingList(int mobId)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	// the cut calls CTimeList::DeleteTimeList here: the base build folds the two identical bodies
	if (pc->m_huntingList.DeleteHuntingList(mobId) == true)
		EventLog("DeleteHuntingList %d success.\n", mobId);
	else
		EventLog("DeleteHuntingList %d fail.\n", mobId);
	return true;
}

// OFFSET: 0x0072CF1D
// FUNCTION: fn_20418
bool CNpcEvent::FuncDisplayHuntingList(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	std::string out;
	pc->m_huntingList.DisplayHuntingList(out);
	ret = out.c_str();
	EventLog("DisplayHuntingList %s \n", out.c_str());
	return true;
}

// OFFSET: 0x0072CEA7
// FUNCTION: fn_20417
bool CNpcEvent::FuncDisplayHuntingList2(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	std::string out;
	pc->m_huntingList.DisplayHuntingList2(out);
	ret = out.c_str();
	EventLog("DisplayHuntingList2 %s \n", out.c_str());
	return true;
}

// OFFSET: 0x00731F9F
// FUNCTION: fn_20602
bool CNpcEvent::FuncSetHuntingList(int mobId, int count)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	if (count < 0)
		count = 0;
	if (pc->m_huntingList.SetHuntingList(mobId, count) == true)
		EventLog("SetHuntingList %d %d. success\n", mobId, count);
	else
		EventLog("SetHuntingList %d %d. fail\n", mobId, count);
	return true;
}

// OFFSET: 0x0072C84C
// FUNCTION: fn_20393
bool CNpcEvent::FuncClearHuntingList()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	// the cut calls CTimeList::ClearTimeList here: the base build folds the two identical bodies
	pc->m_huntingList.ClearHuntingList();
	return true;
}

// OFFSET: 0x0072B806
// FUNCTION: fn_20344
bool CNpcEvent::FUNCUseHuntingList(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	ret = pc->m_huntingList.UseHuntingList();
	EventLog("FUNCUseHuntingList return %d\n", ret.GetNum());
	return true;
}

// OFFSET: 0x0072B7C8
// FUNCTION: fn_20343
bool CNpcEvent::FUNCCheckHuntingList(int mobId, TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL || mobId < 1)
		return false;
	ret = pc->m_huntingList.CheckHuntingList(mobId);
	EventLog("FUNCCheckHuntingList mob %d   return   %d\n", mobId, ret.GetNum());
	return true;
}

// OFFSET: 0x0072F6A9
// FUNCTION: fn_20515
bool CNpcEvent::FuncIsTimeListFull(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	if (pc->m_timeList.IsTimeListFull() == true)
		ret = 1;
	else
		ret = 0;
	EventLog("IsTimeListFull return %d \n", ret.GetNum());
	return true;
}

// OFFSET: 0x0072D5E9
// FUNCTION: fn_20440
bool CNpcEvent::FuncFindTimeList(int index, TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	ret = (int)pc->m_timeList.FindTimeList(index);
	EventLog("FindTimeList %d return %d \n", index, ret.GetNum());
	return true;
}

// OFFSET: 0x0072BA15
// FUNCTION: fn_20353
bool CNpcEvent::FuncAddTimeList(int index)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	int result = pc->m_timeList.AddTimeList(index);
	if (result == 0)
		EventLog("AddTimeList %d success \n", index);
	else if (result == 1)
		EventLog("AddTimeList %d fail. list full\n", index);
	else if (result == 2)
		EventLog("AddTimeList %d fail. already exist\n", index);
	return true;
}

// OFFSET: 0x0072CCC0
// FUNCTION: fn_20410
bool CNpcEvent::FuncDeleteTimeList(int index)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	if (pc->m_timeList.DeleteTimeList(index) == true)
		EventLog("DeleteTimeList %d success.\n", index);
	else
		EventLog("DeleteTimeList %d fail.\n", index);
	return true;
}

// OFFSET: 0x0072CF93
// FUNCTION: fn_20419
bool CNpcEvent::FuncDisplayTimeList(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	std::string out;
	pc->m_timeList.DisplayTimeList(out);
	ret = out.c_str();
	EventLog("DisplayTimeList %s \n", out.c_str());
	return true;
}

// OFFSET: 0x007329EA
// FUNCTION: fn_20632
bool CNpcEvent::FuncSetTimeList(int index, int time)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	if (pc->m_timeList.SetTimeList(index, time) == true)
		EventLog("SetTimeList %d %d. success\n", index, time);
	else
		EventLog("SetHuntingList %d %d. fail\n", index, time);  // the cut's text, the hunting list's
	return true;
}

// OFFSET: 0x0072C871
// FUNCTION: fn_20394
bool CNpcEvent::FuncClearTimeList()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	pc->m_timeList.ClearTimeList();
	EventLog("ClearTimeList\n");
	return true;
}

void SetMapName(char* out , size_t size, const char* zone);  // NpcEvent.cpp file-local helpers (part A, top of NpcEvent.cpp)
void TrimLeft(char* str);
void TrimRight(char* str);

// OFFSET: 0x0072C351
// FUNCTION: fn_20375
bool CNpcEvent::FuncChangeCellType(int x, int y, int type)
{
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;

	CMapRes* mapRes = npc->GetMapRes();
	if (mapRes == NULL)
		return false;

	if (type != 0 && type != 1 && type != 5)
	{
		EventLog("ChangeCellType %d %d %d. fail. type illegal\n", x, y, type);
	}
	else
	{
		InstanceCMapResMgr()->UpdateTileInfo(mapRes, x, y, type, 0);
		EventLog("ChangeCellType %d %d %d\n", x, y, type);
	}
	return true;
}

// OFFSET: 0x0072D849
// FUNCTION: fn_20446
bool CNpcEvent::FuncGetCellType(int x, int y, TokenData& ret)
{
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;

	CMapRes* mapRes = npc->GetMapRes();
	if (mapRes == NULL)
		return false;

	ret = mapRes->GetCellType(x, y);
	EventLog("GetCellType %d %d return %d\n", x, y, ret.GetNum());
	return true;
}

// OFFSET: 0x007306DC
// FUNCTION: fn_20546
bool CNpcEvent::FuncMdungeon_Subscription(const char* dungeonName, TokenData& ret)
{
	if (dungeonName == NULL)
	{
		ret = 0;
		return true;
	}

	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
	{
		ret = 0;
		return true;
	}
	if (pc->m_characterInfo.isGroupMaster == 0)
	{
		ret = 0;
		return true;
	}

	const int bufSize = 77 + strlen(dungeonName);
	unsigned char* buf = (unsigned char*)_malloca(bufSize);
	if (buf == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 7590, "Stack Memory Buffer is NULL.");
		return false;
	}

	NMemoryHelper helper(buf, bufSize);
	// ZI_MEMORIALDUNGEON_SUBSCRIPTION2: header, length, partyName[61], GRID, AID, GID, then the dungeon name
	unsigned char* packet = (unsigned char*)helper.Get(77);
	*(short*)packet = HEADER_ZI_MEMORIALDUNGEON_SUBSCRIPTION2;
	_snprintf_s((char*)packet + 4, 61, _TRUNCATE, "unknown");

	int GRID = 0;
	pc->GetParameterValue(VAR_GROUPID, GRID);
	*(int*)(packet + 65) = GRID;
	*(int*)(packet + 69) = pc->GetAccountID();
	*(unsigned long*)(packet + 73) = pc->GetCharacterID();

	unsigned char* name = (unsigned char*)helper.Get((int)strlen(dungeonName));
	memcpy_s(name, strlen(dungeonName), dungeonName, strlen(dungeonName));

	const short length = (short)helper.GetUsedBytes();
	*(short*)(packet + 2) = length;
	C2InterServerClient::GetObj()->Send(length, (const char*)packet);
	NFileLog* log = g_cpInstantMapTraceLog;
	WriteInstantMapTrace(log, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 0x1a5a, 0, GRID, "Subscription Request AID(%d) [%s]", pc->GetAccountID(), dungeonName);
	MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 0x1dba, 0, GRID,
		"Subscription Request AID(%d) [%s]", pc->GetAccountID(), dungeonName);
	_freea(buf);

	ret = 1;
	EventLog("FuncMdungeon_Subscription dungeonName %s grid =%d, aid =%d, gid = %d \n", dungeonName, GRID, pc->GetAccountID(), pc->GetCharacterID());
	return true;
}

// OFFSET: 0x00730457
// FUNCTION: fn_20542
bool CNpcEvent::FuncMdungeon_Enter(const char* dungeonName, TokenData& ret)
{
	ret = 3;

	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return true;

	int GRID = 0;
	pc->GetParameterValue(VAR_GROUPID, GRID);
	if (GRID == 0)
	{
		ret = 1;
		EventLog("FuncMdungeon_Enter Not Party Player dungeonName = %s, partyid = %d\n", dungeonName, 0);
		return true;
	}

	if (!CMemorialDungeonMgr::GetObj()->Exist(GRID, std::string(dungeonName)))
	{
		ret = 2;
		EventLog("FuncMdungeon_Enter Find Not Dungeon dungeonName = %s \n", dungeonName);
		return true;
	}

#pragma pack(push, 1)
	struct PACKET_ZI_MEMORIALDUNGEON_ENTER
	{
		short PacketType;
		unsigned long GID;
		unsigned long AID;
	};
#pragma pack(pop)
	PACKET_ZI_MEMORIALDUNGEON_ENTER packet = { 0 };
	packet.PacketType = HEADER_ZI_MEMORIALDUNGEON_VISA;
	packet.AID = pc->GetAccountID();
	packet.GID = pc->GetCharacterID();
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);

	ret = 0;
	EventLog("FuncMdungeon_Enter dungeonName = %s GRID =%d, aid = %d, gid = %d\n", dungeonName, GRID, pc->GetAccountID(), pc->GetCharacterID());
	return true;
}

// OFFSET: 0x0072F143
// FUNCTION: fn_20494
bool CNpcEvent::FuncGetPayType(TokenData& ret)
{
	CPC* pc = dynamic_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE));
	if (pc == NULL)
		return false;

	ret = pc->m_PersonalInfo.PayType;
	EventLog("GetPayType  return %d\n", ret);  // the cut passes the TokenData itself (36-byte copy)
	return true;
}

// OFFSET: 0x0072D8C8
// FUNCTION: fn_20448
bool CNpcEvent::FuncGetConnectionArea(TokenData& ret)
{
	CPC* pc = dynamic_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE));
	if (pc == NULL)
		return false;

	ret = pc->m_PersonalInfo.ConnectionArea;
	EventLog("GetConnectionArea  return %d\n", ret);  // the cut passes the TokenData itself (36-byte copy)
	return true;
}

// OFFSET: 0x0072D90D
// FUNCTION: fn_20449
bool CNpcEvent::FuncGetConnectionState(TokenData& ret)
{
	CPC* pc = dynamic_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE));
	if (pc == NULL)
		return false;

	ret = pc->m_PersonalInfo.ConnectionState;
	EventLog("ConnectionState  return %d\n", ret);  // the cut passes the TokenData itself (36-byte copy)
	return true;
}

// OFFSET: 0x0072F1FE
// FUNCTION: fn_20497
bool CNpcEvent::FuncGetPetEgg(int mobId)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	int result = pc->GetPetEgg(mobId);
	if (result == 0)
		EventLog("GetPetEgg  %d\n", mobId);
	else if (result == 1)
		EventLog("GetPetEgg  %d failed 1 check mobname\n", mobId);
	else if (result == 2)
		EventLog("GetPetEgg  %d failed 2 check mobname\n", mobId);
	else if (result == 3)
		EventLog("GetPetEgg  %d failed 3 check mobname\n", mobId);
	return true;
}

// OFFSET: 0x0072C2D0
// FUNCTION: fn_20373
bool CNpcEvent::FuncCashItem(char* name)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_CASHTRADERCMD);
	msg.par1 = (int)name;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("Cash Shop Name %s\n", name);
	return true;
}

// OFFSET: 0x00731598
// FUNCTION: fn_20579
bool CNpcEvent::FuncRefinery(int part, TokenData& ret)
{
	if (FuncGetEquipIsSuccessRefinery(part, ret, false))
	{
		if (ret.GetNum() == 1)
			return FuncSuccessRefItem(part);
		return FuncFailedRefItem(part);
	}
	return false;
}

// OFFSET: 0x007316CE
// FUNCTION: fn_20582
bool CNpcEvent::FuncRelaodMobileEvent()
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_RELOADMOBILE_EVENT);
	msg.par1 = m_pcId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	return true;
}

// OFFSET: 0x00732989
// FUNCTION: fn_20630
bool CNpcEvent::FuncSetTempTime(int index)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc != NULL)
	{
		pc->SetScriptTime(index);
		return true;
	}
	return false;
}

// OFFSET: 0x0072D231
// FUNCTION: fn_20427
bool CNpcEvent::FuncElapseTempTime(int index, TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc != NULL)
	{
		int elapsed = 0;
		const int start = pc->GetScriptTime(index);
		if (start != -1)
			elapsed = timeGetTime() - start;
		ret = elapsed;
		return true;
	}
	ret = -1;
	return true;
}

// OFFSET: 0x0072E613
// FUNCTION: fn_20466
bool CNpcEvent::FuncGetInventoryRemainCount(int itemId, int count, TokenData& ret)
{
	ret = 0;
	if ((unsigned int)count > 30000)
		return true;

	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	ret = pc->IsInventoryRemainCount(itemId, count);
	return true;
}

// OFFSET: 0x007325A2
// FUNCTION: fn_20617
bool CNpcEvent::FuncSetQuest(int questId)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_QUEST_EVENTITEM);
	msg.par1 = 7;
	msg.par2 = questId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("SetQuest [%d] \n", questId);
	return true;
}

// OFFSET: 0x0072F468
// FUNCTION: fn_20507
bool CNpcEvent::FuncIsBeginQuest(int questId, TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	ret = pc->m_questEvent.IsBeginQuest(questId);
	EventLog("IsBeginQuest [%d] Return Val [%d]\n", questId, ret.GetNum());
	return true;
}

// OFFSET: 0x0072C6F9
// FUNCTION: fn_20387
bool CNpcEvent::FuncCheckQuest_Hunting(int questId, TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	ret = pc->m_questEvent.CheckQuest_Hunting(questId);
	EventLog("CheckQuest_Hunting [%d] Return Val [%d]\n", questId, ret.GetNum());
	return true;
}

// OFFSET: 0x0072C731
// FUNCTION: fn_20388
bool CNpcEvent::FuncCheckQuest_PlayTime(int questId, TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	ret = pc->m_questEvent.CheckQuest_PlayTime(questId);
	EventLog("CheckQuest_PlayTime [%d] Return Val [%d]\n", questId, ret.GetNum());
	return true;
}

// OFFSET: 0x0072D3BE
// FUNCTION: fn_20434
bool CNpcEvent::FuncEraseQuest(int questId)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_QUEST_EVENTITEM);
	msg.par1 = 6;
	msg.par2 = questId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("EraseQuest [%d]\n", questId);
	return true;
}

// OFFSET: 0x0072C9BA
// FUNCTION: fn_20398
bool CNpcEvent::FuncComplateQuest(int questId)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_QUEST_EVENTITEM);
	msg.par1 = 5;
	msg.par2 = questId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("ComplateQuest [%d]\n", questId);
	return true;
}

// OFFSET: 0x0072C306
// FUNCTION: fn_20374
bool CNpcEvent::FuncChangQuest(int oldQuestId, int newQuestId)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_QUEST_EVENTITEM);
	msg.par1 = 8;
	msg.par2 = oldQuestId;
	msg.par3 = newQuestId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncChangQuest [%d], [%d]\n", oldQuestId, newQuestId);
	return true;
}

// OFFSET: 0x0072C9FB
// FUNCTION: fn_20399
bool CNpcEvent::FuncCompleteQuest_Between(int firstQuestId, int lastQuestId)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_QUEST_EVENTITEM);
	msg.par1 = 9;
	msg.par2 = firstQuestId;
	msg.par3 = lastQuestId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncCompleteQuest_Between [%d] ~ [%d]\n", firstQuestId, lastQuestId);
	return true;
}

// OFFSET: 0x00731557
// FUNCTION: fn_20578
bool CNpcEvent::FuncRecall_CompleteQuest(int questId)
{
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_QUEST_EVENTITEM);
	msg.par1 = 10;
	msg.par2 = questId;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, 0, 0);
	EventLog("FuncRecall_CompleteQuest [%d]\n", questId);
	return true;
}

// OFFSET: 0x0072BF88
// FUNCTION: fn_20366
bool CNpcEvent::FuncCallGuardian(char* zone, int mobId, char* name, int x, int y)
{
	int type = g_monParameter.GetMonsterType(mobId);
	if (type == -1)
	{
		EventLog("callguardian invalid mobID[%d] %s %s\n", mobId, zone, name);
		return false;
	}

	PACKET_NZ_NEWNPC pkt = {0};
	pkt.NAID = 0;
	pkt.xPos = (short)x;
	pkt.yPos = (short)y;
	pkt.xSize = 0;
	pkt.ySize = 0;
	pkt.force = true;
	pkt.spriteType = (short)mobId;
	pkt.direction = 0;
	pkt.npcType = (unsigned char)type;
	pkt.RegenMinTime = 1;
	pkt.RegenMaxTime = 1;
	pkt.RegenType = 0;
	SetMapName(pkt.mapName , sizeof(pkt.mapName), zone);
	memcpy_s(pkt.NPCName, 0x18, name, 0x18);
	pkt.NPCName[0x17] = 0;

	CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&pkt, m_npcId, 0);
	if (npc == NULL)
		return false;

	const unsigned int GDID = npc->m_mapRes->GetGDID();
	npc->UpdateParameterValue(VAR_GDID, GDID);
	EventLog("callguardian %s %d %s %d %d parent:%d, guildID=%d\n", zone, mobId, name, x, y, m_npcId, GDID);
	return true;
}

// OFFSET: 0x0072E7F4
// FUNCTION: fn_20471
bool CNpcEvent::FuncGetLastSiegeMsg(char* mapName, TokenData& ret)
{
	ret = 0;
	if (mapName == NULL || strcmp(mapName, "") == 0)
		return true;

	CMapRes* mapRes = InstanceCMapResMgr()->GetMapRes(mapName);
	if (mapRes == NULL)
		return true;

	ret = CAgitMapRes::GetLastSiegemsg(mapRes->m_mapID);
	return true;
}

// OFFSET: 0x0072C262
// FUNCTION: fn_20371
bool CNpcEvent::FuncCampCode(char* campID, int x, int y)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	pc->SetBattleFieldInfo(campID[0], (short)x, (short)y, true);
	return true;
}

// OFFSET: 0x0072D7DD
// FUNCTION: fn_20444
bool CNpcEvent::FuncGetCampCode(TokenData& ret)
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	char campID[2];
	campID[0] = pc->GetCampID();
	campID[1] = 0;
	ret.Set(campID);
	return true;
}

// OFFSET: 0x0072BE72
// FUNCTION: fn_20365
bool CNpcEvent::FuncCallCampMob(int mobId, int x, int y, char* campID, char* name)
{
	CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(m_npcId, UNKNOWN_TYPE);
	if (owner == NULL || owner->m_mapRes == NULL)
		return false;

	MONPARAMETER* mp = g_monParameter.GetMonParameter(mobId);
	if (mp == NULL)
	{
		EventLog("FuncCallCampMob invalid mobID[%d]\n", mobId);
		return false;
	}

	PACKET_NZ_NEWNPC pkt = {0};
	pkt.NAID = 0;
	pkt.xPos = (short)x;
	pkt.yPos = (short)y;
	pkt.xSize = 0;
	pkt.ySize = 0;
	pkt.force = true;
	pkt.spriteType = (short)mobId;
	pkt.direction = 0;
	pkt.npcType = (unsigned char)mp->aiType;
	pkt.RegenMinTime = 1;
	pkt.RegenMaxTime = 1;
	pkt.RegenType = 0;
	memcpy_s(pkt.mapName, 0x10, owner->m_mapRes->m_mapName, 0x10);
	memcpy_s(pkt.NPCName, 0x18, name, 0x18);
	pkt.NPCName[0x17] = 0;

	CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&pkt, m_npcId, 0);
	if (npc == NULL)
		return false;

	npc->SetCampID(campID[0]);
	return true;
}

// OFFSET: 0x00732910
// FUNCTION: fn_20628
bool CNpcEvent::FuncSetRP2(int x, int y)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	pc->UpdateBattleFieldRespawnPoint2((short)x, (short)y);
	return true;
}

// OFFSET: 0x00734119
// FUNCTION: fn_20670
CBattleFieldMapRes* CNpcEvent::GetCurrentBattleFieldMapRes()
{
	CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(m_npcId, UNKNOWN_TYPE);
	if (owner == NULL)
		return NULL;

	CMapRes* mapRes = owner->m_mapRes;
	if (mapRes != NULL && mapRes->m_mapType == MAPPROPERTY_BATTLEFIELD)
		return (CBattleFieldMapRes*)mapRes;
	return NULL;
}

// OFFSET: 0x0073042D
// FUNCTION: fn_20541
bool CNpcEvent::FuncMassSetRP2(char* campID, int x, int y)
{
	CBattleFieldMapRes* mapRes = GetCurrentBattleFieldMapRes();
	if (mapRes == NULL)
		return false;

	mapRes->UpdateRespawnPoint2(campID[0], (short)x, (short)y);
	return true;
}

// OFFSET: 0x0073144F
// FUNCTION: fn_20575
bool CNpcEvent::FuncPlayerToRP(int par)
{
	CBattleFieldMapRes* mapRes = GetCurrentBattleFieldMapRes();
	if (mapRes == NULL)
		return false;

	// npcevent67: unsure: the cut drops the unused campID argument (LTCG); 0 is a guess
	mapRes->MovePlayerToRespawnPoint(0, (short)par, m_npcId);
	return true;
}

// OFFSET: 0x00733665
// FUNCTION: fn_20653
bool CNpcEvent::FuncUpdateCampPoint(char* campID, int point)
{
	CBattleFieldMapRes* mapRes = GetCurrentBattleFieldMapRes();
	if (mapRes == NULL)
		return false;

	mapRes->UpdateCampPoint(campID[0], point);
	return true;
}

// OFFSET: 0x0072D81C
// FUNCTION: fn_20445
bool CNpcEvent::FuncGetCampPoint(char* campID, TokenData& ret)
{
	CBattleFieldMapRes* mapRes = GetCurrentBattleFieldMapRes();
	if (mapRes == NULL)
		return false;

	ret.Set(mapRes->GetCampPoint(campID[0]));
	return true;
}

// OFFSET: 0x007318F5
// FUNCTION: fn_20585
bool CNpcEvent::FuncResetCampPoint()
{
	CBattleFieldMapRes* mapRes = GetCurrentBattleFieldMapRes();
	if (mapRes == NULL)
		return false;

	mapRes->ClearState();
	return true;
}

// OFFSET: 0x0072FE31
// FUNCTION: fn_20530
bool CNpcEvent::FuncMDungeon_NpcName(const char* name, TokenData& ret)
{
	char buf[56] = { 0 };
	wsprintfA(buf, "%s_%s", name, m_dgIdent);
	ret = buf;
	return true;
}

// OFFSET: 0x0072FB3F
// FUNCTION: fn_20528
bool CNpcEvent::FuncMDungeon_MapName(const char* name, TokenData& ret)
{
	char buf[16] = { 0 };
	wsprintfA(buf, "%s%s", m_dgIdent, name);
	ret = buf;
	return true;
}



// OFFSET: 0x00730C0D
// FUNCTION: fn_20553
bool CNpcEvent::FuncMyMobSkillUse(const char* mobName, int skill, int level, int time, int chatNo)
{
	CMsg msg;
	msg.par1 = (int)mobName;
	msg.par2 = skill;
	msg.par3 = level;
	msg.SetMsgID(NPC2ZMSG_MYMOBSKILLUSE);
	msg.par4 = time;
	msg.par5 = chatNo;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	EventLog("FuncMyMobSkillUse mobName = %s, skill = %d, level = %d, time = %d, chatNo = %d \n", mobName, skill, level,
		time, chatNo);
	return true;
}

// OFFSET: 0x0073399F
// FUNCTION: fn_20661
bool CNpcEvent::FuncWhereMyMob_X(const char* mobName, TokenData& ret)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;

	ret = npc->OnWhereMyMob_XPos(mobName);
	EventLog("FuncWhereMyMob_X mobName = %s \n", mobName);
	return true;
}

// OFFSET: 0x007339D3
// FUNCTION: fn_20662
bool CNpcEvent::FuncWhereMyMob_Y(const char* mobName, TokenData& ret)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;

	ret = npc->OnWhereMyMob_YPos(mobName);
	return true;
}

// OFFSET: 0x00733A3B
// FUNCTION: fn_20664
bool CNpcEvent::FuncWideMobSkillUse(int xPos, int yPos, int range, int skill, int level, int time, int chatNo)
{
	EventLog("FuncMyMobSkillUse xPos = %d, yPos = %d, range = %d skill = %d, level = %d, time = %d, chatNo = %d \n", xPos,
		yPos, range, skill, level, time, chatNo);

	CMsg msg;
	msg.par1 = range;
	msg.par2 = skill;
	msg.par3 = level;
	msg.SetMsgID(NPC2ZMSG_WIDEMOBSKILLUSE);
	msg.par4 = time;
	msg.par5 = chatNo;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, xPos, yPos);
	return true;
}

// OFFSET: 0x00733A07
// FUNCTION: fn_20663
bool CNpcEvent::FuncWideMobSkillUse2(MSG_TYPE7_EIGHTWORD* par)
{
	EventLog("FuncMyMobSkillUse2 xPos = %d, yPos = %d, range = %d mobname = %s skill = %d, level = %d, time = %d, chatNo = %d \n",
		par->xPos, par->yPos, par->range, par->mobName, par->skill, par->level, par->time, par->chatNo);

	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_WIDEMOBSKILLUSE2);
	msg.par1 = (int)par;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, m_npcId, &msg, 0, 0);
	return true;
}


#include "NCriticalErrorLog.h"
#include "Guild.h"
#include "QuestArlimiMgr.h"
#include "BattleFieldMapRes.h"
#include "UIDGenerator.h"
#include "ItemLog.h"
#include "IVItItem.h"
#include "CClanSystem.h"
#include "CVarLenPacketPtr.h"

extern int g_Free_Server;
extern CItemLog g_itemLog;

// OFFSET: 0x0072F046
// FUNCTION: fn_20491
bool CNpcEvent::FuncGetNpcPosition(const char* question, TokenData& ret)
{
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;

	int value = 0;
	if (strcmp(question, "x") == 0)
	{
		npc->GetParameterValue(VAR_CURXPOS, value);
	}
	else if (strcmp(question, "y") == 0)
	{
		npc->GetParameterValue(VAR_CURYPOS, value);
	}
	else
	{
		EventLog("FuncGetNpcPosition input value wrong, ('x' or 'y' input value). \n");
		return false;
	}

	ret = value;
	// npcevent67: unsure: the cut passes only the value for the "%s ... %d" format (the question is not pushed)
	EventLog("FuncGetNpcPosition question = %s  answer = %d \n", value);
	return true;
}

// OFFSET: 0x00731478
// FUNCTION: fn_20576
bool CNpcEvent::FuncProgressBar(const char* color, int time)
{
	if (time < 1)
		return false;

	int colorValue;
	sscanf(color, "%x", &colorValue);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_pcId, CM_PROGRESSBAR, colorValue, time, 0, MSGpar::CVar());
	EventLog("FuncProgressBar color = %d time = %d \n", colorValue, time);
	Wait(8, time + 5);
	return true;
}

// OFFSET: 0x0073091A
// FUNCTION: fn_20548
bool CNpcEvent::FuncMercenaryCheck(TokenData& ret)
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	if (((CPC*)pc)->m_pcBattle.m_mercenaryID >= 1)
		ret = 1;
	else
		ret = 0;
	return true;
}

// OFFSET: 0x00730950
// FUNCTION: fn_20549
bool CNpcEvent::FuncMercenaryType(TokenData& ret)
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	ret = ((CPC*)pc)->m_pcBattle.GetMercenary_Type();
	return true;
}

// OFFSET: 0x0072F4E9
// FUNCTION: fn_20509
bool CNpcEvent::FuncIsFreeServer(TokenData& ret)
{
	short result = 0;
	if (g_Free_Server == 1)
		result = 1;
	ret = result;
	return true;
}

// OFFSET: 0x0072C624
// FUNCTION: fn_20385
bool CNpcEvent::FuncCheckPartyJob(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	ret = pc->MyPartyJobCheck();
	EventLog("FuncCheckPartyJob partyname = %s ret = %d \n", pc->m_characterInfo.partyID, ret.GetNum());
	return true;
}

// OFFSET: 0x0072C82D
// FUNCTION: fn_20392
bool CNpcEvent::FuncClearBuff()
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	((CPC*)pc)->ResetAllEffective(4);
	EventLog("FuncClearBuff Character AID = %d \n", pc->GetAccountID());
	return true;
}

// OFFSET: 0x0072C508
// FUNCTION: fn_20381
bool CNpcEvent::FuncCheckAlive(const char* campID, TokenData& ret)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
	{
		ret = npc->GetBattleFieldAliveMemberCount(campID[0]);
		EventLog("FuncCheckAlive Alive Member Count = %d \n", ret.GetNum());
		return true;
	}

	EventLog("FuncCheckAlive Check Fail \n");
	return false;
}

// OFFSET: 0x0072F942
// FUNCTION: fn_20520
bool CNpcEvent::FuncKVMNpc(NpcSvrNpcInfo* info)
{
	// npcevent67: unsure: FuncNpc2's bool is not visible in the cut (LTCG passes it in a register)
	unsigned long npcID = FuncNpc2(info, true);
	if (npcID < 1)
		return false;

	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(npcID, NPC_TYPE);
	if (npc != NULL && npc->RegistBattleFiledNpc((info)->zone.c_str()) == true)
	{
		EventLog("FuncBattleNpc npcid = %d, mpa_name = %s\n", npcID, info->zone);
		return true;
	}

	EventLog("FuncBattleNpc Regist Fail npcid = %d, mpa_name = %s\n", npcID, info->zone);
	return false;
}

// OFFSET: 0x0072F988
// FUNCTION: fn_20521
bool CNpcEvent::FuncKVMStartAliveCheck()
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
	{
		npc->KVM_StartAliveCheck();
		EventLog("FuncKVMStartAliveCheck \n");
		return true;
	}
	return false;
}

// OFFSET: 0x00731269
// FUNCTION: fn_20569
bool CNpcEvent::FuncPVPRankCheck(TokenData& ret)
{
	ret = -1;
	return true;
}

// OFFSET: 0x0072F9A9
// FUNCTION: fn_20522
bool CNpcEvent::FuncKvm_Npc_Noti(const char* str)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
	{
		npc->KVM_Npc_Noti(str);
		EventLog("FuncKvm_Npc_Noti \n");
		return true;
	}
	return false;
}

// OFFSET: 0x0072E742
// FUNCTION: fn_20469
bool CNpcEvent::FuncGetItemSocket(int itemID, int card1, int card2, int card3, int card4)
{
	if (itemID < 1)
	{
		EventLog("GetItemSocket [%d] + card [%d][%d][%d][%d] - zero or minus value not allowed\n",
			itemID, card1, card2, card3, card4);
		return false;
	}

	Wait(4, 5);
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_GETITEMSOCKET);
	msg.par1 = itemID;
	msg.par2 = card1;
	msg.par3 = card2;
	msg.par4 = card3;
	msg.par5 = card4;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, (unsigned long)this, 0);
	EventLog("GetItemSocket [%d] card[%d][%d][%d][%d]\n", itemID, card1, card2, card3, card4);
	return true;
}

// OFFSET: 0x0072EEE0
// FUNCTION: fn_20488
bool CNpcEvent::FuncGetNonSlotItemSocket(int itemID, int card1, int card2, int card3, int card4)
{
	if (itemID < 1)
	{
		EventLog("FuncGetNonSlotItemSocket [%d] + card [%d][%d][%d][%d] - zero or minus value not allowed\n",
			itemID, card1, card2, card3, card4);
		return false;
	}

	Wait(4, 5);
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_GETNONSLOTITEMSOCKET);
	msg.par1 = itemID;
	msg.par2 = card1;
	msg.par3 = card2;
	msg.par4 = card3;
	msg.par5 = card4;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(m_pcId, m_npcId, &msg, (unsigned long)this, 0);
	EventLog("GetNonSlotItemSocket [%d] card[%d][%d][%d][%d]\n", itemID, card1, card2, card3, card4);
	return true;
}

// OFFSET: 0x0072EE8F
// FUNCTION: fn_20487
bool CNpcEvent::FuncGetNonSlotItemSocket2(int refLevel, int itemID, int card1, int card2, int card3, int card4)
{
	// npcevent67: unsure: the parameter names; the cut checks the second one and packs it into par1's high word
	if (itemID < 1)
	{
		EventLog("FuncGetNonSlotItemSocket2 [%d] + ref_lv[%d]card [%d][%d][%d][%d] - zero or minus value not allowed\n",
			refLevel, itemID, card1, card2, card3, card4);
		return false;
	}

	Wait(4, 5);
	CNpcEvt* npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, 1);  // 0x72eeb4
	if (npc != NULL)
		npc->OnNonSlotGetItemSocket2(m_pcId, itemID, refLevel, card1, card2, card3, card4, (int)this);
	EventLog("GetNonSlotItemSocket [%d] card[%d][%d][%d][%d]\n", itemID, card1, card2, card3, card4);
	return true;
}

// OFFSET: 0x0072EBA0
// FUNCTION: fn_20480
bool CNpcEvent::FuncGetMyMercenary(TokenData& ret)
{
	ret = 0;
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc != NULL)
	{
		ret = (int)((CPC*)pc)->m_pcBattle.GetMercenaryJob();
		return true;
	}
	return false;
}

// OFFSET: 0x0072D416
// FUNCTION: fn_20436
bool CNpcEvent::FuncErrorLog(const char* str)
{
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 9272, "%s", str);
	return true;
}

// OFFSET: 0x0072F595
// FUNCTION: fn_20512
bool CNpcEvent::FuncIsMadogear(TokenData& ret)
{
	ret = 0;
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc != NULL)
	{
		if (pc->GetEffectState() & EFFECTSTATE_MADOGEAR)
			ret = 1;
		return true;
	}
	return false;
}

// OFFSET: 0x0073216D
// FUNCTION: fn_20607
bool CNpcEvent::FuncSetMadogear(const char* onOff)
{
	if (strncmp("on", onOff, 2) == 0)
		CCharacterMgr::GetObj()->SendMsg(NULL, m_pcId, CM_SET_EFFFECTSTATE, 0x400000, 0, 0, MSGpar::CVar());
	else
		CCharacterMgr::GetObj()->SendMsg(NULL, m_pcId, CM_RESET_EFFECTSTATE, 0x400000, 0, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x0072F39F
// FUNCTION: fn_20505
bool CNpcEvent::FuncIsAllianceGuild(int GDID, TokenData& ret)
{
	// npcevent67: unsure: the cut does not show which CGuildMgr SearchGuild runs on; the zone has one, g_ZGuildMgr
	CGuild* guild = g_ZGuildMgr.SearchGuild(GDID);
	ret = 0;
	if (guild != NULL)
	{
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
		if (pc != NULL && guild->FindAllyGuild(pc->GetGDID()) == TRUE)
			ret = 1;
	}
	return true;
}

// OFFSET: 0x007310AC
// FUNCTION: fn_20563
bool CNpcEvent::FuncOpenHour_SiegeMode(int type, int hour, TokenData& ret)
{
	ret = CAgitMapRes::OpenHour_SiegeMode((short)type, hour);  // ASB6: any kind, not only 1 and 2
	return true;
}

// OFFSET: 0x00731C91
// FUNCTION: fn_20594
bool CNpcEvent::FuncSetBattleFieldMovePosition(const char* mapName, const char* campID, int x, int y)
{
	CMapRes* mapRes = InstanceCMapResMgr()->GetMapRes(mapName);
	// npcevent67: unsure: the cut reads the map type only when GetMapRes returned NULL (&& where || was meant)
	if (mapRes == NULL && mapRes->m_mapType != MAPTYPE_BATTLEFIELD)
		return false;

	return ((CBattleFieldMapRes*)mapRes)->SetBattleFieldMovePostion(campID[0], x, y);
}

// OFFSET: 0x0072E170
// FUNCTION: fn_20461
bool CNpcEvent::FuncGetEquipcompositionType(int part, int cardPos, TokenData& ret)
{
	int location = 0;
	switch (part)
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
	// ASB6: the costume (20-23) and shadow (30-35) slots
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

	if (cardPos < 1 || cardPos > 4 || location == 0)
		return false;

	const int Correction_CardPos = cardPos - 1;
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	if (item == NULL)
	{
		ret.Set(10);
		return true;
	}

	if (item->m_slotInfo.info[0] == 0xff || item->m_slotInfo.info[0] == 0xfe)
	{
		ret.Set(9);
		return true;
	}

	ITEMID cardID = item->m_slotInfo.info[Correction_CardPos];
	if (0 == cardID)
	{
		ret.Set(9);
		return true;
	}

	CITPCard* card = dynamic_cast<CITPCard*>(g_itpMgr.GetITP(cardID));
	if (card == NULL || 6 != card->GetType())
	{
		ret.Set(10);
		return true;
	}

	EventLog("FuncGetEquipcompositionType : part:%d Correction_CardPos: %d ret :%d\n", part, Correction_CardPos,
		card->m_compositionType);
	ret.Set(card->m_compositionType);
	return true;
}

// OFFSET: 0x0072DA2C
// FUNCTION: fn_20454
bool CNpcEvent::FuncGetEquipDBName(int part, TokenData& ret)
{
	int location = 0;
	switch (part)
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
	// ASB6: the costume (20-23) and shadow (30-35) slots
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

	if (location == 0)
		return false;

	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	if (item == NULL)
		return false;

	char* name = g_itpMgr.GetItemName(item->m_ID);
	ret.Set(name);
	EventLog("FuncGetEquipDBName : part:%d %s\n", part, name);
	return true;
}

// OFFSET: 0x0072E020
// FUNCTION: fn_20460
bool CNpcEvent::FuncGetEquipcardID(int part, int cardPos, TokenData& ret)
{
	int location = 0;
	switch (part)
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
	// ASB6: the costume (20-23) and shadow (30-35) slots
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

	if (cardPos < 1 || cardPos > 4 || location == 0)
		return false;

	const int Correction_CardPos = cardPos - 1;
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	if (item == NULL)
	{
		ret.Set(0);
		return true;
	}
	if (item->m_slotInfo.info[0] == 0xff || item->m_slotInfo.info[0] == 0xfe)
	{
		ret.Set(0);
		return true;
	}

	ITEMID cardID = item->m_slotInfo.info[Correction_CardPos];
	if (0 == cardID)
	{
		ret.Set(0);
		return true;
	}

	EventLog("FuncGetEquipcardname : part:%d Correction_CardPos: %d ret :%d\n", part, Correction_CardPos, cardID);
	ret.Set(static_cast<int>(cardID));
	return true;
}

// OFFSET: 0x00733A9A
// FUNCTION: fn_20665
bool CNpcEvent::Funcdropequipitem(int part)
{
	unsigned long location = 0;
	switch (part)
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
	// ASB6: the costume (20-23) and shadow (30-35) slots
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
	if (location == 0)
		return false;

	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	if (item == NULL)
		return false;

	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	unsigned short index = item->m_index;
	pc->m_pcitemInventoryMgr.TakeOffEquip(location);
	if (pc->m_pcitemInventoryMgr.DeleteItem(0, index, 1) == 0)
		return false;

	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL)
	{
		if (itemLogDB->SetItemLog(ITEMLOG_QUEST_ITEMSUB, pc, NULL, item, 0, 1, 0, 0, "", 0))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	pc->NotifyDeleteItemFromBody(index, 1, 0);
	return true;
}

// OFFSET: 0x00733CBA
// FUNCTION: fn_20666
bool CNpcEvent::Funcgetrefitem(int refiningLevel, const char* itemName)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;

	const int ITID = g_itpMgr.GetITID(itemName);
	if (ITID <= 0)
		return false;

	CITP* itp = g_itpMgr.GetITP(ITID);
	if (itp == NULL)
		return false;

	CARItemPtr itemPtr = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, 1);
	IVItEquipItem* item = dynamic_cast<IVItEquipItem*>(itemPtr.get());
	if (item == NULL)
		return false;

	item->m_ID = ITID;
	item->m_count = 1;
	item->m_isIdentified = true;
	if (itp->IsRefinable() == 1)
		item->m_refiningLevel = (unsigned char)refiningLevel;
	item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	IVItItem* added = pc->m_pcitemInventoryMgr.Add(itemPtr, 0, 0, 1, 0);
	if (added == NULL)
		return false;
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL)
	{
		if (itemLogDB->SetItemLog(ITEMLOG_QUEST_ITEMPLUS, pc, NULL, added, 0, added->GetCount(), 0, 0, "", 0))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	return true;
}

// OFFSET: 0x00734A38
// FUNCTION: fn_20676
bool CNpcEvent::OnFUNC_ADDQUESTINFO(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 3))
		return false;

	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return false;

	int mapID = 0;
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_MAPID, mapID);
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	return ADD_QUESTINFO(GetParmNum(parm, 0), GetParmNum(parm, 1), GetParmNum(parm, 2), m_npcId, mapID, xPos, yPos);
}

// OFFSET: 0x00734972
// FUNCTION: fn_20675
bool CNpcEvent::OnFUNC_ADDQUESTINFO2(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 6))
		return false;

	CMapRes* mapRes = InstanceCMapResMgr()->GetMapRes(parm[3].GetStr());
	if (mapRes == NULL)
		return false;

	return ADD_QUESTINFO(GetParmNum(parm, 0), GetParmNum(parm, 1), GetParmNum(parm, 2), m_npcId, mapRes->GetID(),
		GetParmNum(parm, 4), GetParmNum(parm, 5));
}

// OFFSET: 0x00735957
// FUNCTION: fn_20694
bool CNpcEvent::OnFUNC_SETQUESTJOB(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 2))
		return false;
	int job = parm[1].GetNum();
	int questID = parm[0].GetNum();
	return SetQuestJob(questID, job);
}

// OFFSET: 0x00735AED
// FUNCTION: fn_20698
bool CNpcEvent::OnFUNC_SETQUESTSEX(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 2))
		return false;
	int sex = parm[1].GetNum();
	int questID = parm[0].GetNum();
	return SetQuestSex(questID, sex);
}

// OFFSET: 0x00735A00
// FUNCTION: fn_20696
bool CNpcEvent::OnFUNC_SETQUESTLEVEL(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 3))
		return false;
	int maxLevel = parm[2].GetNum();
	int minLevel = parm[1].GetNum();
	int questID = parm[0].GetNum();
	return SetQuestLevel(questID, minLevel, maxLevel);
}

// OFFSET: 0x007358F6
// FUNCTION: fn_20693
bool CNpcEvent::OnFUNC_SETQUESTITEM(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 3))
		return false;
	int count = parm[2].GetNum();
	int ITID = parm[1].GetNum();
	int questID = parm[0].GetNum();
	return SetQuestItem(questID, ITID, count);
}

// OFFSET: 0x0073584D
// FUNCTION: fn_20691
bool CNpcEvent::OnFUNC_SETQUESTHOMUNLEVEL(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 3))
		return false;
	int maxLevel = parm[2].GetNum();
	int minLevel = parm[1].GetNum();
	int questID = parm[0].GetNum();
	return SetQuestHomunLevel(questID, minLevel, maxLevel);
}

// OFFSET: 0x007358AE
// FUNCTION: fn_20692
bool CNpcEvent::OnFUNC_SETQUESTHOMUNTYPE(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 2))
		return false;
	int homunType = parm[1].GetNum();
	int questID = parm[0].GetNum();
	return SetQuestHomunType(questID, homunType);
}

// OFFSET: 0x0073599F
// FUNCTION: fn_20695
bool CNpcEvent::OnFUNC_SETQUESTJOBLEVEL(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 3))
		return false;
	int maxLevel = parm[2].GetNum();
	int minLevel = parm[1].GetNum();
	int questID = parm[0].GetNum();
	return SetQuestJobLevel(questID, minLevel, maxLevel);
}

// OFFSET: 0x00735A61
// FUNCTION: fn_20697
bool CNpcEvent::OnFUNC_SETQUESTQUESTITEM(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 5))
		return false;
	const int num4 = parm[4].GetNum();
	const int num2 = parm[2].GetNum();
	const int num1 = parm[1].GetNum();
	const int num0 = parm[0].GetNum();
	return SetQuestQuestItem(num0, num1, num2, num4, parm[3].GetStr());
}

// OFFSET: 0x007357EC
// FUNCTION: fn_20690
bool CNpcEvent::OnFUNC_SETQUESQUEST(ParmQ& parm)
{
	if (!CheckFixedVarNum(parm, 3))
		return false;
	return SetQuestQuest(GetParmNum(parm, 0), GetParmNum(parm, 1), GetParmNum(parm, 2));
}

// OFFSET: 0x00725DDA
// FUNCTION: fn_20338
bool CNpcEvent::ADD_QUESTINFO(int questID, int effectType, int minimapType, unsigned long npcID, int mapID,
	int xPos, int yPos)
{
	return CQuestArlimiMgr::GetObj()->GetArlimiMap().AddArlimiMapFromNpc(questID, npcID, mapID, xPos, yPos)
		&& CQuestArlimiMgr::GetObj()->GetProviso().InsertProvisoFromNpc(questID, npcID, (short)effectType, minimapType);
}

// OFFSET: 0x00735F17
// FUNCTION: fn_20708
bool CNpcEvent::SetQuestJob(int questID, int job)
{
	return CQuestArlimiMgr::GetObj()->GetProviso().SetJob(questID, GetNpcID(), job);
}

// OFFSET: 0x00735FDA
// FUNCTION: fn_20713
bool CNpcEvent::SetQuestSex(int questID, int sex)
{
	return CQuestArlimiMgr::GetObj()->GetProviso().SetSex(questID, GetNpcID(), (short)sex);
}

// OFFSET: 0x00735F56
// FUNCTION: fn_20710
bool CNpcEvent::SetQuestLevel(int questID, int lowLV, int hiLV)
{
	return CQuestArlimiMgr::GetObj()->GetProviso().SetLevel(questID, GetNpcID(), lowLV, hiLV);
}

// OFFSET: 0x00735EF6
// FUNCTION: fn_20707
bool CNpcEvent::SetQuestItem(int questID, int ITID, int count)
{
	return CQuestArlimiMgr::GetObj()->GetProviso().SetItem(questID, GetNpcID(), ITID, count);
}

// OFFSET: 0x00735EB7
// FUNCTION: fn_20705
bool CNpcEvent::SetQuestHomunLevel(int questID, int minLv, int maxLv)
{
	return CQuestArlimiMgr::GetObj()->GetProviso().SetHomunLevel(questID, GetNpcID(), minLv, maxLv);
}

// OFFSET: 0x00735ED8
// FUNCTION: fn_20706
bool CNpcEvent::SetQuestHomunType(int questID, int evolution)
{
	return CQuestArlimiMgr::GetObj()->GetProviso().SetEvolution(questID, GetNpcID(), evolution);
}

namespace
{
	// OFFSET: 0x00733FAD
	// FUNCTION: fn_20669
	std::map<std::string, unsigned char> GetCmpList()
	{
		std::map<std::string, unsigned char> cmpList;
		cmpList["=="] = 0;
		cmpList["!="] = 1;
		cmpList["<"] = 2;
		cmpList[">"] = 3;
		cmpList["<="] = 4;
		cmpList[">="] = 5;
		return cmpList;
	}

	// OFFSET: 0x00726003
	// FUNCTION: fn_20341
	std::pair<bool, unsigned char> ConvetStringCMP(const char* const in_cmp)
	{
		static std::map<std::string, unsigned char> cmpList = GetCmpList();

		const std::map<std::string, unsigned char>::const_iterator iter = cmpList.find(in_cmp);
		if (iter == cmpList.end())
			return std::pair<bool, unsigned char>(false, 0);
		return std::pair<bool, unsigned char>(true, iter->second);
	}
}

// OFFSET: 0x00735F98
// FUNCTION: fn_20712
bool CNpcEvent::SetQuestQuestItem(int questID, int ITID, int cmp1, int cmp2, const char* const cmpType)
{
	std::pair<bool, unsigned char> cmp = ConvetStringCMP(cmpType);
	if (cmp.first == false)
		return false;
	return CQuestArlimiMgr::GetObj()->GetProviso().SetQuestItem(questID, GetNpcID(), ITID, cmp1, cmp2, cmp.second);
}

// OFFSET: 0x00735F35
// FUNCTION: fn_20709
bool CNpcEvent::SetQuestJobLevel(int questID, int minLv, int maxLv)
{
	return CQuestArlimiMgr::GetObj()->GetProviso().SetJobLevel(questID, GetNpcID(), minLv, maxLv);
}

// OFFSET: 0x00735F77
// FUNCTION: fn_20711
bool CNpcEvent::SetQuestQuest(int questID, int existQuestID, int status)
{
	return CQuestArlimiMgr::GetObj()->GetProviso().SetQuestQuest(questID, GetNpcID(), existQuestID, status);
}

// npcevent67: functions that are empty in the base build. ICF folded the "return true" ones into one body with
// N2IDAllocator::Create; FuncIsBender folded with FuncGetMonsterHP and FuncPCDataMoveToPVP with
// FuncPCDataMoveTo_Sakray.
bool CNpcEvent::FuncIsPremium(TokenData&) { return true; }
// ASB6: in the script language, but empty in this build
// OFFSET: 0x00732566
// FUNCTION: fn_20616
bool CNpcEvent::FuncSetPlayerBody(int in_body)  // 0x732566
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_CHANGE_BODYSTYLE, in_body, 0, 0, MSGpar::CVar());
	return true;
}
// FOLDED: fn_00123
bool CNpcEvent::FuncPlayTimeGet(TokenData&) { return true; }
// FOLDED: fn_17367
bool CNpcEvent::FuncPlayTimeAttendedDayCntLoad(int, int) { return true; }
// FOLDED: fn_00123
bool CNpcEvent::FuncPlayTimeAttendedDayCntGet(TokenData&) { return true; }
// FOLDED: fn_00123
bool CNpcEvent::FuncGetPCCafePlayTime(TokenData&) { return true; }
// FOLDED: fn_17367
bool CNpcEvent::FuncGetMEventItemName_V2(int, TokenData&) { return true; }
// FOLDED: fn_20674
bool CNpcEvent::FuncReducePCCafePlayTime(int, TokenData& ret)
{
	ret = 0;
	return true;
}

// FOLDED: fn_17354
bool CNpcEvent::FuncGoldPCCafePointGet(TokenData& ret)
{
	ret = 0;
	return true;
}

// OFFSET: 0x0073495F
// FUNCTION: fn_20674
bool CNpcEvent::FuncGoldPCCafePointReduce(int, TokenData& ret)
{
	ret = 0;
	return true;
}
// OFFSET: 0x006B9CD2
// FUNCTION: fn_17367
bool CNpcEvent::FuncDecRankingPoint(int, int) { return true; }
// FOLDED: fn_17367
bool CNpcEvent::FuncIncRankingPoint(int, int) { return true; }
// FOLDED: fn_17367
bool CNpcEvent::FuncGetRankingPoint(int, TokenData&) { return true; }
// OFFSET: 0x0072C25D
// FUNCTION: fn_20370
bool CNpcEvent::FuncCallNpc(char*, int, char*, int, int, int) { return true; }
// FOLDED: fn_00123
bool CNpcEvent::FuncMdungeon_Destroy(const char*) { return true; }
// FOLDED: fn_17311
bool CNpcEvent::FuncExchangeItem(int, int, int, int) { return true; }

// FOLDED: fn_17354
bool CNpcEvent::FuncIsBender(TokenData& ret)
{
	ret = 0;
	return true;
}

// OFFSET: 0x0073111A
// FUNCTION: fn_20565
bool CNpcEvent::FuncPCDataMoveToPVP()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, 0);
	if (pc == NULL)
		return false;
	pc->PCDataMoveToPVP();
	return true;
}


// --- script commands that are empty in the base build (or missing) and that ASB6 has ---
#pragma pack(push, 1)
struct PACKET_ZI_REQ_GUILDSTORAGE_PERM  // 0x2eeb, field names ours; IZ 0x2eec answers
{
	short PacketType;
	int GDID;
	unsigned long AID;
	unsigned long GID;
};
#pragma pack(pop)

struct CHAT_PACKET_8D  // PACKET_ZC_NOTIFY_CHAT: a chat line of a character, the text follows
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long AID;
};

struct CHAT_PACKET_8E  // PACKET_ZC_NOTIFY_PLAYERCHAT: the player's own
{
	short PacketType;
	unsigned short PacketLength;
};

// ASB6 0x6643b7: an NPC of the map says the text; without a name the player does
// OFFSET: 0x0073336A
// FUNCTION: fn_20649
bool CNpcEvent::FuncTalkShow(const char* in_npcName, const char* in_text)
{
	if (in_npcName[0] != '\0')
	{
		CNpc* npc = m_npcMgr->GetFromName(in_npcName);
		if (npc == NULL)
			return false;
		const unsigned long npcID = npc->m_id;
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(npcID, NPC_TYPE);
		if (ch == NULL)
			return false;
		std::string text(in_text);
		CVarLenPacketPtr<CHAT_PACKET_8D, 0> packet;
		packet->PacketType = HEADER_ZC_NOTIFY_CHAT;
		packet->AID = ch->GetAccountID();
		packet.add((unsigned char*)text.c_str(), (int)text.length() + 1);
		packet->PacketLength = (unsigned short)packet.size();
		ch->MultiCast(packet, packet->PacketLength);
	}
	else
	{
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
		if (pc == NULL)
			return false;
		std::string text = std::string(pc->m_characterInfo.characterName) + std::string(" : ") + std::string(in_text);
		{
			CVarLenPacketPtr<CHAT_PACKET_8E, 0> packet;
			packet->PacketType = HEADER_ZC_NOTIFY_PLAYERCHAT;
			packet.add((unsigned char*)text.c_str(), (int)text.length() + 1);
			packet->PacketLength = (unsigned short)packet.size();
			pc->Send(packet->PacketLength, packet);
		}
		{
			CVarLenPacketPtr<CHAT_PACKET_8D, 0> packet;
			packet->PacketType = HEADER_ZC_NOTIFY_CHAT;
			packet->AID = pc->GetAccountID();
			packet.add((unsigned char*)text.c_str(), (int)text.length() + 1);
			packet->PacketLength = (unsigned short)packet.size();
			pc->MultiCast(packet, packet->PacketLength);
		}
	}
	return true;
}

// ASB6 0x66539a: as TalkShow, but only the player sees it
// OFFSET: 0x0073316C
// FUNCTION: fn_20648
bool CNpcEvent::FuncTalk2me(const char* in_npcName, const char* in_text)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return true;
	if (in_npcName[0] == '\0')
	{
		std::string text = std::string(pc->m_characterInfo.characterName) + std::string(" : ") + std::string(in_text);
		CVarLenPacketPtr<CHAT_PACKET_8E, 0> packet;
		packet->PacketType = HEADER_ZC_NOTIFY_PLAYERCHAT;
		packet.add((unsigned char*)text.c_str(), (int)text.length() + 1);
		packet->PacketLength = (unsigned short)packet.size();
		pc->Send(packet->PacketLength, packet);
	}
	else
	{
		CNpc* npc = m_npcMgr->GetFromName(in_npcName);
		if (npc == NULL)
			return true;
		CVarLenPacketPtr<CHAT_PACKET_8D, 0> packet;
		packet->PacketType = HEADER_ZC_NOTIFY_CHAT;
		packet->AID = npc->m_id;
		packet.add((unsigned char*)in_text, (int)strlen(in_text) + 1);
		packet->PacketLength = (unsigned short)packet.size();
		pc->Send(packet->PacketLength, packet);
	}
	return true;
}

// ASB6 0x664670: an item for in_seconds, refined and with cards
// OFFSET: 0x00731702
// FUNCTION: fn_20583
bool CNpcEvent::FuncRentItem(int in_ITID, int in_seconds, int in_refLevel, int in_card1, int in_card2, int in_card3, int in_card4)
{
	if (in_seconds <= 0)
		return false;
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	IVItItem* item = pc->OnAddItem(in_ITID, 11, 1, in_seconds, true, 0);
	if (item == NULL)
		return false;
	CITP* itp = g_itpMgr.GetITP(in_ITID);
	if (itp->IsApparel() != 0 && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		if (itp->IsRefinable() != 0 && in_refLevel > 0 && in_refLevel <= 20)
			((IVItEquipItem*)item)->m_refiningLevel = (unsigned char)in_refLevel;
		int cards[4] = { in_card1, in_card2, in_card3, in_card4 };
		for (int i = 0; i < 4; ++i)
		{
			CITP* card = g_itpMgr.GetITP((ITEMID)cards[i]);
			if (card != NULL && ((CITPCard*)card)->IsCompositionable(itp) != 0 && 0 == item->m_slotInfo.info[i])
				item->m_slotInfo.info[i] = card->m_ITID;
		}
	}
	pc->m_pcitemInventoryMgr.RefreshItemWeight();
	pc->m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL)
	{
		if (itemLogDB->SetItemLog(ITEMLOG_RENT_ITEM, pc, NULL, item, 0, item->GetCount(), 0, 0, "", 0) == true)
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	return true;
}

// ASB6 0x664819
// OFFSET: 0x0072EADE
// FUNCTION: fn_20478
bool CNpcEvent::FuncGetMonsterHP(const char* in_mobName, TokenData& out_ret)
{
	out_ret = 0;
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
		out_ret = npc->GetMyMobHP(in_mobName);
	return true;
}

// ASB6 0x66487e
// OFFSET: 0x00730B2D
// FUNCTION: fn_20552
bool CNpcEvent::FuncMonsterTalkShow(const char* in_mobName, const char* in_text)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL)
		return true;
	unsigned long aid = npc->FindMyMobAID(in_mobName);
	if (aid == (unsigned long)-1)
		return true;
	CCharacter* mob = CCharacterMgr::GetObj()->FindCharacter(aid, NPC_TYPE);
	if (mob == NULL)
		return true;
	std::string text(in_text);
	CVarLenPacketPtr<CHAT_PACKET_8D, 0> packet;
	packet->PacketType = HEADER_ZC_NOTIFY_CHAT;
	packet->AID = aid;
	packet.add((unsigned char*)text.c_str(), (int)text.length() + 1);
	packet->PacketLength = (unsigned short)packet.size();
	mob->MultiCast(packet, packet->PacketLength);
	return true;
}

// ASB6 0x664e01: a monster of the NPC with this name
// OFFSET: 0x0072B83B
// FUNCTION: fn_20345
CNPC* CNpcEvent::FindMobOfNpc(const char* in_npcName, const char* in_mobName)
{
	CNpc* npc = g_npcSvr.m_staticNpcMgr.GetFromName(in_npcName);
	if (npc != NULL)
	{
		const unsigned long AID = npc->m_id;
		CNPC* ch = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(AID, NPC_TYPE);
		if (ch != NULL)
			return ch->FindMyMob(in_mobName);
	}
	return NULL;
}

// ASB6 0x664a65: a living monster of this NPC gets in_hp, up to its maximum. out_ret is only set when it worked
// OFFSET: 0x00732379
// FUNCTION: fn_20612
bool CNpcEvent::FuncSetMonsterHP(const char* in_mobName, int in_hp, TokenData& out_ret)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
	{
		CNPC* mob = npc->FindMyMob(in_mobName);
		if (mob != NULL && in_hp > 0 && in_hp <= mob->m_characterInfo.maxhp && mob->m_characterInfo.hp > 0)
		{
			mob->m_characterInfo.hp = in_hp;
			mob->UpdateParameterValue(VAR_HP, 0);
			out_ret = 1;
		}
		return true;
	}
	return true;
}

// ASB6 0x664e5c: the same for a named NPC's monster
// OFFSET: 0x0073232A
// FUNCTION: fn_20611
bool CNpcEvent::FuncSetMonsterHP2(const char* in_npcName, const char* in_mobName, int in_hp, TokenData& out_ret)
{
	CNPC* mob = FindMobOfNpc(in_npcName, in_mobName);
	if (mob != NULL && in_hp > 0 && in_hp <= mob->m_characterInfo.maxhp && mob->m_characterInfo.hp > 0)
	{
		mob->m_characterInfo.hp = in_hp;
		mob->UpdateParameterValue(VAR_HP, 0);
		out_ret = 1;
	}
	return true;
}

// ASB6 0x664ae7: the refine level isn't limited (the exe tests "< 0 and > 20")
// OFFSET: 0x0072F6E5
// FUNCTION: fn_20516
bool CNpcEvent::FuncItemDown2(int in_ITID, int in_xPos, int in_yPos, int in_refLevel, int in_card1, int in_card2,
	int in_card3, int in_card4)
{
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc == NULL || npc->m_mapRes == NULL)
		return true;
	CITP* itp = g_itpMgr.GetITP(in_ITID);
	if (itp == NULL || itp->IsApparel() == 0 || itp->IsRefinable() == 0)
		return true;
	if (in_refLevel < 0 && in_refLevel > 20)
		return true;
	ITEM_INFO info;
	memset(&info, 0, sizeof(info));
	info.count = 1;
	info.RefiningLevel = (unsigned char)in_refLevel;
	info.IsDamaged = false;
	info.IsIdentified = false;
	info.unique_identity_numberV2 = CUIDGenerator::GetObj()->Get();
	info.mapRes = npc->m_mapRes;
	int cards[4] = { in_card1, in_card2, in_card3, in_card4 };
	for (int i = 0; i < 4; ++i)
	{
		CITP* card = g_itpMgr.GetITP((ITEMID)cards[i]);
		if (card != NULL && ((CITPCard*)card)->IsCompositionable(itp) != 0)
			info.slot.info[i] = card->m_ITID;
	}
	CMapRes* mapRes = npc->m_mapRes;
	mapRes->GetEmptyPosition(npc->GetAccountID(), in_xPos, in_yPos);
	info.xPos = in_xPos;
	info.yPos = in_yPos;
	CCharacterMgr::GetObj()->CreateItem(itp, &info);
	return true;
}

// ASB6 0x664c5d
// OFFSET: 0x0072D9C5
// FUNCTION: fn_20452
bool CNpcEvent::FuncGetElapsedTimer(TokenData& out_ret)
{
	out_ret = m_npc->GetElapsedTimer();
	return true;
}

// ASB6 0x664c94: 2 when there is no such NPC
// OFFSET: 0x0072F4A0
// FUNCTION: fn_20508
bool CNpcEvent::FuncIsEnableNpc(const char* in_npcName, TokenData& out_ret)
{
	out_ret = 2;
	CNpc* npc = m_npcMgr->GetFromName(in_npcName);
	if (npc != NULL)
	{
		const unsigned long npcID = npc->m_id;
		CNPC* ch = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(npcID, NPC_TYPE);
		if (ch != NULL)
			out_ret = ch->IsEnable();
	}
	return true;
}

// ASB6 0x664ce1 and 0x664d5d
// OFFSET: 0x0072EF54
// FUNCTION: fn_20489
bool CNpcEvent::FuncGetNpcMonsterX(const char* in_npcName, const char* in_mobName, TokenData& out_ret)
{
	CNpc* npc = m_npcMgr->GetFromName(in_npcName);
	if (npc != NULL)
	{
		const unsigned long npcID = npc->m_id;
		CNPC* ch = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(npcID, NPC_TYPE);
		if (ch != NULL)
		{
			CNPC* mob = ch->FindMyMob(in_mobName);
			if (mob != NULL)
			{
				int value = 0;
				mob->GetParameterValue(VAR_CURXPOS, value);
				out_ret = value;
			}
		}
	}
	return true;
}

// OFFSET: 0x0072EFCD
// FUNCTION: fn_20490
bool CNpcEvent::FuncGetNpcMonsterY(const char* in_npcName, const char* in_mobName, TokenData& out_ret)
{
	CNpc* npc = m_npcMgr->GetFromName(in_npcName);
	if (npc != NULL)
	{
		const unsigned long npcID = npc->m_id;
		CNPC* ch = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(npcID, NPC_TYPE);
		if (ch != NULL)
		{
			CNPC* mob = ch->FindMyMob(in_mobName);
			if (mob != NULL)
			{
				int value = 0;
				mob->GetParameterValue(VAR_CURYPOS, value);
				out_ret = value;
			}
		}
	}
	return true;
}

// ASB6 0x664dd9: at most 3 s
// OFFSET: 0x0072CC68
// FUNCTION: fn_20408
bool CNpcEvent::FuncDelayTime(int in_ms)
{
	if ((unsigned int)in_ms <= 3000)
	{
		m_delayTime = timeGetTime() + in_ms;
		return true;
	}
	return false;
}

// ASB6 0x664ea7: 1 to 30 minutes
// OFFSET: 0x00730F64
// FUNCTION: fn_20557
bool CNpcEvent::FuncNpcMontransform(int in_job, int in_minutes)
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL || in_minutes < 1 || in_minutes > 30)
		return false;
	if (g_monParameter.GetMonsterName(in_job) == NULL)
		return false;
	pc->SetEffective(EFST_MONSTER_TRANSFORM, in_minutes * 60000, in_job, 0, 0, 0);
	return true;
}

// ASB6 0x664f08: the in_no'th member (from 1) of the player's party
// OFFSET: 0x0073127C
// FUNCTION: fn_20570
bool CNpcEvent::FuncPartyMapMove(int in_no, const char* in_mapName, int in_xPos, int in_yPos)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL || pc->m_characterInfo.isGroupMaster == 0)
		return false;
	int no = 1;
	for (std::list<unsigned long>::iterator it = pc->m_groupMember.begin(); it != pc->m_groupMember.end(); ++it, ++no)
	{
		if (no != in_no)
			continue;
		MAPMOVE_MSG move = {0};
		move.Set(in_mapName, in_xPos, in_yPos, m_npcId);
		CCharacterMgr::GetObj()->SendMsg(NULL, *it, CM_MAPMOVE, (int)&move, 3, 0, MSGpar::CVar());
		break;
	}
	return true;
}

// ASB6 0x664fc5: a monster of this NPC uses a skill: in_kind 1 on its enemy, 2 on the ground, 3 on itself
// OFFSET: 0x00732C8A
// FUNCTION: fn_20639
bool CNpcEvent::FuncSkillOrder(const char* in_mobName, int in_kind, int in_SKID, int in_level, int in_xPos, int in_yPos)
{
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	if (info == NULL || in_level > info->GetMaxLevel())
		return false;
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
	{
	CNPC* mob = npc->FindMyMob(in_mobName);
	if (mob != NULL)
	{
		switch (in_kind)
		{
		case 1:
			if (g_skillTypeInfoMgr.GetType((unsigned short)in_SKID) == 2)
				return false;
			g_skillTypeInfoMgr.SendMsg(mob, in_SKID, SM_USE_SKILL, in_level, mob->GetEnemyAID(), 0, MSGpar::CVar());  // m_npcStateUpdater's enemy
			break;
		case 2:
		{
			if (g_skillTypeInfoMgr.GetType((unsigned short)in_SKID) != 2)
				return false;
			if (in_xPos == 0 || in_yPos == 0)
			{
				CCharacter* enemy = CCharacterMgr::GetObj()->FindCharacter(mob->GetEnemyAID(), 0);
				if (enemy != NULL)
				{
					MSG_TYPE1_TWODWORD pos = { 0 };
					pos.data1 = enemy->GetParameterValue64(VAR_CURXPOS);
					pos.data2 = enemy->GetParameterValue64(VAR_CURYPOS);
					g_skillTypeInfoMgr.SendMsg(mob, in_SKID, SM_USE_SKILL, in_level, 0, (int)&pos, MSGpar::CVar());
				}
			}
			else
			{
				MSG_TYPE1_TWODWORD pos = { in_xPos, in_yPos };
				g_skillTypeInfoMgr.SendMsg(mob, in_SKID, SM_USE_SKILL, in_level, 0, (int)&pos, MSGpar::CVar());
			}
			break;
		}
		case 3:
			if (g_skillTypeInfoMgr.GetType((unsigned short)in_SKID) == 2)
				return false;
			g_skillTypeInfoMgr.SendMsg(mob, in_SKID, SM_USE_SKILL, in_level, mob->GetAccountID(), 0, MSGpar::CVar());
			break;
		default:
			return false;
		}
	}
	}
	return true;
}

// ASB6 0x66519e: GetNonSlotItemSock2 with the item's name, and without a message between the threads
// OFFSET: 0x0072ED8C
// FUNCTION: fn_20486
bool CNpcEvent::FuncGetNonSlotItemSocket3(int in_refLevel, const char* in_itemName, int in_card1, int in_card2, int in_card3,
	int in_card4)
{
	// 0x66519e
	ITEMID ITID = g_itpMgr.GetITID(in_itemName);
	if (0 == ITID)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 10838,
			"invalid item name refLevel(%d) ItemName(%s) card1(%d) card2(%d) card3(%d) card4(%d)", in_refLevel, in_itemName,
			in_card1, in_card2, in_card3, in_card4);
		return false;
	}
	CITP* itp = g_itpMgr.GetITP(ITID);
	if (itp == NULL || itp->IsApparel() == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 10846,
			"not equip item refLevel(%d) ItemName(%s) card1(%d) card2(%d) card3(%d) card4(%d)", in_refLevel, in_itemName,
			in_card1, in_card2, in_card3, in_card4);
		return false;
	}
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	int cards[4] = { in_card1, in_card2, in_card3, in_card4 };
	if (pc->m_pcitemInventoryMgr.OnGetNonSlotItemSocket(ITID, cards, in_refLevel) == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcevent.cpp", 10857,
			"give item fail refLevel(%d) ItemName(%s) card1(%d) card2(%d) card3(%d) card4(%d)", in_refLevel, in_itemName,
			in_card1, in_card2, in_card3, in_card4);
		return false;
	}
	return true;
}

// ASB6 0x662be4: a progress bar over the NPC; the script goes on after it
// OFFSET: 0x00730C69
// FUNCTION: fn_20554
bool CNpcEvent::FuncNpcProgressBar(const char* in_color, int in_time)
{
	if (in_time < 1)
		return false;
	int color = 0;
	sscanf(in_color, "%x", &color);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_npcId, CM_PROGRESSBAR, color, in_time, 0, MSGpar::CVar());
	Wait(9, in_time);
	return true;
}

// ASB6 0x6652cd: asks the inter server; the script waits for IZ 0x2eec, GetPermGuildStorage reads the answer
// 0x6652a1: a date's time value
// OFFSET: 0x00731408
// FUNCTION: fn_20574
bool CNpcEvent::FuncPlayTimeOriginDateGet(TokenData& out_ret, int in_Year, int in_Month, int in_Day)
{
	CDateTime date(in_Year, in_Month, in_Day, 0, 0, 0, 0);
	out_ret = (int)date.GetTime_t();
	return true;
}

// OFFSET: 0x0072F5DF
// FUNCTION: fn_20513
bool CNpcEvent::FuncIsPermGuildStorage()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	m_answerWaitCount++;
	PACKET_ZI_REQ_GUILDSTORAGE_PERM packet = { 0 };
	packet.PacketType = 0x2eeb;
	packet.GDID = pc->GetGDID();
	packet.AID = pc->GetAccountID();
	packet.GID = pc->GetCharacterID();
	CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (char*)&packet);
	return true;
}

// ASB6 0x66534d
// OFFSET: 0x0072F1B6
// FUNCTION: fn_20496
bool CNpcEvent::FuncGetPermGuildStorage(TokenData& out_ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE);
	if (pc == NULL)
		return false;
	out_ret = (int)pc->m_InstantVar(CInstantVar::GUILD_STORAGE_USE_PERM);
	pc->m_InstantVar(CInstantVar::GUILD_STORAGE_USE_PERM, 0);
	return true;
}

// ASB6 0x664979: the clan whose master in Clanconfig.lua is this NPC; 0 = asked, else why not
// OFFSET: 0x0072F8E7
// FUNCTION: fn_20519
bool CNpcEvent::FuncJoinClan(TokenData& out_ret)
{
	CPC* pc = dynamic_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE));
	if (pc != NULL)
		out_ret = CClanSystem::GetObj()->ReqJoinClan(m_npc->m_name.c_str(), pc);
	return true;
}

// ASB6 0x6649db
// OFFSET: 0x0072FA6D
// FUNCTION: fn_20525
bool CNpcEvent::FuncLeaveClan(TokenData& out_ret)
{
	CPC* pc = dynamic_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_pcId, PC_TYPE));
	if (pc != NULL)
		out_ret = CClanSystem::GetObj()->ReqLeaveClan(m_npc->m_name.c_str(), pc);
	return true;
}

// ASB6 0x664a3f
// OFFSET: 0x00731D02
// FUNCTION: fn_20596
bool CNpcEvent::FuncSetClanMaster()
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_npcId, NPC_TYPE);
	if (npc != NULL)
		return CClanSystem::GetObj()->SetClanMaster(npc);
	return false;
}

#include "NpcEvt.h"
#include "QuestEventMgr.h"
#include "Rodex/CRodexMgr.h"
#include "CZoneStrMgr.h"
#include "NpcEventAsb7.inl"

// OFFSET: 0x00730CC4
// FUNCTION: fn_20555
unsigned long CNpcEvent::FuncNpc2(NpcSvrNpcInfo* info, bool)
{
	const std::string mapName = GetMapFileName(info->zone);
	if (GetLocalServerID() != CMapInfoMgr::GetObj()->GetServerID(mapName) && !CDynamicNPCMgr::GetObj()->IsDynamic(info->name))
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
	if (CDynamicNPCMgr::GetObj()->IsDynamic(info->name) == true)
		CDynamicNPCMgr::GetObj()->InsertInfo(info->name, aid.m_aid, *info);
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
bool CNpcEvent::FuncMDungeon_Npc(NpcSvrNpcInfo* info, bool)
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
