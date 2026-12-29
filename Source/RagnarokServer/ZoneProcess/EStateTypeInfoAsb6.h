// ASB6's effect states that the base build does not have (118 of them; the ids and the registration order are measured in
// ASB6's EStateTypeInfoMgr::Create, 0x57ab04). EStateTypeInfoAsb6.inc has their functions.
#pragma once

#include "AegisBuilds.h"

#include "EStateTypeInfo.h"
#include "ZoneEnums.h"

// a state without functions of its own: a mark that scripts, skills and the client read
#define AEGIS_ASB6_STATE(in_Name) \
	class ESTATE_##in_Name : public ESTATE \
	{ \
	public: \
		ESTATE_##in_Name() : ESTATE(EFST_##in_Name, "EFST_" #in_Name) {} \
		virtual ~ESTATE_##in_Name() {} \
	}

// a state whose work is in the effect scripts
#define AEGIS_ASB6_SCRIPT_STATE(in_Name) \
	class ESTATE_##in_Name : public ESTATE_SCRIPT \
	{ \
	public: \
		ESTATE_##in_Name() : ESTATE_SCRIPT(EFST_##in_Name, "EFST_" #in_Name) {} \
		virtual ~ESTATE_##in_Name() {} \
	}

// OFFSET: 0x005BAB85
// FUNCTION: fn_10051
AEGIS_ASB6_SCRIPT_STATE(GLASTHEIM_ATK);
// OFFSET: 0x005BABD5
// FUNCTION: fn_10052
AEGIS_ASB6_SCRIPT_STATE(GLASTHEIM_DEF);
// OFFSET: 0x005BAC25
// FUNCTION: fn_10053
AEGIS_ASB6_SCRIPT_STATE(GLASTHEIM_HEAL);
// OFFSET: 0x005BAC75
// FUNCTION: fn_10054
AEGIS_ASB6_SCRIPT_STATE(GLASTHEIM_HIDDEN);
// OFFSET: 0x005BAD65
// FUNCTION: fn_10057
AEGIS_ASB6_SCRIPT_STATE(GLASTHEIM_STATE);
// OFFSET: 0x005BAD15
// FUNCTION: fn_10056
AEGIS_ASB6_SCRIPT_STATE(GLASTHEIM_ITEMDEF);
// OFFSET: 0x005BACC5
// FUNCTION: fn_10055
AEGIS_ASB6_SCRIPT_STATE(GLASTHEIM_HPSP);
class ESTATE_ALMIGHTY : public ESTATE_SCRIPT
{
public:
	// OFFSET: 0x005B5815
	// FUNCTION: fn_09783
	ESTATE_ALMIGHTY() : ESTATE_SCRIPT(EFST_ALMIGHTY, "EFST_ALMIGHTY") {}
	virtual ~ESTATE_ALMIGHTY() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43f0e5
};
// OFFSET: 0x005BB8A1
// FUNCTION: fn_10093
AEGIS_ASB6_SCRIPT_STATE(GVG_GIANT);
// OFFSET: 0x005BB8F1
// FUNCTION: fn_10094
AEGIS_ASB6_SCRIPT_STATE(GVG_GOLEM);
// OFFSET: 0x005BBA31
// FUNCTION: fn_10098
AEGIS_ASB6_SCRIPT_STATE(GVG_STUN);
// OFFSET: 0x005BB9E1
// FUNCTION: fn_10097
AEGIS_ASB6_SCRIPT_STATE(GVG_STONE);
// OFFSET: 0x005BB851
// FUNCTION: fn_10092
AEGIS_ASB6_SCRIPT_STATE(GVG_FREEZ);
// OFFSET: 0x005BB991
// FUNCTION: fn_10096
AEGIS_ASB6_SCRIPT_STATE(GVG_SLEEP);
// OFFSET: 0x005BB801
// FUNCTION: fn_10091
AEGIS_ASB6_SCRIPT_STATE(GVG_CURSE);
// OFFSET: 0x005BB941
// FUNCTION: fn_10095
AEGIS_ASB6_SCRIPT_STATE(GVG_SILENCE);
// OFFSET: 0x005BB7B1
// FUNCTION: fn_10090
AEGIS_ASB6_SCRIPT_STATE(GVG_BLIND);
// OFFSET: 0x005BA815
// FUNCTION: fn_10040
AEGIS_ASB6_SCRIPT_STATE(GEFFEN_MAGIC1);
// OFFSET: 0x005BA865
// FUNCTION: fn_10041
AEGIS_ASB6_SCRIPT_STATE(GEFFEN_MAGIC2);
// OFFSET: 0x005BA8B5
// FUNCTION: fn_10042
AEGIS_ASB6_SCRIPT_STATE(GEFFEN_MAGIC3);
// OFFSET: 0x005C0F40
// FUNCTION: fn_10371
AEGIS_ASB6_SCRIPT_STATE(QUEST_BUFF1);
// OFFSET: 0x005C0F90
// FUNCTION: fn_10372
AEGIS_ASB6_SCRIPT_STATE(QUEST_BUFF2);
// OFFSET: 0x005C0FE0
// FUNCTION: fn_10373
AEGIS_ASB6_SCRIPT_STATE(QUEST_BUFF3);
// OFFSET: 0x005C46AA
// FUNCTION: fn_10548
AEGIS_ASB6_SCRIPT_STATE(SWORDCLAN);
// OFFSET: 0x005B5C1C
// FUNCTION: fn_09796
AEGIS_ASB6_SCRIPT_STATE(ARCWANDCLAN);
// OFFSET: 0x005BB212
// FUNCTION: fn_10072
AEGIS_ASB6_SCRIPT_STATE(GOLDENMACECLAN);
// OFFSET: 0x005B78F6
// FUNCTION: fn_09889
AEGIS_ASB6_SCRIPT_STATE(CROSSBOWCLAN);
// OFFSET: 0x005B99A7
// FUNCTION: fn_09994
AEGIS_ASB6_SCRIPT_STATE(FENRIR_CARD);
// OFFSET: 0x005BFC45
// FUNCTION: fn_10310
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE1);
// OFFSET: 0x005BFC95
// FUNCTION: fn_10311
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE2);
// OFFSET: 0x005BFCE5
// FUNCTION: fn_10312
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE3);
// OFFSET: 0x005BFD35
// FUNCTION: fn_10313
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE4);
// OFFSET: 0x005BFD85
// FUNCTION: fn_10314
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE5);
// OFFSET: 0x005BFDD5
// FUNCTION: fn_10315
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE6);
// OFFSET: 0x005BFE25
// FUNCTION: fn_10316
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE7);
// OFFSET: 0x005BFE75
// FUNCTION: fn_10317
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE8);
// OFFSET: 0x005BFEC5
// FUNCTION: fn_10318
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE9);
// OFFSET: 0x005BFBF5
// FUNCTION: fn_10309
AEGIS_ASB6_SCRIPT_STATE(PACKING_ENVELOPE10);
// OFFSET: 0x005C5E02
// FUNCTION: fn_10623
AEGIS_ASB6_SCRIPT_STATE(ZONGZI_POUCH_TRANS);
// OFFSET: 0x005B8436
// FUNCTION: fn_09925
AEGIS_ASB6_SCRIPT_STATE(DECORATION_OF_MUSIC);
// OFFSET: 0x005BEB24
// FUNCTION: fn_10255
AEGIS_ASB6_SCRIPT_STATE(MTF_MHP);
// OFFSET: 0x005BEBC4
// FUNCTION: fn_10257
AEGIS_ASB6_SCRIPT_STATE(MTF_MSP);
// OFFSET: 0x005BEC14
// FUNCTION: fn_10258
AEGIS_ASB6_SCRIPT_STATE(MTF_PUMPKIN);
// OFFSET: 0x005BE994
// FUNCTION: fn_10250
AEGIS_ASB6_SCRIPT_STATE(MTF_HITFLEE);
// OFFSET: 0x005BE8A4
// FUNCTION: fn_10247
AEGIS_ASB6_SCRIPT_STATE(MTF_CRIDAMAGE2);
// OFFSET: 0x005BED04
// FUNCTION: fn_10261
AEGIS_ASB6_SCRIPT_STATE(MTF_SPDRAIN);
// OFFSET: 0x005C474A
// FUNCTION: fn_10550
AEGIS_ASB6_SCRIPT_STATE(S_HEALPOTION);
// OFFSET: 0x005BEA34
// FUNCTION: fn_10252
AEGIS_ASB6_SCRIPT_STATE(MTF_MARIONETTE);
// OFFSET: 0x005BE9E4
// FUNCTION: fn_10251
AEGIS_ASB6_SCRIPT_STATE(MTF_LUDE);
// OFFSET: 0x005BE944
// FUNCTION: fn_10249
AEGIS_ASB6_SCRIPT_STATE(MTF_CRUISER);
// OFFSET: 0x005B892A
// FUNCTION: fn_09941
AEGIS_ASB6_SCRIPT_STATE(DRACULA_CARD);
// OFFSET: 0x005B70D9
// FUNCTION: fn_09863
AEGIS_ASB6_SCRIPT_STATE(CHERRY_BLOSSOM_CAKE);
// OFFSET: 0x005C20B9
// FUNCTION: fn_10427
AEGIS_ASB6_SCRIPT_STATE(RUNEHELM);
// OFFSET: 0x005BC161
// FUNCTION: fn_10121
AEGIS_ASB6_SCRIPT_STATE(HELM_VERKANA);
// OFFSET: 0x005BC071
// FUNCTION: fn_10118
AEGIS_ASB6_SCRIPT_STATE(HELM_RHYDO);
// OFFSET: 0x005BC0C1
// FUNCTION: fn_10119
AEGIS_ASB6_SCRIPT_STATE(HELM_TURISUS);
// OFFSET: 0x005BBFD1
// FUNCTION: fn_10116
AEGIS_ASB6_SCRIPT_STATE(HELM_HAGALAS);
// OFFSET: 0x005BC021
// FUNCTION: fn_10117
AEGIS_ASB6_SCRIPT_STATE(HELM_ISIA);
// OFFSET: 0x005BBF81
// FUNCTION: fn_10115
AEGIS_ASB6_SCRIPT_STATE(HELM_ASIR);
// OFFSET: 0x005BC111
// FUNCTION: fn_10120
AEGIS_ASB6_SCRIPT_STATE(HELM_URJ);

