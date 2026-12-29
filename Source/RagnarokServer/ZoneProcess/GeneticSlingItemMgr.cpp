// GeneticSlingItemMgr.obj: the Genetic's sling items (base build PDB; item IDs 0x3081.. are eaten, 0x33cc.. thrown).
// LTCG gives the helpers their own registers.
#include "AegisChanges.h"
#include "ScriptFunc.h"
#include <winsock2.h>
#include <windows.h>
#include <stdlib.h>
#include <new>
#include <list>
#include <map>
#include <string>
#include <vector>
#include "GeneticSlingItemMgr.h"
#include "Actor.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "ITZMsg.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
CGeneticSlingItemMgr* CGeneticSlingItemMgr::m_cpSelf = NULL;

namespace
{
// INLINED
__forceinline void SendDamage(CActor* in_cpFirst, CActor* in_cpSecond, int in_Damage, int in_ITID)
{
	COMMAND_QUEUE command;
	command.commandID = USE_AUTOSPELL_IN;
	command.executionTime = timeGetTime() + 100;
	command.sender = in_cpFirst->GetAccountID();
	command.par1 = 0x9c2;
	command.par2 = in_cpSecond->GetAccountID();
	command.par3 = 1;
	command.par4 = 0;
	command.par5 = 0;
	command.par6 = 0;
	command.par7 = MSGpar::PutInts(in_Damage, in_ITID);
	in_cpFirst->InsertCommand(&command);
}
// INLINED
__forceinline void AddStatus(CActor* in_cpActor, int in_Status, int in_Amount)
{
	CITZMsg msg(0, 0x10);
	msg.m_pad0 = in_Status;
	msg.m_statusID = in_Amount;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}
// INLINED
__forceinline void TakeStatus(CActor* in_cpActor, int in_Status, int in_Amount)
{
	CITZMsg msg(0, 0x11);
	msg.m_pad0 = 0;
	msg.m_statusID = in_Status;
	msg.m_amount = abs(in_Amount);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}
// OFFSET: 0x0059E3FF
// FUNCTION: fn_08873
__declspec(noinline) void OnConsume_II_SAVAGE_STEAK(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_SAVAGE_STEAK, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059DEBA
// FUNCTION: fn_08858
__declspec(noinline) void OnConsume_II_COCKTAIL_WARG_BLOOD(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_COCKTAIL_WARG_BLOOD, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059E3DB
// FUNCTION: fn_08872
__declspec(noinline) void OnConsume_II_PUTTI_TAILS_NOODLES(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_PUTTI_TAILS_NOODLES, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059EB9C
// FUNCTION: fn_08883
__declspec(noinline) void OnThrow_II_DARK_LUMP(CActor* in_cpFirst, CActor* in_cpSecond)
{
	int a = 0;
	int b = 0;
	int c = 0;
	in_cpFirst->GetParameterValue(VAR_DEX, a);
	in_cpFirst->GetParameterValue(VAR_AGI, b);
	in_cpFirst->GetParameterValue(VAR_STR, c);
	SendDamage(in_cpFirst, in_cpSecond, (b + c + a) / 3, 0x33d1);
}
// OFFSET: 0x0059EAD2
// FUNCTION: fn_08882
__declspec(noinline) void OnThrow_II_DARK_HARD_LUMP(CActor* in_cpFirst, CActor* in_cpSecond)
{
	int a = 0;
	int b = 0;
	int c = 0;
	in_cpFirst->GetParameterValue(VAR_DEX, a);
	in_cpFirst->GetParameterValue(VAR_AGI, b);
	in_cpFirst->GetParameterValue(VAR_STR, c);
	SendDamage(in_cpFirst, in_cpSecond, (a + b + c) / 2, 0x33d2);
}
// OFFSET: 0x0059F676
// FUNCTION: fn_08909
__declspec(noinline) void OnThrow_II_VERY_HARD_LUMP(CActor* in_cpFirst, CActor* in_cpSecond)
{
	int a = 0;
	int b = 0;
	int c = 0;
	in_cpFirst->GetParameterValue(VAR_DEX, a);
	in_cpFirst->GetParameterValue(VAR_AGI, b);
	in_cpFirst->GetParameterValue(VAR_STR, c);
	SendDamage(in_cpFirst, in_cpSecond, c + b + a, 0x33d3);
}
// OFFSET: 0x0059ED3E
// FUNCTION: fn_08885
__declspec(noinline) void OnThrow_II_MYSTERIOUS_POWDER(CActor* in_cpFirst, CActor* in_cpSecond)
{
	in_cpSecond->SetEffective(EFST_MYSTERIOUS_POWDER, 0x2710, 1, 0, 0, 0);
}
// OFFSET: 0x0059E925
// FUNCTION: fn_08880
__declspec(noinline) void OnThrow_II_APPLE_BOMB(CActor* in_cpFirst, CActor* in_cpSecond)
{
	int a = 0;
	int b = 0;
	int c = 0;
	in_cpFirst->GetParameterValue(VAR_STR, a);
	in_cpFirst->GetParameterValue(VAR_DEX, b);
	in_cpFirst->GetParameterValue(VAR_CLEVEL, c);
	SendDamage(in_cpFirst, in_cpSecond, (a + b + 0x12c) * (c / 100), 0x33cc);
}
// OFFSET: 0x0059F739
// FUNCTION: fn_08910
__declspec(noinline) void OnThrow_II_YAJI_BOMB(CActor* in_cpFirst, CActor* in_cpSecond)
{
	int a = 0;
	int b = 0;
	int c = 0;
	int d = 0;
	in_cpFirst->GetParameterValue(VAR_STR, a);
	in_cpFirst->GetParameterValue(VAR_DEX, b);
	in_cpFirst->GetParameterValue(VAR_CLEVEL, c);
	SendDamage(in_cpFirst, in_cpSecond, (a + b + 0x320) * (c / 100), 0x33cd);
}
// OFFSET: 0x0059EC67
// FUNCTION: fn_08884
__declspec(noinline) void OnThrow_II_MELON_BOMB(CActor* in_cpFirst, CActor* in_cpSecond)
{
	int a = 0;
	int b = 0;
	int c = 0;
	in_cpFirst->GetParameterValue(VAR_STR, a);
	in_cpFirst->GetParameterValue(VAR_DEX, b);
	in_cpFirst->GetParameterValue(VAR_CLEVEL, c);
	SendDamage(in_cpFirst, in_cpSecond, (a + b + 0x1f4) * (c / 100), 0x33ce);
}
// OFFSET: 0x0059ED62
// FUNCTION: fn_08886
__declspec(noinline) void OnThrow_II_PINE_BOMB(CActor* in_cpFirst, CActor* in_cpSecond)
{
	int a = 0;
	int b = 0;
	int c = 0;
	in_cpFirst->GetParameterValue(VAR_STR, a);
	in_cpFirst->GetParameterValue(VAR_DEX, b);
	in_cpFirst->GetParameterValue(VAR_CLEVEL, c);
	int damage = (a + b + 0x320) * (c / 100);
	CMapRes* mapRes = in_cpFirst->GetMapRes();
	int x = 0;
	int y = 0;
	in_cpSecond->GetParameterValue(VAR_CURXPOS, x);
	in_cpSecond->GetParameterValue(VAR_CURYPOS, y);
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	mapRes->m_sectionMgr.GetNeighborhoodSections(x, y, 2, &sections);
	int count = 0;
	int i = 0;
	while (i < 4)
	{
		std::vector<CCharacter*>* list = sections.section[i];
		if (list != NULL)
		{
			std::vector<CCharacter*>::iterator iter = list->begin();
			while (iter != list->end())
			{
				CCharacter* target = *iter;
				if (target != NULL && target->IsActor() && in_cpFirst != target)
				{
					int tx = 0;
					int ty = 0;
					target->GetParameterValue(VAR_CURXPOS, tx);
					target->GetParameterValue(VAR_CURYPOS, ty);
					if (abs(x - tx) <= 2 && abs(y - ty) <= 2 && target->IsTarget(in_cpFirst, 0))
					{
						COMMAND_QUEUE command;
						++count;
						command.commandID = USE_AUTOSPELL_IN;
						command.executionTime = timeGetTime() + 100 * count;
						command.sender = in_cpFirst->GetAccountID();
						command.par1 = 0x9c2;
						command.par2 = target->GetAccountID();
						command.par3 = 1;
						command.par4 = 0;
						command.par5 = 0;
						command.par6 = 0;
						command.par7 = MSGpar::PutInts(damage, 0x33cf);
						in_cpFirst->InsertCommand(&command);
					}
				}
				++iter;
			}
		}
		++i;
	}
}

// OFFSET: 0x0059E9FB
// FUNCTION: fn_08881
__declspec(noinline) void OnThrow_II_BANANA_BOMB(CActor* in_cpFirst, CActor* in_cpSecond)
{
	int a = 0;
	int b = 0;
	int c = 0;
	in_cpFirst->GetParameterValue(VAR_STR, a);
	in_cpFirst->GetParameterValue(VAR_DEX, b);
	in_cpFirst->GetParameterValue(VAR_CLEVEL, c);
	int d = 0;
	SendDamage(in_cpFirst, in_cpSecond, (b + a + 0x36d) * (c / 100), 0x33d0);
}
// OFFSET: 0x0059F2E8
// FUNCTION: fn_08896
__declspec(noinline) void OnThrow_II_THROW_HP_POTION_SMALL(CActor* in_cpFirst, CActor* in_cpTarget)
{
	int p = 0;
	in_cpFirst->GetParameterValue(VAR_CLEVEL, p);
	in_cpTarget->SetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0x7a120, p * 10 / 3 + 0x1f4, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealHP;
	msg.m_pad0 = 1;
	CCharacterMgr::GetObj()->SendCommand(in_cpTarget->GetAccountID(), &msg);
}
// OFFSET: 0x0059F268
// FUNCTION: fn_08895
__declspec(noinline) void OnThrow_II_THROW_HP_POTION_MIDDLE(CActor* in_cpFirst, CActor* in_cpTarget)
{
	int p = 0;
	in_cpFirst->GetParameterValue(VAR_CLEVEL, p);
	in_cpTarget->SetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0x7a120, p * 10 / 3 + 0x5dc, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealHP;
	msg.m_pad0 = 2;
	CCharacterMgr::GetObj()->SendCommand(in_cpTarget->GetAccountID(), &msg);
}
// OFFSET: 0x0059F1E8
// FUNCTION: fn_08894
__declspec(noinline) void OnThrow_II_THROW_HP_POTION_LARGE(CActor* in_cpFirst, CActor* in_cpTarget)
{
	int p = 0;
	in_cpFirst->GetParameterValue(VAR_CLEVEL, p);
	in_cpTarget->SetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0x7a120, p * 10 / 3 + 0x9c4, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealHP;
	msg.m_pad0 = 5;
	CCharacterMgr::GetObj()->SendCommand(in_cpTarget->GetAccountID(), &msg);
}
// OFFSET: 0x0059F57F
// FUNCTION: fn_08907
__declspec(noinline) void OnThrow_II_THROW_SP_POTION_SMALL(CActor* in_cpFirst, CActor* in_cpTarget)
{
	int p = 0;
	in_cpFirst->GetParameterValue(VAR_CLEVEL, p);
	in_cpTarget->SetEffective(EFST_ENERGY_DRINK_RESERCH, 0x7a120, p / 10 - 5, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealSP;
	msg.m_pad0 = 2;
	CCharacterMgr::GetObj()->SendCommand(in_cpTarget->GetAccountID(), &msg);
}
// OFFSET: 0x0059F505
// FUNCTION: fn_08906
__declspec(noinline) void OnThrow_II_THROW_SP_POTION_MIDDLE(CActor* in_cpFirst, CActor* in_cpTarget)
{
	int p = 0;
	in_cpFirst->GetParameterValue(VAR_CLEVEL, p);
	in_cpTarget->SetEffective(EFST_ENERGY_DRINK_RESERCH, 0x7a120, p / 10, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealSP;
	msg.m_pad0 = 4;
	CCharacterMgr::GetObj()->SendCommand(in_cpTarget->GetAccountID(), &msg);
}
// OFFSET: 0x0059F488
// FUNCTION: fn_08905
__declspec(noinline) void OnThrow_II_THROW_SP_POTION_LARGE(CActor* in_cpFirst, CActor* in_cpTarget)
{
	int p = 0;
	in_cpFirst->GetParameterValue(VAR_CLEVEL, p);
	in_cpTarget->SetEffective(EFST_ENERGY_DRINK_RESERCH, 0x7a120, p / 10 + 5, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealSP;
	msg.m_pad0 = 8;
	CCharacterMgr::GetObj()->SendCommand(in_cpTarget->GetAccountID(), &msg);
}
// OFFSET: 0x0059E089
// FUNCTION: fn_08862
__declspec(noinline) void OnConsume_II_EXTRACT_WHITE_POTION_Z(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_EXTRACT_WHITE_POTION_Z, 0x7a120, 0x14, 0, 0, 0);
	TakeStatus(in_cpPlayer, 5, 1000);
}
// OFFSET: 0x0059E065
// FUNCTION: fn_08861
__declspec(noinline) void OnConsume_II_EXTRACT_SALAMINE_JUICE(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_EXTRACT_SALAMINE_JUICE, 0x7a120, 0xa, 0, 0, 0);
}
// OFFSET: 0x0059E102
// FUNCTION: fn_08863
__declspec(noinline) void OnConsume_II_FULL_SWING_K(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_FULL_SWING_K, 0x7a120, 0x32, 0, 0, 0);
}
// OFFSET: 0x0059DEDE
// FUNCTION: fn_08859
__declspec(noinline) void OnConsume_II_CURE_FREE(CPC* in_cpPlayer)
{
	AddStatus(in_cpPlayer, 0x8, 100);
	AddStatus(in_cpPlayer, 0xc, 100);
	AddStatus(in_cpPlayer, 0x6, 100);
	AddStatus(in_cpPlayer, 0x7, 100);
	in_cpPlayer->ResetEffective(EFST_MASK, 0);
	in_cpPlayer->ResetEffective(EFST_PROPERTYUNDEAD, 0);
	TakeStatus(in_cpPlayer, 5, 500);
}
// OFFSET: 0x0059E393
// FUNCTION: fn_08870
__declspec(noinline) void OnConsume_II_MUSTLE_M(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_MUSTLE_M, 0x7a120, 5, 0, 0, 0);
}
// OFFSET: 0x0059E36F
// FUNCTION: fn_08869
__declspec(noinline) void OnConsume_II_MINOR_BBQ(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_MINOR_BBQ, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059E423
// FUNCTION: fn_08874
__declspec(noinline) void OnConsume_II_SIROMA_ICE_TEA(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_SIROMA_ICE_TEA, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059E041
// FUNCTION: fn_08860
__declspec(noinline) void OnConsume_II_DROCERA_HERB_STEAMED(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_DROCERA_HERB_STEAMED, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059E3B7
// FUNCTION: fn_08871
__declspec(noinline) void OnConsume_II_OVERDONE_FOOD(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_STOMACHACHE, 0xea60, 1, 0, 0, 0);
}
// OFFSET: 0x0059E27C
// FUNCTION: fn_08866
__declspec(noinline) void OnConsume_II_HP_POTION_SMALL(CPC* in_cpPlayer)
{
	int p = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, p);
	int value = p * 10 / 3 + 0x1f4;
	int current = 0;
	if (in_cpPlayer->GetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0))
	{
		current = (int)in_cpPlayer->m_HPAmount;
	}
	in_cpPlayer->SetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0x7a120, value, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealHP;
	msg.m_pad0 = 1;
	if (current != 0)
	{
		msg.m_statusID = current;
	}
	CCharacterMgr::GetObj()->SendCommand(in_cpPlayer->GetAccountID(), &msg);
}
// OFFSET: 0x0059E1D1
// FUNCTION: fn_08865
__declspec(noinline) void OnConsume_II_HP_POTION_MIDDLE(CPC* in_cpPlayer)
{
	int p = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, p);
	int value = p * 10 / 3 + 0x5dc;
	int current = 0;
	if (in_cpPlayer->GetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0))
	{
		current = (int)in_cpPlayer->m_HPAmount;
	}
	in_cpPlayer->SetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0x7a120, value, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealHP;
	msg.m_pad0 = 2;
	if (current != 0)
	{
		msg.m_statusID = current;
	}
	CCharacterMgr::GetObj()->SendCommand(in_cpPlayer->GetAccountID(), &msg);
}
// OFFSET: 0x0059E126
// FUNCTION: fn_08864
__declspec(noinline) void OnConsume_II_HP_POTION_LARGE(CPC* in_cpPlayer)
{
	int p = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, p);
	int value = p * 10 / 3 + 0x9c4;
	int current = 0;
	if (in_cpPlayer->GetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0))
	{
		current = (int)in_cpPlayer->m_HPAmount;
	}
	in_cpPlayer->SetEffective(EFST_PROMOTE_HEALTH_RESERCH, 0x7a120, value, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealHP;
	msg.m_pad0 = 5;
	if (current != 0)
	{
		msg.m_statusID = current;
	}
	CCharacterMgr::GetObj()->SendCommand(in_cpPlayer->GetAccountID(), &msg);
}
// OFFSET: 0x0059E594
// FUNCTION: fn_08877
__declspec(noinline) void OnConsume_II_SP_POTION_SMALL(CPC* in_cpPlayer)
{
	int p = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, p);
	int value = p / 10 - 5;
	int current = 0;
	if (in_cpPlayer->GetEffective(EFST_ENERGY_DRINK_RESERCH, 0))
	{
		current = (int)in_cpPlayer->m_SPAmount;
	}
	in_cpPlayer->SetEffective(EFST_ENERGY_DRINK_RESERCH, 0x7a120, value, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealSP;
	msg.m_pad0 = 2;
	if (current != 0)
	{
		msg.m_statusID = current;
	}
	CCharacterMgr::GetObj()->SendCommand(in_cpPlayer->GetAccountID(), &msg);
}
// OFFSET: 0x0059E4EE
// FUNCTION: fn_08876
__declspec(noinline) void OnConsume_II_SP_POTION_MIDDLE(CPC* in_cpPlayer)
{
	int p = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, p);
	int value = p / 10;
	int current = 0;
	if (in_cpPlayer->GetEffective(EFST_ENERGY_DRINK_RESERCH, 0))
	{
		current = (int)in_cpPlayer->m_SPAmount;
	}
	in_cpPlayer->SetEffective(EFST_ENERGY_DRINK_RESERCH, 0x7a120, value, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealSP;
	msg.m_pad0 = 4;
	if (current != 0)
	{
		msg.m_statusID = current;
	}
	CCharacterMgr::GetObj()->SendCommand(in_cpPlayer->GetAccountID(), &msg);
}
// OFFSET: 0x0059E447
// FUNCTION: fn_08875
__declspec(noinline) void OnConsume_II_SP_POTION_LARGE(CPC* in_cpPlayer)
{
	int p = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, p);
	int value = p / 10 + 5;
	int current = 0;
	if (in_cpPlayer->GetEffective(EFST_ENERGY_DRINK_RESERCH, 0))
	{
		current = (int)in_cpPlayer->m_SPAmount;
	}
	in_cpPlayer->SetEffective(EFST_ENERGY_DRINK_RESERCH, 0x7a120, value, 0, 0, 0);
	CITZMsg msg;
	msg.m_command = SF_HealSP;
	msg.m_pad0 = 8;
	if (current != 0)
	{
		msg.m_statusID = current;
	}
	CCharacterMgr::GetObj()->SendCommand(in_cpPlayer->GetAccountID(), &msg);
}
// OFFSET: 0x0059E63B
// FUNCTION: fn_08878
__declspec(noinline) void OnConsume_II_VITATA_500(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_VITATA_500, 0x7a120, 0x14, 5, 0, 0);
	TakeStatus(in_cpPlayer, 7, 200);
}
// OFFSET: 0x0059DE96
// FUNCTION: fn_08857
__declspec(noinline) void OnConsume_II_BOOST500(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_BOOST500, 0x7a120, 0xa, 0, 0, 0);
}
// OFFSET: 0x0059E34B
// FUNCTION: fn_08868
__declspec(noinline) void OnConsume_II_MANA_PLUS(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_MANA_PLUS, 0x7a120, 0x32, 0, 0, 0);
}
// OFFSET: 0x0059E327
// FUNCTION: fn_08867
__declspec(noinline) void OnConsume_II_LIFE_FORCE_F(CPC* in_cpPlayer)
{
	in_cpPlayer->SetEffective(EFST_LIFE_FORCE_F, 0x7a120, 5, 0, 0, 0);
}
// OFFSET: 0x0059EF57
// FUNCTION: fn_08887
__declspec(noinline) void OnThrow_II_THROW_BOOST500(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_BOOST500, 0x7a120, 0xa, 0, 0, 0);
}
// OFFSET: 0x0059EF7B
// FUNCTION: fn_08888
__declspec(noinline) void OnThrow_II_THROW_COCKTAIL_WARG_BLOOD(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_COCKTAIL_WARG_BLOOD, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059EFA0
// FUNCTION: fn_08889
__declspec(noinline) void OnThrow_II_THROW_CURE_FREE(CActor* in_cpFirst, CActor* in_cpTarget)
{
	AddStatus(in_cpTarget, 0x8, 100);
	AddStatus(in_cpTarget, 0xc, 100);
	AddStatus(in_cpTarget, 0x6, 100);
	AddStatus(in_cpTarget, 0x7, 100);
	in_cpTarget->ResetEffective(EFST_MASK, 0);
	in_cpTarget->ResetEffective(EFST_PROPERTYUNDEAD, 0);
	TakeStatus(in_cpTarget, 5, 500);
}
// OFFSET: 0x0059F103
// FUNCTION: fn_08890
__declspec(noinline) void OnThrow_II_THROW_DROCERA_HERB_STEAMED(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_DROCERA_HERB_STEAMED, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059F127
// FUNCTION: fn_08891
__declspec(noinline) void OnThrow_II_THROW_EXTRACT_SALAMINE_JUICE(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_EXTRACT_SALAMINE_JUICE, 0x7a120, 0xa, 0, 0, 0);
}
// OFFSET: 0x0059F14B
// FUNCTION: fn_08892
__declspec(noinline) void OnThrow_II_THROW_EXTRACT_WHITE_POTION_Z(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_EXTRACT_WHITE_POTION_Z, 0x7a120, 0x14, 0, 0, 0);
	TakeStatus(in_cpTarget, 5, 1000);
}
// OFFSET: 0x0059F1C4
// FUNCTION: fn_08893
__declspec(noinline) void OnThrow_II_THROW_FULL_SWING_K(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_FULL_SWING_K, 0x7a120, 0x32, 0, 0, 0);
}
// OFFSET: 0x0059F368
// FUNCTION: fn_08897
__declspec(noinline) void OnThrow_II_THROW_LIFE_FORCE_F(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_LIFE_FORCE_F, 0x7a120, 5, 0, 0, 0);
}
// OFFSET: 0x0059F38C
// FUNCTION: fn_08898
__declspec(noinline) void OnThrow_II_THROW_MANA_PLUS(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_MANA_PLUS, 0x7a120, 0x32, 0, 0, 0);
}
// OFFSET: 0x0059F3B0
// FUNCTION: fn_08899
__declspec(noinline) void OnThrow_II_THROW_MINOR_BBQ(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_MINOR_BBQ, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059F3D4
// FUNCTION: fn_08900
__declspec(noinline) void OnThrow_II_THROW_MUSTLE_M(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_MUSTLE_M, 0x7a120, 5, 0, 0, 0);
}
// OFFSET: 0x0059F3F8
// FUNCTION: fn_08901
__declspec(noinline) void OnThrow_II_THROW_OVERDONE_FOOD(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_STOMACHACHE, 0xea60, 1, 0, 0, 0);
}
// OFFSET: 0x0059F41C
// FUNCTION: fn_08902
__declspec(noinline) void OnThrow_II_THROW_PUTTI_TAILS_NOODLES(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_PUTTI_TAILS_NOODLES, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059F440
// FUNCTION: fn_08903
__declspec(noinline) void OnThrow_II_THROW_SAVAGE_STEAK(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_SAVAGE_STEAK, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059F464
// FUNCTION: fn_08904
__declspec(noinline) void OnThrow_II_THROW_SIROMA_ICE_TEA(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_SIROMA_ICE_TEA, 0x493e0, 1, 0, 0, 0);
}
// OFFSET: 0x0059F5FC
// FUNCTION: fn_08908
__declspec(noinline) void OnThrow_II_THROW_VITATA_500(CActor* in_cpFirst, CActor* in_cpTarget)
{
	in_cpTarget->SetEffective(EFST_VITATA_500, 0x7a120, 0x14, 5, 0, 0);
	TakeStatus(in_cpTarget, 7, 200);
}
}  // namespace

