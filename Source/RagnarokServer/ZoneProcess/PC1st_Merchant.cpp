// PC1st_Merchant.obj: the first job Merchant's skills of the player (base build PDB): the cart decoration.
#include "../shared/AegisChanges.h"
#include "../../common/packet.h"
#include "PC.h"
#include "CVarLenPacketPtr.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_MC_CARTDECORATE.h"
#include "MSG_TYPE.h"
#include "ZoneProcessStuff.h"

// the client's cart choice (base build PDB)
struct PACKET_ZC_SELECTCART
{
	short PacketType;
	short PacketLength;
	int Identity;
};

// OFFSET: 0x004A433E
// FUNCTION: fn_04459
CActor::SKILL_RETURN CPC::MC_CARTDECORATE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static CSkillTypeInfo* cpSK_MC_CARTDECORATE = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MC_CARTDECORATE);

	this->ReduceSPByUseSkill(in_Data.spCost);
	std::vector<unsigned char> cartArray =
		static_cast<SK_MC_CARTDECORATE*>(cpSK_MC_CARTDECORATE)->GetSelectCartArray(in_Data.skLevel);
	if (cartArray.empty())
		return SKILL_RETURN_FAIL;

	int identity = SKID_MC_CARTDECORATE + (GetServerRandom(1, 0x7fff) << 16);
	CVarLenPacketPtr<PACKET_ZC_SELECTCART, 30> Packet;
	Packet->PacketType = HEADER_ZC_SELECTCART;
	Packet->Identity = identity;
	Packet.add(&cartArray[0], (int)cartArray.size());
	Packet->PacketLength = (short)Packet.size();
	this->Send(Packet.size(), Packet);

	m_InstantVar(CInstantVar::ZC_SELECTCART_IDENTITY, identity);
	m_InstantVar(CInstantVar::USED_SKILL_LEVEL_MC_CARTDECORATE, in_Data.skLevel);
	return SKILL_RETURN_SUCCESS;
}