// OFFSET: 0x005C18F2
// FUNCTION: fn_10402
AEGIS_ASB6_STATE(REUSE_LIMIT_ECL);
// OFFSET: 0x005B74E9
// FUNCTION: fn_09876
AEGIS_ASB6_STATE(CLAN_INFO);
// OFFSET: 0x005C1B72
// FUNCTION: fn_10410
AEGIS_ASB6_STATE(REUSE_LIMIT_RECALL);
// OFFSET: 0x005BCB19
// FUNCTION: fn_10152
AEGIS_ASB6_STATE(ITEM_ATKMAX);
// OFFSET: 0x005BCB69
// FUNCTION: fn_10153
AEGIS_ASB6_STATE(ITEM_ATKMIN);
// OFFSET: 0x005BCBB9
// FUNCTION: fn_10154
AEGIS_ASB6_STATE(ITEM_MATKMAX);
// OFFSET: 0x005BCC09
// FUNCTION: fn_10155
AEGIS_ASB6_STATE(ITEM_MATKMIN);
// OFFSET: 0x005BE043
// FUNCTION: fn_10220
AEGIS_ASB6_STATE(MAXPAIN);
// OFFSET: 0x005B9817
// FUNCTION: fn_09989
AEGIS_ASB6_STATE(E_CHAIN);
// OFFSET: 0x005BC38E
// FUNCTION: fn_10128
AEGIS_ASB6_STATE(H_MINE_EXPLOSION);
// OFFSET: 0x005C1BC2
// FUNCTION: fn_10411
AEGIS_ASB6_STATE(REUSE_LIMIT_S_HEAL_POTION);
// OFFSET: 0x005BA5D4
// FUNCTION: fn_10033
AEGIS_ASB6_STATE(FSTONE);
// OFFSET: 0x005BD7E5
// FUNCTION: fn_10193
AEGIS_ASB6_STATE(LJOSALFAR);
// OFFSET: 0x005BBC61
// FUNCTION: fn_10105
AEGIS_ASB6_STATE(HAPPINESS_STAR);
// OFFSET: 0x005BDEB9
// FUNCTION: fn_10215
AEGIS_ASB6_STATE(MAPLE_FALLS);
// OFFSET: 0x005BE26D
// FUNCTION: fn_10227
AEGIS_ASB6_STATE(MERMAID_LONGING);
// OFFSET: 0x005BDA62
// FUNCTION: fn_10201
AEGIS_ASB6_STATE(MAGICAL_FEATHER);
// OFFSET: 0x005BAB35
// FUNCTION: fn_10050
AEGIS_ASB6_STATE(GIFT_OF_SNOW);
// OFFSET: 0x005BBD51
// FUNCTION: fn_10108
AEGIS_ASB6_STATE(HEAD_EQUIPMENT_EFFECT);