// OFFSET: 0x0059DC58
// FUNCTION: fn_08853
CGeneticSlingItemMgr::CGeneticSlingItemMgr()
{
	m_bOK = true;
}
// OFFSET: 0x0059E6B5
// FUNCTION: fn_08879
void CGeneticSlingItemMgr::OnThrow(int in_ITID, CActor* in_cpThrower, CActor* in_cpTarget)
{
	switch (in_ITID)
	{
	case 0x33e4:
		OnThrow_II_THROW_SAVAGE_STEAK(in_cpThrower, in_cpTarget);
		break;
	case 0x33e5:
		OnThrow_II_THROW_COCKTAIL_WARG_BLOOD(in_cpThrower, in_cpTarget);
		break;
	case 0x33e6:
		OnThrow_II_THROW_MINOR_BBQ(in_cpThrower, in_cpTarget);
		break;
	case 0x33e7:
		OnThrow_II_THROW_SIROMA_ICE_TEA(in_cpThrower, in_cpTarget);
		break;
	case 0x33e8:
		OnThrow_II_THROW_DROCERA_HERB_STEAMED(in_cpThrower, in_cpTarget);
		break;
	case 0x33e9:
		OnThrow_II_THROW_PUTTI_TAILS_NOODLES(in_cpThrower, in_cpTarget);
		break;
	case 0x33d1:
		OnThrow_II_DARK_LUMP(in_cpThrower, in_cpTarget);
		break;
	case 0x33d2:
		OnThrow_II_DARK_HARD_LUMP(in_cpThrower, in_cpTarget);
		break;
	case 0x33d3:
		OnThrow_II_VERY_HARD_LUMP(in_cpThrower, in_cpTarget);
		break;
	case 0x33ea:
		OnThrow_II_THROW_OVERDONE_FOOD(in_cpThrower, in_cpTarget);
		break;
	case 0x33d4:
		OnThrow_II_MYSTERIOUS_POWDER(in_cpThrower, in_cpTarget);
		break;
	case 0x33cc:
		OnThrow_II_APPLE_BOMB(in_cpThrower, in_cpTarget);
		break;
	case 0x33cd:
		OnThrow_II_YAJI_BOMB(in_cpThrower, in_cpTarget);
		break;
	case 0x33ce:
		OnThrow_II_MELON_BOMB(in_cpThrower, in_cpTarget);
		break;
	case 0x33cf:
		OnThrow_II_PINE_BOMB(in_cpThrower, in_cpTarget);
		break;
	case 0x33d0:
		OnThrow_II_BANANA_BOMB(in_cpThrower, in_cpTarget);
		break;
	case 0x33db:
		OnThrow_II_THROW_HP_POTION_SMALL(in_cpThrower, in_cpTarget);
		break;
	case 0x33dc:
		OnThrow_II_THROW_HP_POTION_MIDDLE(in_cpThrower, in_cpTarget);
		break;
	case 0x33dd:
		OnThrow_II_THROW_HP_POTION_LARGE(in_cpThrower, in_cpTarget);
		break;
	case 0x33de:
		OnThrow_II_THROW_SP_POTION_SMALL(in_cpThrower, in_cpTarget);
		break;
	case 0x33df:
		OnThrow_II_THROW_SP_POTION_MIDDLE(in_cpThrower, in_cpTarget);
		break;
	case 0x33e0:
		OnThrow_II_THROW_SP_POTION_LARGE(in_cpThrower, in_cpTarget);
		break;
	case 0x33e1:
		OnThrow_II_THROW_EXTRACT_WHITE_POTION_Z(in_cpThrower, in_cpTarget);
		break;
	case 0x33e2:
		OnThrow_II_THROW_VITATA_500(in_cpThrower, in_cpTarget);
		break;
	case 0x33e3:
		OnThrow_II_THROW_EXTRACT_SALAMINE_JUICE(in_cpThrower, in_cpTarget);
		break;
	case 0x33d5:
		OnThrow_II_THROW_BOOST500(in_cpThrower, in_cpTarget);
		break;
	case 0x33d6:
		OnThrow_II_THROW_FULL_SWING_K(in_cpThrower, in_cpTarget);
		break;
	case 0x33d7:
		OnThrow_II_THROW_MANA_PLUS(in_cpThrower, in_cpTarget);
		break;
	case 0x33d8:
		OnThrow_II_THROW_CURE_FREE(in_cpThrower, in_cpTarget);
		break;
	case 0x33d9:
		OnThrow_II_THROW_MUSTLE_M(in_cpThrower, in_cpTarget);
		break;
	case 0x33da:
		OnThrow_II_THROW_LIFE_FORCE_F(in_cpThrower, in_cpTarget);
		break;
	}
}

