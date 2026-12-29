// CItemRandomOptMgr::OutputEnum_VAR (ASB7 0x6e798f): writes EnumVar.lua, the option numbers for ItemOptProcess.lua. The
// first number is the option's index (1 to 231, the table's order), the second the value its Lua function gets.
#include "CItemRandomOptMgr.h"

#include <map>
#include <stdio.h>
#include <utility>
#include "../../shared/ThreadText.h"

namespace
{
const char g_iroeFile[] =
	"d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\itemrandomoption\\citemrandomoptenum.cpp";

struct lcEnumVar  // 0x20 bytes
{
	int m_Index;
	std::string m_Name;
	int m_Value;
	lcEnumVar(int in_Index, std::string in_Name, int in_Value) : m_Index(in_Index), m_Name(in_Name), m_Value(in_Value) {}
};
}

// OFFSET: 0x006E798F
// FUNCTION: fn_18811
FUNC_RESULT CItemRandomOptMgr::OutputEnum_VAR()
{
	std::map<int, lcEnumVar> table;
	FUNC_RESULT result(false, "unknown", g_iroeFile, 0x15b);
	// OFFSET: 0x006E7834
	// FUNCTION: fn_18810
	auto insert = [&table, &result](int in_Index, std::string in_Name, int in_Value) -> bool
	{
		std::pair<std::map<int, lcEnumVar>::iterator, bool> ret =
			table.insert(std::make_pair(in_Index, lcEnumVar(in_Index, in_Name, in_Value)));
		if (!ret.second)
		{
			// __FUNCTION__ of the lambda in the target
			result = FUNC_RESULT(false, ThreadText("%s\n %s",
				"CItemRandomOptMgr::OutputEnum_VAR::<lambda_411eda18c79042559b769f730775ab20>::operator ()", in_Name.c_str()),
				g_iroeFile, 0x161);
			return false;
		}
		return true;
	};

	if (!insert(1, "VAR_MAXHPAMOUNT", 109))
		return result;
	if (!insert(2, "VAR_MAXSPAMOUNT", 110))
		return result;
	if (!insert(3, "VAR_STRAMOUNT", 103))
		return result;
	if (!insert(4, "VAR_AGIAMOUNT", 104))
		return result;
	if (!insert(5, "VAR_VITAMOUNT", 105))
		return result;
	if (!insert(6, "VAR_INTAMOUNT", 106))
		return result;
	if (!insert(7, "VAR_DEXAMOUNT", 107))
		return result;
	if (!insert(8, "VAR_LUKAMOUNT", 108))
		return result;
	if (!insert(9, "VAR_MAXHPPERCENT", 111))
		return result;
	if (!insert(10, "VAR_MAXSPPERCENT", 112))
		return result;
	if (!insert(11, "VAR_HPACCELERATION", 113))
		return result;
	if (!insert(12, "VAR_SPACCELERATION", 114))
		return result;
	if (!insert(13, "VAR_ATKPERCENT", 207))
		return result;
	if (!insert(14, "VAR_MAGICATKPERCENT", 140))
		return result;
	if (!insert(15, "VAR_PLUSASPD", 54))
		return result;
	if (!insert(16, "VAR_PLUSASPDPERCENT", 167))
		return result;
	if (!insert(17, "VAR_ATTPOWER", 41))
		return result;
	if (!insert(18, "VAR_HITSUCCESSVALUE", 49))
		return result;
	if (!insert(19, "VAR_ATTMPOWER", 200))
		return result;
	if (!insert(20, "VAR_ITEMDEFPOWER", 45))
		return result;
	if (!insert(21, "VAR_MDEFPOWER", 47))
		return result;
	if (!insert(22, "VAR_AVOIDSUCCESSVALUE", 50))
		return result;
	if (!insert(23, "VAR_PLUSAVOIDSUCCESSVALUE", 51))
		return result;
	if (!insert(24, "VAR_CRITICALSUCCESSVALUE", 52))
		return result;
	if (!insert(25, "ATTR_TOLERACE_NOTHING", 0))
		return result;
	if (!insert(26, "ATTR_TOLERACE_WATER", 1))
		return result;
	if (!insert(27, "ATTR_TOLERACE_GROUND", 2))
		return result;
	if (!insert(28, "ATTR_TOLERACE_FIRE", 3))
		return result;
	if (!insert(29, "ATTR_TOLERACE_WIND", 4))
		return result;
	if (!insert(30, "ATTR_TOLERACE_POISON", 5))
		return result;
	if (!insert(31, "ATTR_TOLERACE_SAINT", 6))
		return result;
	if (!insert(32, "ATTR_TOLERACE_DARKNESS", 7))
		return result;
	if (!insert(33, "ATTR_TOLERACE_TELEKINESIS", 8))
		return result;
	if (!insert(34, "ATTR_TOLERACE_UNDEAD", 9))
		return result;
	if (!insert(35, "ATTR_TOLERACE_ALLBUTNOTHING", 11))
		return result;
	if (!insert(36, "DAMAGE_PROPERTY_NOTHING_USER", 0))
		return result;
	if (!insert(37, "DAMAGE_PROPERTY_NOTHING_TARGET", 0))
		return result;
	if (!insert(38, "DAMAGE_PROPERTY_WATER_USER", 1))
		return result;
	if (!insert(39, "DAMAGE_PROPERTY_WATER_TARGET", 1))
		return result;
	if (!insert(40, "DAMAGE_PROPERTY_GROUND_USER", 2))
		return result;
	if (!insert(41, "DAMAGE_PROPERTY_GROUND_TARGET", 2))
		return result;
	if (!insert(42, "DAMAGE_PROPERTY_FIRE_USER", 3))
		return result;
	if (!insert(43, "DAMAGE_PROPERTY_FIRE_TARGET", 3))
		return result;
	if (!insert(44, "DAMAGE_PROPERTY_WIND_USER", 4))
		return result;
	if (!insert(45, "DAMAGE_PROPERTY_WIND_TARGET", 4))
		return result;
	if (!insert(46, "DAMAGE_PROPERTY_POISON_USER", 5))
		return result;
	if (!insert(47, "DAMAGE_PROPERTY_POISON_TARGET", 5))
		return result;
	if (!insert(48, "DAMAGE_PROPERTY_SAINT_USER", 6))
		return result;
	if (!insert(49, "DAMAGE_PROPERTY_SAINT_TARGET", 6))
		return result;
	if (!insert(50, "DAMAGE_PROPERTY_DARKNESS_USER", 7))
		return result;
	if (!insert(51, "DAMAGE_PROPERTY_DARKNESS_TARGET", 7))
		return result;
	if (!insert(52, "DAMAGE_PROPERTY_TELEKINESIS_USER", 8))
		return result;
	if (!insert(53, "DAMAGE_PROPERTY_TELEKINESIS_TARGET", 8))
		return result;
	if (!insert(54, "DAMAGE_PROPERTY_UNDEAD_USER", 9))
		return result;
	if (!insert(55, "DAMAGE_PROPERTY_UNDEAD_TARGET", 9))
		return result;
	if (!insert(56, "MDAMAGE_PROPERTY_NOTHING_USER", 0))
		return result;
	if (!insert(57, "MDAMAGE_PROPERTY_NOTHING_TARGET", 0))
		return result;
	if (!insert(58, "MDAMAGE_PROPERTY_WATER_USER", 1))
		return result;
	if (!insert(59, "MDAMAGE_PROPERTY_WATER_TARGET", 1))
		return result;
	if (!insert(60, "MDAMAGE_PROPERTY_GROUND_USER", 2))
		return result;
	if (!insert(61, "MDAMAGE_PROPERTY_GROUND_TARGET", 2))
		return result;
	if (!insert(62, "MDAMAGE_PROPERTY_FIRE_USER", 3))
		return result;
	if (!insert(63, "MDAMAGE_PROPERTY_FIRE_TARGET", 3))
		return result;
	if (!insert(64, "MDAMAGE_PROPERTY_WIND_USER", 4))
		return result;
	if (!insert(65, "MDAMAGE_PROPERTY_WIND_TARGET", 4))
		return result;
	if (!insert(66, "MDAMAGE_PROPERTY_POISON_USER", 5))
		return result;
	if (!insert(67, "MDAMAGE_PROPERTY_POISON_TARGET", 5))
		return result;
	if (!insert(68, "MDAMAGE_PROPERTY_SAINT_USER", 6))
		return result;
	if (!insert(69, "MDAMAGE_PROPERTY_SAINT_TARGET", 6))
		return result;
	if (!insert(70, "MDAMAGE_PROPERTY_DARKNESS_USER", 7))
		return result;
	if (!insert(71, "MDAMAGE_PROPERTY_DARKNESS_TARGET", 7))
		return result;
	if (!insert(72, "MDAMAGE_PROPERTY_TELEKINESIS_USER", 8))
		return result;
	if (!insert(73, "MDAMAGE_PROPERTY_TELEKINESIS_TARGET", 8))
		return result;
	if (!insert(74, "MDAMAGE_PROPERTY_UNDEAD_USER", 9))
		return result;
	if (!insert(75, "MDAMAGE_PROPERTY_UNDEAD_TARGET", 9))
		return result;
	if (!insert(76, "BODY_ATTR_NOTHING", 0))
		return result;
	if (!insert(77, "BODY_ATTR_WATER", 1))
		return result;
	if (!insert(78, "BODY_ATTR_GROUND", 2))
		return result;
	if (!insert(79, "BODY_ATTR_FIRE", 3))
		return result;
	if (!insert(80, "BODY_ATTR_WIND", 4))
		return result;
	if (!insert(81, "BODY_ATTR_POISON", 5))
		return result;
	if (!insert(82, "BODY_ATTR_SAINT", 6))
		return result;
	if (!insert(83, "BODY_ATTR_DARKNESS", 7))
		return result;
	if (!insert(84, "BODY_ATTR_TELEKINESIS", 8))
		return result;
	if (!insert(85, "BODY_ATTR_UNDEAD", 9))
		return result;
	if (!insert(86, "BODY_ATTR_ALL", 10))
		return result;
	if (!insert(87, "RACE_TOLERACE_NOTHING", 0))
		return result;
	if (!insert(88, "RACE_TOLERACE_UNDEAD", 1))
		return result;
	if (!insert(89, "RACE_TOLERACE_ANIMAL", 2))
		return result;
	if (!insert(90, "RACE_TOLERACE_PLANT", 3))
		return result;
	if (!insert(91, "RACE_TOLERACE_INSECT", 4))
		return result;
	if (!insert(92, "RACE_TOLERACE_FISHS", 5))
		return result;
	if (!insert(93, "RACE_TOLERACE_DEVIL", 6))
		return result;
	if (!insert(94, "RACE_TOLERACE_HUMAN", 7))
		return result;
	if (!insert(95, "RACE_TOLERACE_ANGEL", 8))
		return result;
	if (!insert(96, "RACE_TOLERACE_DRAGON", 9))
		return result;
	if (!insert(97, "RACE_DAMAGE_NOTHING", 0))
		return result;
	if (!insert(98, "RACE_DAMAGE_UNDEAD", 1))
		return result;
	if (!insert(99, "RACE_DAMAGE_ANIMAL", 2))
		return result;
	if (!insert(100, "RACE_DAMAGE_PLANT", 3))
		return result;
	if (!insert(101, "RACE_DAMAGE_INSECT", 4))
		return result;
	if (!insert(102, "RACE_DAMAGE_FISHS", 5))
		return result;
	if (!insert(103, "RACE_DAMAGE_DEVIL", 6))
		return result;
	if (!insert(104, "RACE_DAMAGE_HUMAN", 7))
		return result;
	if (!insert(105, "RACE_DAMAGE_ANGEL", 8))
		return result;
	if (!insert(106, "RACE_DAMAGE_DRAGON", 9))
		return result;
	if (!insert(107, "RACE_MDAMAGE_NOTHING", 0))
		return result;
	if (!insert(108, "RACE_MDAMAGE_UNDEAD", 1))
		return result;
	if (!insert(109, "RACE_MDAMAGE_ANIMAL", 2))
		return result;
	if (!insert(110, "RACE_MDAMAGE_PLANT", 3))
		return result;
	if (!insert(111, "RACE_MDAMAGE_INSECT", 4))
		return result;
	if (!insert(112, "RACE_MDAMAGE_FISHS", 5))
		return result;
	if (!insert(113, "RACE_MDAMAGE_DEVIL", 6))
		return result;
	if (!insert(114, "RACE_MDAMAGE_HUMAN", 7))
		return result;
	if (!insert(115, "RACE_MDAMAGE_ANGEL", 8))
		return result;
	if (!insert(116, "RACE_MDAMAGE_DRAGON", 9))
		return result;
	if (!insert(117, "RACE_CRI_PERCENT_NOTHING", 0))
		return result;
	if (!insert(118, "RACE_CRI_PERCENT_UNDEAD", 1))
		return result;
	if (!insert(119, "RACE_CRI_PERCENT_ANIMAL", 2))
		return result;
	if (!insert(120, "RACE_CRI_PERCENT_PLANT", 3))
		return result;
	if (!insert(121, "RACE_CRI_PERCENT_INSECT", 4))
		return result;
	if (!insert(122, "RACE_CRI_PERCENT_FISHS", 5))
		return result;
	if (!insert(123, "RACE_CRI_PERCENT_DEVIL", 6))
		return result;
	if (!insert(124, "RACE_CRI_PERCENT_HUMAN", 7))
		return result;
	if (!insert(125, "RACE_CRI_PERCENT_ANGEL", 8))
		return result;
	if (!insert(126, "RACE_CRI_PERCENT_DRAGON", 9))
		return result;
	if (!insert(127, "RACE_IGNORE_DEF_PERCENT_NOTHING", 0))
		return result;
	if (!insert(128, "RACE_IGNORE_DEF_PERCENT_UNDEAD", 1))
		return result;
	if (!insert(129, "RACE_IGNORE_DEF_PERCENT_ANIMAL", 2))
		return result;
	if (!insert(130, "RACE_IGNORE_DEF_PERCENT_PLANT", 3))
		return result;
	if (!insert(131, "RACE_IGNORE_DEF_PERCENT_INSECT", 4))
		return result;
	if (!insert(132, "RACE_IGNORE_DEF_PERCENT_FISHS", 5))
		return result;
	if (!insert(133, "RACE_IGNORE_DEF_PERCENT_DEVIL", 6))
		return result;
	if (!insert(134, "RACE_IGNORE_DEF_PERCENT_HUMAN", 7))
		return result;
	if (!insert(135, "RACE_IGNORE_DEF_PERCENT_ANGEL", 8))
		return result;
	if (!insert(136, "RACE_IGNORE_DEF_PERCENT_DRAGON", 9))
		return result;
	if (!insert(137, "RACE_IGNORE_MDEF_PERCENT_NOTHING", 0))
		return result;
	if (!insert(138, "RACE_IGNORE_MDEF_PERCENT_UNDEAD", 1))
		return result;
	if (!insert(139, "RACE_IGNORE_MDEF_PERCENT_ANIMAL", 2))
		return result;
	if (!insert(140, "RACE_IGNORE_MDEF_PERCENT_PLANT", 3))
		return result;
	if (!insert(141, "RACE_IGNORE_MDEF_PERCENT_INSECT", 4))
		return result;
	if (!insert(142, "RACE_IGNORE_MDEF_PERCENT_FISHS", 5))
		return result;
	if (!insert(143, "RACE_IGNORE_MDEF_PERCENT_DEVIL", 6))
		return result;
	if (!insert(144, "RACE_IGNORE_MDEF_PERCENT_HUMAN", 7))
		return result;
	if (!insert(145, "RACE_IGNORE_MDEF_PERCENT_ANGEL", 8))
		return result;
	if (!insert(146, "RACE_IGNORE_MDEF_PERCENT_DRAGON", 9))
		return result;
	if (!insert(147, "CLASS_DAMAGE_NORMAL_TARGET", 0))
		return result;
	if (!insert(148, "CLASS_DAMAGE_BOSS_TARGET", 1))
		return result;
	if (!insert(149, "CLASS_DAMAGE_NORMAL_USER", 0))
		return result;
	if (!insert(150, "CLASS_DAMAGE_BOSS_USER", 1))
		return result;
	if (!insert(151, "CLASS_MDAMAGE_NORMAL", 0))
		return result;
	if (!insert(152, "CLASS_MDAMAGE_BOSS", 1))
		return result;
	if (!insert(153, "CLASS_IGNORE_DEF_PERCENT_NORMAL", 0))
		return result;
	if (!insert(154, "CLASS_IGNORE_DEF_PERCENT_BOSS", 1))
		return result;
	if (!insert(155, "CLASS_IGNORE_MDEF_PERCENT_NORMAL", 0))
		return result;
	if (!insert(156, "CLASS_IGNORE_MDEF_PERCENT_BOSS", 1))
		return result;
	if (!insert(157, "DAMAGE_SIZE_SMALL_TARGET", 0))
		return result;
	if (!insert(158, "DAMAGE_SIZE_MIDIUM_TARGET", 1))
		return result;
	if (!insert(159, "DAMAGE_SIZE_LARGE_TARGET", 2))
		return result;
	if (!insert(160, "DAMAGE_SIZE_SMALL_USER", 0))
		return result;
	if (!insert(161, "DAMAGE_SIZE_MIDIUM_USER", 1))
		return result;
	if (!insert(162, "DAMAGE_SIZE_LARGE_USER", 2))
		return result;
	if (!insert(163, "DAMAGE_SIZE_PERFECT", 1))
		return result;
	if (!insert(164, "DAMAGE_CRI_TARGET", 1))
		return result;
	if (!insert(165, "DAMAGE_CRI_USER", 0))
		return result;
	if (!insert(166, "RANGE_ATTACK_DAMAGE_TARGET", 1))
		return result;
	if (!insert(167, "RANGE_ATTACK_DAMAGE_USER", 0))
		return result;
	if (!insert(168, "HEAL_VALUE", 0))
		return result;
	if (!insert(169, "HEAL_MODIFY_PERCENT", 0))
		return result;
	if (!insert(170, "DEC_SPELL_CAST_TIME", 0))
		return result;
	if (!insert(171, "DEC_SPELL_DELAY_TIME", 0))
		return result;
	if (!insert(172, "DEC_SP_CONSUMPTION", 0))
		return result;
	if (!insert(173, "HP_DRAIN", 0))
		return result;
	if (!insert(174, "SP_DRAIN", 0))
		return result;
	if (!insert(175, "WEAPON_ATTR_NOTHING", 0))
		return result;
	if (!insert(176, "WEAPON_ATTR_WATER", 1))
		return result;
	if (!insert(177, "WEAPON_ATTR_GROUND", 2))
		return result;
	if (!insert(178, "WEAPON_ATTR_FIRE", 3))
		return result;
	if (!insert(179, "WEAPON_ATTR_WIND", 4))
		return result;
	if (!insert(180, "WEAPON_ATTR_POISON", 5))
		return result;
	if (!insert(181, "WEAPON_ATTR_SAINT", 6))
		return result;
	if (!insert(182, "WEAPON_ATTR_DARKNESS", 7))
		return result;
	if (!insert(183, "WEAPON_ATTR_TELEKINESIS", 8))
		return result;
	if (!insert(184, "WEAPON_ATTR_UNDEAD", 9))
		return result;
	if (!insert(185, "WEAPON_INDESTRUCTIBLE", 0))
		return result;
	if (!insert(186, "BODY_INDESTRUCTIBLE", 0))
		return result;
	if (!insert(187, "MDAMAGE_SIZE_SMALL_TARGET", 0))
		return result;
	if (!insert(188, "MDAMAGE_SIZE_MIDIUM_TARGET", 1))
		return result;
	if (!insert(189, "MDAMAGE_SIZE_LARGE_TARGET", 2))
		return result;
	if (!insert(190, "MDAMAGE_SIZE_SMALL_USER", 0))
		return result;
	if (!insert(191, "MDAMAGE_SIZE_MIDIUM_USER", 1))
		return result;
	if (!insert(192, "MDAMAGE_SIZE_LARGE_USER", 2))
		return result;
	if (!insert(193, "ATTR_TOLERACE_ALL", 10))
		return result;
	if (!insert(194, "RACE_WEAPON_TOLERACE_NOTHING", 0))
		return result;
	if (!insert(195, "RACE_WEAPON_TOLERACE_UNDEAD", 1))
		return result;
	if (!insert(196, "RACE_WEAPON_TOLERACE_ANIMAL", 2))
		return result;
	if (!insert(197, "RACE_WEAPON_TOLERACE_PLANT", 3))
		return result;
	if (!insert(198, "RACE_WEAPON_TOLERACE_INSECT", 4))
		return result;
	if (!insert(199, "RACE_WEAPON_TOLERACE_FISHS", 5))
		return result;
	if (!insert(200, "RACE_WEAPON_TOLERACE_DEVIL", 6))
		return result;
	if (!insert(201, "RACE_WEAPON_TOLERACE_HUMAN", 7))
		return result;
	if (!insert(202, "RACE_WEAPON_TOLERACE_ANGEL", 8))
		return result;
	if (!insert(203, "RACE_WEAPON_TOLERACE_DRAGON", 9))
		return result;
	if (!insert(204, "RANGE_WEAPON_ATTACK_DAMAGE_TARGET", 1))
		return result;
	if (!insert(205, "RANGE_WEAPON_ATTACK_DAMAGE_USER", 0))
		return result;
	if (!insert(206, "RACE_TOLERACE_PLAYER_HUMAN", 10))
		return result;
	if (!insert(207, "RACE_TOLERACE_PLAYER_DORAM", 11))
		return result;
	if (!insert(208, "RACE_DAMAGE_PLAYER_HUMAN", 10))
		return result;
	if (!insert(209, "RACE_DAMAGE_PLAYER_DORAM", 11))
		return result;
	if (!insert(210, "RACE_MDAMAGE_PLAYER_HUMAN", 10))
		return result;
	if (!insert(211, "RACE_MDAMAGE_PLAYER_DORAM", 11))
		return result;
	if (!insert(212, "RACE_CRI_PERCENT_PLAYER_HUMAN", 10))
		return result;
	if (!insert(213, "RACE_CRI_PERCENT_PLAYER_DORAM", 11))
		return result;
	if (!insert(214, "RACE_IGNORE_DEF_PERCENT_PLAYER_HUMAN", 10))
		return result;
	if (!insert(215, "RACE_IGNORE_DEF_PERCENT_PLAYER_DORAM", 11))
		return result;
	if (!insert(216, "RACE_IGNORE_MDEF_PERCENT_PLAYER_HUMAN", 10))
		return result;
	if (!insert(217, "RACE_IGNORE_MDEF_PERCENT_PLAYER_DORAM", 11))
		return result;
	if (!insert(218, "REFLECT_DAMAGE_PERCENT", 0))
		return result;
	if (!insert(219, "MELEE_ATTACK_DAMAGE_TARGET", 1))
		return result;
	if (!insert(220, "MELEE_ATTACK_DAMAGE_USER", 0))
		return result;
	if (!insert(221, "ADDSKILLMDAMAGE_NOTHING", 0))
		return result;
	if (!insert(222, "ADDSKILLMDAMAGE_WATER", 1))
		return result;
	if (!insert(223, "ADDSKILLMDAMAGE_GROUND", 2))
		return result;
	if (!insert(224, "ADDSKILLMDAMAGE_FIRE", 3))
		return result;
	if (!insert(225, "ADDSKILLMDAMAGE_WIND", 4))
		return result;
	if (!insert(226, "ADDSKILLMDAMAGE_POISON", 5))
		return result;
	if (!insert(227, "ADDSKILLMDAMAGE_SAINT", 6))
		return result;
	if (!insert(228, "ADDSKILLMDAMAGE_DARKNESS", 7))
		return result;
	if (!insert(229, "ADDSKILLMDAMAGE_TELEKINESIS", 8))
		return result;
	if (!insert(230, "ADDSKILLMDAMAGE_UNDEAD", 9))
		return result;
	if (!insert(231, "EnumVAR_LAST", 0))
		return result;

	if (table.size() != 231)
		return FUNC_RESULT(false, "total size fail", g_iroeFile, 0x29e);

	{  // its own block: the file's variables share the stack with the texts above
	FILE* fp = NULL;
	if (fopen_s(&fp, "EnumVar.lua", "wt") != 0 || fp == NULL)
		return FUNC_RESULT(false, "file open error", g_iroeFile, 0x2a5);
	fprintf_s(fp, "EnumVAR = {\n");
	for (std::map<int, lcEnumVar>::const_iterator iter = table.begin(); iter != table.end(); ++iter)
		fprintf_s(fp, "\t%s\t\t= { %d, %d }, \n", iter->second.m_Name.c_str(), iter->second.m_Index, iter->second.m_Value);
	fprintf_s(fp, "};\n");
	if (fp != NULL)
		fclose(fp);
	}
	return FUNC_RESULT(true, "good", g_iroeFile, 0x2b2);
}