#undef AEGIS_ASB6_SCRIPT_STATE
#undef AEGIS_ASB6_STATE

class ESTATE_ENTRY_QUEUE_APPLY_DELAY : public ESTATE
{
public:
	// OFFSET: 0x005B9140
	// FUNCTION: fn_09967
	ESTATE_ENTRY_QUEUE_APPLY_DELAY() : ESTATE(EFST_ENTRY_QUEUE_APPLY_DELAY, "EFST_ENTRY_QUEUE_APPLY_DELAY") {}
	virtual ~ESTATE_ENTRY_QUEUE_APPLY_DELAY() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
};

class ESTATE_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT : public ESTATE
{
public:
	// OFFSET: 0x005B9190
	// FUNCTION: fn_09968
	ESTATE_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT() : ESTATE(EFST_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT, "EFST_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT") {}
	virtual ~ESTATE_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_UNKNOWN_NAME : public ESTATE
{
public:
	// OFFSET: 0x005C4FFE
	// FUNCTION: fn_10578
	ESTATE_UNKNOWN_NAME() : ESTATE(EFST_UNKNOWN_NAME, "EFST_UNKNOWN_NAME") {}
	virtual ~ESTATE_UNKNOWN_NAME() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
};

class ESTATE_RAY_OF_PROTECTION : public ESTATE
{
public:
	// OFFSET: 0x005C10D0
	// FUNCTION: fn_10376
	ESTATE_RAY_OF_PROTECTION() : ESTATE(EFST_RAY_OF_PROTECTION, "EFST_RAY_OF_PROTECTION") {}
	virtual ~ESTATE_RAY_OF_PROTECTION() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_HANDICAPSTATE_ICEEXPLO : public ESTATE
{
public:
	// OFFSET: 0x005BBBC1
	// FUNCTION: fn_10103
	ESTATE_HANDICAPSTATE_ICEEXPLO() : ESTATE(EFST_HANDICAPSTATE_ICEEXPLO, "EFST_HANDICAPSTATE_ICEEXPLO") {}
	virtual ~ESTATE_HANDICAPSTATE_ICEEXPLO() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_PC_STOP : public ESTATE
{
public:
	// OFFSET: 0x005C00A2
	// FUNCTION: fn_10324
	ESTATE_PC_STOP() : ESTATE(EFST_PC_STOP, "EFST_PC_STOP") {}
	virtual ~ESTATE_PC_STOP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_FRIGG_SONG : public ESTATE
{
public:
	// OFFSET: 0x005BA534
	// FUNCTION: fn_10031
	ESTATE_FRIGG_SONG() : ESTATE(EFST_FRIGG_SONG, "EFST_FRIGG_SONG") {}
	virtual ~ESTATE_FRIGG_SONG() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_OFFERTORIUM : public ESTATE
{
public:
	// OFFSET: 0x005BF7E8
	// FUNCTION: fn_10296
	ESTATE_OFFERTORIUM() : ESTATE(EFST_OFFERTORIUM, "EFST_OFFERTORIUM") {}
	virtual ~ESTATE_OFFERTORIUM() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_TELEKINESIS_INTENSE : public ESTATE
{
public:
	// OFFSET: 0x005C492A
	// FUNCTION: fn_10556
	ESTATE_TELEKINESIS_INTENSE() : ESTATE(EFST_TELEKINESIS_INTENSE, "EFST_TELEKINESIS_INTENSE") {}
	virtual ~ESTATE_TELEKINESIS_INTENSE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_FULL_THROTTLE : public ESTATE
{
public:
	// OFFSET: 0x005BA674
	// FUNCTION: fn_10035
	ESTATE_FULL_THROTTLE() : ESTATE(EFST_FULL_THROTTLE, "EFST_FULL_THROTTLE") {}
	virtual ~ESTATE_FULL_THROTTLE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_REBOUND : public ESTATE
{
public:
	// OFFSET: 0x005C1120
	// FUNCTION: fn_10377
	ESTATE_REBOUND() : ESTATE(EFST_REBOUND, "EFST_REBOUND") {}
	virtual ~ESTATE_REBOUND() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

bool IsHandicapStateBlockedByKingsGrace(int in_State);  // for CActor::SetHandicapState

class ESTATE_KINGS_GRACE : public ESTATE
{
public:
	// OFFSET: 0x005BD066
	// FUNCTION: fn_10169
	ESTATE_KINGS_GRACE() : ESTATE(EFST_KINGS_GRACE, "EFST_KINGS_GRACE") {}
	virtual ~ESTATE_KINGS_GRACE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_UNLIMIT : public ESTATE
{
public:
	// OFFSET: 0x005C504E
	// FUNCTION: fn_10579
	ESTATE_UNLIMIT() : ESTATE(EFST_UNLIMIT, "EFST_UNLIMIT") {}
	virtual ~ESTATE_UNLIMIT() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_DARKCROW : public ESTATE
{
public:
	// OFFSET: 0x005B7E46
	// FUNCTION: fn_09906
	ESTATE_DARKCROW() : ESTATE(EFST_DARKCROW, "EFST_DARKCROW") {}
	virtual ~ESTATE_DARKCROW() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_ILLUSIONDOPING : public ESTATE
{
public:
	// OFFSET: 0x005BC47B
	// FUNCTION: fn_10131
	ESTATE_ILLUSIONDOPING() : ESTATE(EFST_ILLUSIONDOPING, "EFST_ILLUSIONDOPING") {}
	virtual ~ESTATE_ILLUSIONDOPING() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_WIDEWEB : public ESTATE
{
public:
	// OFFSET: 0x005C58B5
	// FUNCTION: fn_10606
	ESTATE_WIDEWEB() : ESTATE(EFST_WIDEWEB, "EFST_WIDEWEB") {}
	virtual ~ESTATE_WIDEWEB() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_CHILL : public ESTATE
{
public:
	// OFFSET: 0x005B7129
	// FUNCTION: fn_09864
	ESTATE_CHILL() : ESTATE(EFST_CHILL, "EFST_CHILL") {}
	virtual ~ESTATE_CHILL() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
};

class ESTATE_BURNT : public ESTATE
{
public:
	// OFFSET: 0x005B6B8C
	// FUNCTION: fn_09846
	ESTATE_BURNT() : ESTATE(EFST_BURNT, "EFST_BURNT") {}
	virtual ~ESTATE_BURNT() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_FLASHCOMBO : public ESTATE
{
public:
	// OFFSET: 0x005B9C27
	// FUNCTION: fn_10002
	ESTATE_FLASHCOMBO() : ESTATE(EFST_FLASHCOMBO, "EFST_FLASHCOMBO") {}
	virtual ~ESTATE_FLASHCOMBO() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_B_TRAP : public ESTATE
{
public:
	// OFFSET: 0x005B6BDC
	// FUNCTION: fn_09847
	ESTATE_B_TRAP() : ESTATE(EFST_B_TRAP, "EFST_B_TRAP") {}
	virtual ~ESTATE_B_TRAP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_C_MARKER : public ESTATE
{
public:
	// OFFSET: 0x005B7B76
	// FUNCTION: fn_09897
	ESTATE_C_MARKER() : ESTATE(EFST_C_MARKER, "EFST_C_MARKER") {}
	virtual ~ESTATE_C_MARKER() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_H_MINE : public ESTATE
{
public:
	// OFFSET: 0x005BC33E
	// FUNCTION: fn_10127
	ESTATE_H_MINE() : ESTATE(EFST_H_MINE, "EFST_H_MINE") {}
	virtual ~ESTATE_H_MINE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_P_ALTER : public ESTATE
{
public:
	// OFFSET: 0x005C0EA3
	// FUNCTION: fn_10369
	ESTATE_P_ALTER() : ESTATE(EFST_P_ALTER, "EFST_P_ALTER") {}
	virtual ~ESTATE_P_ALTER() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_HEAT_BARREL : public ESTATE
{
public:
	// OFFSET: 0x005BBE91
	// FUNCTION: fn_10112
	ESTATE_HEAT_BARREL() : ESTATE(EFST_HEAT_BARREL, "EFST_HEAT_BARREL") {}
	virtual ~ESTATE_HEAT_BARREL() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_HEAT_BARREL_AFTER : public ESTATE
{
public:
	// OFFSET: 0x005BBEE1
	// FUNCTION: fn_10113
	ESTATE_HEAT_BARREL_AFTER() : ESTATE(EFST_HEAT_BARREL_AFTER, "EFST_HEAT_BARREL_AFTER") {}
	virtual ~ESTATE_HEAT_BARREL_AFTER() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_ANTI_M_BLAST : public ESTATE
{
public:
	// OFFSET: 0x005B5A8F
	// FUNCTION: fn_09791
	ESTATE_ANTI_M_BLAST() : ESTATE(EFST_ANTI_M_BLAST, "EFST_ANTI_M_BLAST") {}
	// OFFSET: 0x005C6528
	// FUNCTION: fn_10646
	virtual ~ESTATE_ANTI_M_BLAST() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_SLUGSHOT : public ESTATE
{
public:
	// OFFSET: 0x005C2BAC
	// FUNCTION: fn_10462
	ESTATE_SLUGSHOT() : ESTATE(EFST_SLUGSHOT, "EFST_SLUGSHOT") {}
	virtual ~ESTATE_SLUGSHOT() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_GN_CHANGEMATERIAL_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005BAFE2
	// FUNCTION: fn_10065
	ESTATE_GN_CHANGEMATERIAL_OPERATOR() : ESTATE(EFST_GN_CHANGEMATERIAL_OPERATOR, "EFST_GN_CHANGEMATERIAL_OPERATOR") {}
	virtual ~ESTATE_GN_CHANGEMATERIAL_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_GN_MIX_COOKING_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005BB082
	// FUNCTION: fn_10067
	ESTATE_GN_MIX_COOKING_OPERATOR() : ESTATE(EFST_GN_MIX_COOKING_OPERATOR, "EFST_GN_MIX_COOKING_OPERATOR") {}
	virtual ~ESTATE_GN_MIX_COOKING_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_GN_MAKEBOMB_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005BB032
	// FUNCTION: fn_10066
	ESTATE_GN_MAKEBOMB_OPERATOR() : ESTATE(EFST_GN_MAKEBOMB_OPERATOR, "EFST_GN_MAKEBOMB_OPERATOR") {}
	virtual ~ESTATE_GN_MAKEBOMB_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_GN_S_PHARMACY_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005BB122
	// FUNCTION: fn_10069
	ESTATE_GN_S_PHARMACY_OPERATOR() : ESTATE(EFST_GN_S_PHARMACY_OPERATOR, "EFST_GN_S_PHARMACY_OPERATOR") {}
	virtual ~ESTATE_GN_S_PHARMACY_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005C314C
	// FUNCTION: fn_10480
	ESTATE_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR() : ESTATE(EFST_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR, "EFST_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR") {}
	virtual ~ESTATE_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_SO_EL_ANALYSIS_COMBINATION_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005C30FC
	// FUNCTION: fn_10479
	ESTATE_SO_EL_ANALYSIS_COMBINATION_OPERATOR() : ESTATE(EFST_SO_EL_ANALYSIS_COMBINATION_OPERATOR, "EFST_SO_EL_ANALYSIS_COMBINATION_OPERATOR") {}
	virtual ~ESTATE_SO_EL_ANALYSIS_COMBINATION_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_NC_MAGICDECOY_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005BF164
	// FUNCTION: fn_10275
	ESTATE_NC_MAGICDECOY_OPERATOR() : ESTATE(EFST_NC_MAGICDECOY_OPERATOR, "EFST_NC_MAGICDECOY_OPERATOR") {}
	virtual ~ESTATE_NC_MAGICDECOY_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_GC_POISONINGWEAPON_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005BA775
	// FUNCTION: fn_10038
	ESTATE_GC_POISONINGWEAPON_OPERATOR() : ESTATE(EFST_GC_POISONINGWEAPON_OPERATOR, "EFST_GC_POISONINGWEAPON_OPERATOR") {}
	virtual ~ESTATE_GC_POISONINGWEAPON_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_WS_WEAPONREFINE_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005C5B82
	// FUNCTION: fn_10615
	ESTATE_WS_WEAPONREFINE_OPERATOR() : ESTATE(EFST_WS_WEAPONREFINE_OPERATOR, "EFST_WS_WEAPONREFINE_OPERATOR") {}
	virtual ~ESTATE_WS_WEAPONREFINE_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_BS_REPAIRWEAPON_OPERATOR : public ESTATE
{
public:
	// OFFSET: 0x005B6AEC
	// FUNCTION: fn_09844
	ESTATE_BS_REPAIRWEAPON_OPERATOR() : ESTATE(EFST_BS_REPAIRWEAPON_OPERATOR, "EFST_BS_REPAIRWEAPON_OPERATOR") {}
	virtual ~ESTATE_BS_REPAIRWEAPON_OPERATOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};