// OFFSET: 0x0059DCE3
// FUNCTION: fn_08856
void CGeneticSlingItemMgr::OnConsume(int in_ITID, CPC* in_cpPlayer)
{
	switch (in_ITID)
	{
	case 0x308d:
		OnConsume_II_SAVAGE_STEAK(in_cpPlayer);
		break;
	case 0x308e:
		OnConsume_II_COCKTAIL_WARG_BLOOD(in_cpPlayer);
		break;
	case 0x308f:
		OnConsume_II_MINOR_BBQ(in_cpPlayer);
		break;
	case 0x3090:
		OnConsume_II_SIROMA_ICE_TEA(in_cpPlayer);
		break;
	case 0x3091:
		OnConsume_II_DROCERA_HERB_STEAMED(in_cpPlayer);
		break;
	case 0x3092:
		OnConsume_II_PUTTI_TAILS_NOODLES(in_cpPlayer);
		break;
	case 0x3093:
		OnConsume_II_OVERDONE_FOOD(in_cpPlayer);
		break;
	case 0x3086:
		OnConsume_II_HP_POTION_SMALL(in_cpPlayer);
		break;
	case 0x3087:
		OnConsume_II_HP_POTION_MIDDLE(in_cpPlayer);
		break;
	case 0x3088:
		OnConsume_II_HP_POTION_LARGE(in_cpPlayer);
		break;
	case 0x3089:
		OnConsume_II_SP_POTION_SMALL(in_cpPlayer);
		break;
	case 0x308a:
		OnConsume_II_SP_POTION_MIDDLE(in_cpPlayer);
		break;
	case 0x308b:
		OnConsume_II_SP_POTION_LARGE(in_cpPlayer);
		break;
	case 0x308c:
		OnConsume_II_EXTRACT_WHITE_POTION_Z(in_cpPlayer);
		break;
	case 0x3094:
		OnConsume_II_VITATA_500(in_cpPlayer);
		break;
	case 0x3095:
		OnConsume_II_EXTRACT_SALAMINE_JUICE(in_cpPlayer);
		break;
	case 0x3081:
		OnConsume_II_BOOST500(in_cpPlayer);
		break;
	case 0x3082:
		OnConsume_II_FULL_SWING_K(in_cpPlayer);
		break;
	case 0x3083:
		OnConsume_II_MANA_PLUS(in_cpPlayer);
		break;
	case 0x30bb:
		OnConsume_II_CURE_FREE(in_cpPlayer);
		break;
	case 0x3084:
		OnConsume_II_MUSTLE_M(in_cpPlayer);
		break;
	case 0x3085:
		OnConsume_II_LIFE_FORCE_F(in_cpPlayer);
		break;
	}
}

// OFFSET: 0x0059DC5E
// FUNCTION: fn_08854
bool CGeneticSlingItemMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
	{
		return false;
	}
	m_cpSelf = new (std::nothrow) CGeneticSlingItemMgr();
	if (m_cpSelf == NULL)
	{
		return false;
	}
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0059DCC8
// FUNCTION: fn_08855
void CGeneticSlingItemMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
