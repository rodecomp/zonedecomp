// What the CPCClientUpdater unit's parts include (PCClientUpdater.cpp includes the .inc parts after this).
#pragma once
#include "stdafx.h"
#include <winsock2.h>
#include <mmsystem.h>
#include "PCClientUpdater.h"
#include "PC.h"
// part 2 (inv40) includes
#include "CharacterMgr.h"
#include "../../common/packet.h"
#include "NCriticalErrorLog.h"
#include "MapRes.h"
#include "ZoneProcessStuff.h"
#include "ObjectRecycleMgr.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include "PCPacketHandlerPackets.h"
#include "NpcSvr.h"
#include "BattleFieldMapRes.h"
#include "ZoneScript.h"
#include "MapResMgr.h"
#include "../shared/CMapInfoMgr.h"
#include "../shared/ServerInfo.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "NPC.h"
#include "NPCUpdater.h"
#include "Item.h"
#include "Skill.h"
#include "SectionMgr.h"
#include "../../common/packet.h"
#include "ZoneEnums.h"
#include "NMemoryHelper.h"
#include "MonParameterMgr.h"
#include <malloc.h>
#include "StatpointPerLevel.h"
#include "ExpParameter.h"
#include "StatusLog.h"
#include "SkillLog.h"
#include "AdvancedDBLog/CPlayTimeMapLogMgr.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "StatusPlusInfoByJLV.h"
#include "PCSkill.h"
#include "PCProperty.h"

extern CStatusLog g_statusLog;
extern CSkillLog g_skillLog;
#include "../shared/NCriticalErrorLog.h"
#include "MapResMgr.h"
#include "PCItemInventoryMgr.h"

#include "CVarLenPacketPtr.h"
#include "ZGuildMgr.h"
#include "../shared/Guild.h"
#include "NPCMercenaryV2.h"
#include "Inventory.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "RoomMgr.h"
#include "MSGpar.h"
#include "EStateTypeInfoMgr.h"
#include "EStateTypeInfo.h"
#include "EFFECTIVE_INFO.h"
#if _MSC_VER < 1600
#include <math.h>  // sqrt: VC2010 gets it with the STL headers
#endif
#include "C2InterServerClient.h"
#include "CEntryQueueMgr.h"
