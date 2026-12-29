// ZoneProcessStuff.cpp (base build ZoneProcessStuff.obj): the zone's free helper functions.
#pragma once

class CPC;
struct EQUIPSLOTINFO;

void shutdownlog();
#include "AegisBuilds.h"
int GetPureJob(int job);
#include "../../common/JobNames.h"
// the gunslingers with the rebellions, and the soul reapers: they keep something else in the spheres' place, so the
// monks' skills pass them by (0x487cb8 gives 24 and 4240 for them; the name is ours)
#define IsSpiritJobOfItsOwn(in_Job) (CPC::GetCategoryThirdJob(in_Job) == JT_GUNSLINGER || CPC::GetCategoryThirdJob(in_Job) == JT_SOUL_REAPER)
void InitRefinerySuccessPercent();
int GetRefinerySuccessPercent(int in_Kind, int in_Level, bool in_Advanced);
int GetLocalServerID();
int GetServerRandom(int in_Min, int in_Max);
int IsSetting(unsigned int in_Kind);
void OutputServerIdentity(const char* const in_Name);
void ZoneServerIdentity();
void CopyEquipItemSlotInfo(EQUIPSLOTINFO* out_Slot, EQUIPSLOTINFO* in_Slot);
long GetServerTime();
bool ScriptCompile();
const char* GetRootPath();
void OutputDebugLog(bool in_Flag);
void SendPacket_ZC_MSG_SKILL(CPC* const in_pc, int in_SKID, int in_Msg);  // PC3rd2_Genetic.cpp
class CCharacter;
void myKnockback(CCharacter* in_cpCh, int in_Dist, int in_Par3, bool in_Flag);
