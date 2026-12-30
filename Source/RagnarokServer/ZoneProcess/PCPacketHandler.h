// CPCPacketHandler (PCPacketHandler.cpp, base build PDB): a player's packet handler, 0xa0 bytes, embedded in CPC at
// +0x1308 (CPC::m_packetHandler). Every function of the base build's unit, with its PDB signature and access.
#pragma once
#include "AegisBuilds.h"
#include "../NetLib/PacketHandler.h"
#include "CCSAuth.h"
#include "PetEvolution/CPetEvolutionMgr.h"
#include <vector>
struct PETEVOLUTION_ITEM  // one material: the item's place in the body
{
	int index;
	int count;
	PETEVOLUTION_ITEM(const int in_Index, const int in_Count) : index(in_Index), count(in_Count) {}
	// INLINED
	PETEVOLUTION_ITEM& operator=(const PETEVOLUTION_ITEM& in_Other)
	{
		index = in_Other.index;
		count = in_Other.count;
		return *this;
	}
};
struct PACKET_CZ_REQUEST_MOVE;

class CPC;
class CPCItemInventoryMgr;
struct PACKET_CZ_CHOPOKGI;
struct PACKET_CZ_CONFIG;
struct PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE;
struct PACKET_CZ_CONTACTNPC;
struct PACKET_CZ_EQUIPWIN_MICROSCOPE;
struct PACKET_CZ_GM_FULLSTRIP;
struct PACKET_CZ_GROUPINFO_CHANGE_V2;
struct PACKET_CZ_MACRO_ITEM_PICKUP;
struct PACKET_CZ_MACRO_REQUEST_ACT;
struct PACKET_CZ_MACRO_REQUEST_MOVE;
struct PACKET_CZ_MACRO_START;
struct PACKET_CZ_MACRO_USE_SKILL;
struct PACKET_CZ_MACRO_USE_SKILL_TOGROUND;
struct PACKET_CZ_MEMORIALDUNGEON_COMMAND;
struct PACKET_CZ_MER_COMMAND;
struct PACKET_CZ_PARTY_JOIN_REQ;
struct PACKET_CZ_PC_SELL_ITEMLIST;
struct PACKET_CZ_REMOVE_AID;
struct PACKET_CZ_REQUEST_ACTNPC;
struct PACKET_CZ_REQUEST_MOVE;
struct PACKET_CZ_REQ_CHANGECART;
struct PACKET_CZ_REQ_LEAVE_GROUP;
struct PACKET_CZ_SELECTCART;
struct PACKET_CZ_SE_CASHSHOP_OPEN;
struct PACKET_CZ_SKILL_SELECT_RESPONSE;
struct PACKET_CZ_STATUS_CHANGE;
struct PACKET_CZ_REQUEST_CHAT;

class CPCPacketHandler : public CPacketHandler
{
public:
	// --- pkt37 additions ---
	friend struct AegisPkt37Friend;
	// --- end pkt37 additions ---
	// --- pc62 additions ---
	friend class CPC;  // CPC::OperSkillToSelf22_2 (BD_ENCORE) calls the private OnUseSkill, as the base does
	CPCPacketHandler();
	virtual ~CPCPacketHandler();
	virtual void OnRecvOverflow(int);
	virtual void OnRecv(int);
	virtual void OnClose();
	virtual int OnProcess();
	void SetMyOwner(CPC*);
	virtual void AddSendBytes(int);
	void Init();
	void OnBroadCast(int);
	void OnMove(PACKET_CZ_REQUEST_MOVE*);
	int StartPath(const unsigned char* const, unsigned long);
	void LockOnAttack();
	void RequestSit();
	void CounterAttack(unsigned long);
private:
	int OnReadPacket();
	int DispatchPacket(short, int);
	void OnEnter(unsigned long, unsigned long, int, unsigned long, unsigned char);
	void OnChat(const PACKET_CZ_REQUEST_CHAT*);
	void OnCZ_REQUEST_MOVE(const unsigned char* const);
	void OnRequestTime(unsigned long);
	void OnActorInit();
	void OnCZ_CONTACTNPC(const PACKET_CZ_CONTACTNPC&);
	void OnReqName(unsigned long);
	void OnWhisper(const char* in_pPacket);
	void OnChangeDir(short, unsigned char);
	void OnDisconnectCharacter();
	void OnDisconnectAllCharacter();
	void OnReqAct1(int, char*);
	void OnReqAct2(unsigned long, unsigned char, bool);
	void OnMakeGroup();
	void OnReqJoinGroup();
	void OnJoinGroup();
	void OnClanChat(int len);  // HEADER_CZ_CLAN_CHAT; name ours
	void OnCZ_REQ_JOIN_GUILD2(const struct PACKET_CZ_REQ_JOIN_GUILD2& in_packet);
	void OnReqExpelGroupMember();
	void OnReqNameByGID(unsigned long);
	void OnCZ_ITEM_PICKUP(unsigned long);
	void OnThrowItem(unsigned short, short);
	void OnUseItem(int);
	void OnUseItem2(unsigned short, unsigned long);
	void OnWearEquip();
	void OnTakeOffEquip();
	void OnPurchaseItem(int);
	void OnItemExplanationByName();
	void OnChooseMenu(const struct PACKET_CZ_CHOOSE_MENU& in_Packet);
	void OnReqNextScript(const struct PACKET_CZ_REQ_NEXT_SCRIPT& in_Packet);
	void OnRestart(int);
	void OnRestart_QUIT_RESTART();
	void OnRestart_QUIT_EXIT();
	bool OnRestart_QUIT_EXIT_Part1();
public:
	void OnRestart_QUIT_EXIT_Part2();
private:
	void OnStatusChange(const PACKET_CZ_STATUS_CHANGE&);
	void OnReqEmotion();
	void OnReqUserCount();
	void OnSelectDealType();
	void OnSettingWhisperPC();
	void OnSettingWhisperState();
	void OnReqWhisperList();
	void OnCreateChatRoom(int);
	void OnReqEnterRoom();
	void OnChangeChatRoom(int);
	void OnReqChangeRole();
	void OnReqExpelMember();
	void OnExitRoom();
	void OnReqExchangeItem();
	void OnAckReqExchangeItem();
	void OnExecExchangeItem();
	void OnAddExchangeItem();
	void OnConcludeExchangeItem();
	void OnCancelExchangeItem();
	void OnCancelLockOn();
	void OnMoveItemFromBodyToStore(short, int);
	void OnMoveItemFromStoreToBody(short, int);
	void OnMoveItemFromBodyToCart();
	void OnMoveItemFromCartToBody();
	void OnMoveItemFromStoreToCart();
	void OnMoveItemFromCartToStore();
	void OnCloseStore();
	void OnChatParty(const char* in_pPacket);  // the packet read by the dispatcher
	void OnUpgradeSkillLevel();
	void OnUseSkill(unsigned short, short, unsigned long);
	void OnUseGuildSkill(unsigned short, short, unsigned long);
	void OnUseSkill_Merce(unsigned short, short, unsigned long);
	void OnSelectWarpPoint();
	void OnRememberWarpPoint();
	void OnCartOff();
	void OnReqCloseMCStore();
	void OnReqOpenMCStore(int);
	void OnReqOpenMCStore2(int);
	void PurchaseItemFromMCStore(int);
	void PurchaseItemFromMCStore2(int);
	void OnReqItemListFromMCStore();
	void OnPKModeChange();
	void OnItemCreate();
	static void EvolvePet(CPC* in_pPC, const int in_EvolutionPetEgg, const std::vector<PETEVOLUTION_ITEM> in_List);
	static bool GM_Commands(CPC* in_pc, const char* in_pCmd);
	static bool GM_BossCommands(CPC* in_pc, const char* in_pCmd);
	bool GM_Reserved(const char* in_pCmd);
	static bool GM_Pet(CPC* in_pc, const char* in_pCmd);  // our placing: a CPC friend, for the private pet functions
	void ItemCreate(const std::string in_itemName);  // ASB6 0x4c55d3, for CZ_ITEM_CREATE and its 100 character form 0x9ce
	void OnReqEntryQueueApply(const struct PACKET_CZ_REQ_ENTRY_QUEUE_APPLY& in_packet);  // PCPacketHandlerEntryQueueAsb6.inc
	void OnReqEntryQueueCancel(const struct PACKET_CZ_ENTRY_QUEUE& in_packet);
	void OnReplyEntryQueueAdmission(const struct PACKET_CZ_REPLY_ENTRY_QUEUE_ADMISSION& in_packet);
	void OnReplyLobbyAdmission(const struct PACKET_CZ_REPLY_LOBBY_ADMISSION& in_packet);
	void OnReqEntryQueueRanking(const struct PACKET_CZ_ENTRY_QUEUE& in_packet);
	void OnAdminMapMove();
	void OnInputEditDlg();
	void OnCloseDialog();
	void OnReqItemIdentify();
	void OnReqItemCompositionList();
	void OnReqItemComposition();
	void OnReqDisconnect();
	void OnSelectAutoSpell(const struct PACKET_CZ_SELECTAUTOSPELL& in_Packet);
	void OnReqGuildMenuInterface();
	void OnReqGuildMenu();
	void OnReqGuildEmblemImg(int);
	void OnRegisterGuildEmblemImg(int);
	void OnReqChangeMemberPos(int);
	void OnReqOpenMemberInfo(int);
	void OnReqLeaveGuild();
	void OnReqBanGuild();
	void OnReqDisorganizeGuild();
	void OnReqChangeGuildPositionInfo(int);
	void OnReqHostileGuild();
	void SendAckReqAllyGuild(unsigned long, unsigned char);
	void SendAckReqHostileGuild(unsigned long, unsigned char);
	void OnReqAllyGuild();
	void OnAllyGuild();
	void OnGuildNotice();
	void OnGuildChat(const char* in_pPacket);
	void OnReqMakeGuild();
	void OnReqJoinGuild();
	void OnJoinGuild();
	void OnReqDeleteRelatedGuild();
	void OnResetParameter();
	void OnChangeMapType();
	void OnLocalBroadCast(int);
	void OnShift();
	void OnChangeEffectState();
public:
	void ResetReqGuildTime();
private:
	void OnGuildZeny(int);
	void OnReqMakingItem();
	void OnReqUSE_SKILL_TOGROUND_WITHTALKBOX(short, unsigned short, short, short, const char* const);
	void OnGiveMannerPoint();
	void OnGiveMannerPointByName();
	void OnTryCaptureMonster();
	void OnCommandPet();
	void OnRenamePet();
	void OnRenameHomun();
	void OnSelectPetEgg();
	void OnPetEggInfo();
	void OnPetAct();
	void OnMakingItem();
	void OnCZ_REMOVE_AID(const PACKET_CZ_REMOVE_AID&);
	void OnRecall();
	void OnRecallGID();
	void OnReqEncryption();
	void OnInputEditDlgStr(const char* in_pPacket);
	void OnAddFriend();
	void OnDeleteFriend();
	void OnAckReqAddFriends();
	void OnReqStatus();
	void OnReqMakerRanking(short, int);
	void OnReqKSY();
	void OnLessEffect();
	void OnAckGameGuard();
	void OnRequestMoveToOwner();
	void OnRequestMoveNpc();
	void OnRequestActNpc();
	void OnCommandMercenary();
	void OnAckStorePassword();
	void OnMailGetList(int);
	void OnMailOpen(int);
	void OnMailDelete(int);
	void OnMailGetItem(int);
	void OnMailResetItem(int);
	void OnMailAddItem(int);
	void OnMailSend(int);
	void OnMailReturn(int);
	void OnAuctionCreate(int);
	void OnAuctionAddItem(int);
	void OnAuctionAdd(int);
	void OnAuctionAddCancel(int);
	void OnAuctionBuy(int);
	void OnAuctionItemSearch(int);
	void OnAuctionReqMyInfo(int);
	void OnAuctionMySellStop(int);
	void OnHuntingList();
	void OnPCBuyCashPointItem(int);
	void OnPCBuyCashPointItemSimpleShop();
	void OnStandingResurrection();
	void OnReqOpenBuyingStore(int);
	void OnReqClickToBuyingStore(int);
	void OnReqTradeBuyingStore(int);
	void OnReqCloseBuyingStore(int);
	void OnSearchStoreInfo(int);
	void OnSearchStoreInfoNexPage(int);
	void OnCloseSearchStoreInfo(int);
	void OnSSIListItemClick(int);
	void OnCashPassword();
	void OnShortcutKey_Change();
	void OnActiveQuest();
	void OnBattleFieldChat(int);
	void OnProgress();
	void OnCzOpenSimpleCashShopItemList();
	void OnCZOnCloseWindow(int);
	void OnCZClientVersion(int);
	void OnCZCloseSimpleCashShop(int);
	void OnCZSimpleCashBtnShow(int);
	void OnCZRecall_SSO();
	void OnCZ_SE_CASHSHOP_OPEN(const PACKET_CZ_SE_CASHSHOP_OPEN&);
	void OnCZ_REQ_SCHEDULER_CASHITEM(const short& in_Packet);
	void OnCZ_BARGAIN_SALE_ITEM_INFO(int in_Length, const char* in_pPacket);  // 0x515732
	void OnCZ_BARGAIN_SALE_APPLY(const struct PACKET_CZ_REQ_APPLY_BARGAIN_SALE_ITEM& in_packet);  // 0x4cdda0
	void OnCZ_BARGAIN_SALE_REMOVE(const struct PACKET_CZ_REQ_REMOVE_BARGAIN_SALE_ITEM& in_packet);  // 0x4cdf3a
	void OnCZReqSeCashTabCode();
	void OnCZSePcBuyCashItemList(int);
	void OnCZSeCashShopClose();
	bool CheckRequestNpcTime();
	bool SendMsgItemScriptEvent(int, unsigned long, int, int, int);
	bool CheckMap(unsigned long, unsigned long);
	bool CheckSameMap(unsigned long, unsigned long);
public:
	void NotifyBattleFieldPoint();
private:
	void OnChangeGroupMaster();
	void OnReassemblyPacketAnswer(const int in_PacketID);  // 0x522c9f
	void OnCZ_USE_SKILL(int, int, unsigned long, int);  // the last is 0 and is never read (0x518528)
	void BroadcastNewPosition(int, int);
	void OnMercenary_Command(const PACKET_CZ_MER_COMMAND*);
	void OnMercenary_RequestActNpc(const PACKET_CZ_REQUEST_ACTNPC*);
	void OnMercenary_UseSkill(unsigned short, short, unsigned long);
	void OnCZ_USE_SKILL_TOGROUND(int in_SKID, int in_Level, int in_xPos, int in_yPos, char in_Dir = 0);
	void OnMercenary_UseSkill_ToGround(int, int, int, int);
	void OnUseSkillToGround_Homun(int, int, int, int);
	void OnUseSkillToGround(int in_SKID, int in_Level, int in_xPos, int in_yPos, char in_Dir = 0);
	void OnCZ_PARTY_JOIN_REQ(const PACKET_CZ_PARTY_JOIN_REQ&);
	void OnCZ_MEMORIALDUNGEON_COMMAND(const PACKET_CZ_MEMORIALDUNGEON_COMMAND&);
	void OnCZ_EQUIPWIN_MICROSCOPE(const PACKET_CZ_EQUIPWIN_MICROSCOPE&);
	void OnCZ_CONFIG(const PACKET_CZ_CONFIG&);
	void OnCZ_MOVE_ITEM_FROM_GUILDSTORE_TO_CART(const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE& in_packet);
	void OnCZ_PET_EVOLUTION(const char* in_buf, int in_len);
	void OnCZ_REQ_LEAVE_GROUP(const PACKET_CZ_REQ_LEAVE_GROUP&);
	void OnCZ_SKILL_SELECT_RESPONSE(const PACKET_CZ_SKILL_SELECT_RESPONSE&);
	void OnCZ_ITEMLISTWIN_RES(const unsigned char*, int);
	void OnCZ_GM_FULLSTRIP(const PACKET_CZ_GM_FULLSTRIP&);
	void OnCZ_MACRO_USE_SKILL(const PACKET_CZ_MACRO_USE_SKILL&);
	void OnCZ_MACRO_USE_SKILL_TOGROUND(PACKET_CZ_MACRO_USE_SKILL_TOGROUND);
	void OnCZ_MACRO_REQUEST_MOVE(const PACKET_CZ_MACRO_REQUEST_MOVE&);
	void OnCZ_MACRO_ITEM_PICKUP(PACKET_CZ_MACRO_ITEM_PICKUP);
	void OnCZ_MACRO_REQUEST_ACT(const PACKET_CZ_MACRO_REQUEST_ACT&);
	void OnCZ_MACRO_START(const PACKET_CZ_MACRO_START&);
	void OnCZ_PC_SELL_ITEMLIST(const PACKET_CZ_PC_SELL_ITEMLIST* const);
	void OnCZ_GROUPINFO_CHANGE_V2(const PACKET_CZ_GROUPINFO_CHANGE_V2&);
	void OnMarketPurchase(const char* in_pPacket, int in_length);  // ASB7 0x522d3e, name ours
	void OnMarketClose();  // ASB7 0x522d21, name ours
	void OnCloseTrader();  // ASB7 0x513696, name ours
	void OnCallDynamicNpc(const struct PACKET_CALL_DYNAMICNPC& in_packet);  // ASB7 0x5136c8, name ours
	void OnCZ_CHOPOKGI(const PACKET_CZ_CHOPOKGI&);
	void OnCZ_SELECTCART(const PACKET_CZ_SELECTCART&);
	void OnCZ_REQ_CHANGECART(const PACKET_CZ_REQ_CHANGECART&);
	void OnCZ_REQ_MERGE_ITEM(int, const char*);
	void OnCZ_CANCEL_MERGE_ITEM();
	void OnCZ_GPK_AUTH(const char* in_pPacket);
	void OnCZ_GPK_DYNCODE_RELOAD(const short& in_packet);
	void OnCZ_INVENTORY_TAB(const struct PACKET_CZ_INVENTORY_TAB& in_packet);
	void OnCZ_REQ_CLOSE_BANKING(const struct PACKET_CZ_REQ_BANKING_AID& in_packet);
	void OnCZ_CLOSE_GUILDSTORE(const short& in_packet);
	void OnCZ_REQ_RANKING(const struct PACKET_CZ_REQ_RANKING& in_packet);
	void OnCZ_MOVE_ITEM_FROM_BODY_TO_GUILDSTORE(const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE& in_packet);
	void OnCZ_MOVE_ITEM_FROM_CART_TO_GUILDSTORE(const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE& in_packet);
	void OnCZ_MOVE_ITEM_FROM_GUILDSTORE_TO_BODY(const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE& in_packet);
	void OnReqOneClickItemIdentify();
	// PCPacketHandlerAsb7.inc, names ours
	bool DispatchPacketAsb7(short in_Header, int in_Length);
	void OnCheckAttendance();
	void OnOpenUI(const struct PACKET_CZ_OPEN_UI& in_Packet);
	void OnCaptchaRegister(const struct PACKET_CZ_CAPTCHA_REGISTER& in_Packet);
	void OnCaptchaUpload(const struct PACKET_CZ_CAPTCHA_UPLOAD* in_pPacket, int in_Length);
	void OnCaptchaPreview(const struct PACKET_CZ_CAPTCHA_PREVIEW& in_Packet);
	void OnPlayerAIDInRange(const struct PACKET_CZ_PLAYER_AID_IN_RANGE& in_Packet);
	void OnDismissAssistantGM(const struct PACKET_CZ_DISMISS_ASSISTANT_GM& in_Packet);
	void OnOpenAssistantVending(char* in_pPacket, int in_Length);
	void OnOpenAssistantBuying(char* in_pPacket, int in_Length);
	// PCPacketHandlerRodexAsb7.inc, names ours
	bool DispatchPacketRodex(short in_Header, int in_Length);
	bool CheckRodexValid(const int in_line);
	void OnRodexClose();
	void OnRodexRead(const struct PACKET_CZ_RODEX_MAIL& in_Packet);
	void OnRodexDelete(const struct PACKET_CZ_RODEX_MAIL& in_Packet);
	void OnRodexCancelWrite(const short& in_Packet);
	void OnRodexCheckReceiver(struct PACKET_CZ_RODEX_NAME& io_Packet);
	void OnRodexOpen(const struct PACKET_CZ_RODEX_LIST& in_Packet);
	void OnRodexRequestList(const struct PACKET_CZ_RODEX_LIST& in_Packet);
	void OnRodexAddItem(const struct PACKET_CZ_RODEX_ITEM& in_Packet);
	void OnRodexRemoveItem(const struct PACKET_CZ_RODEX_ITEM& in_Packet);
	void OnRodexOpenWrite(const struct PACKET_CZ_RODEX_NAME& in_Packet);
	void OnRodexGetZeny(const struct PACKET_CZ_RODEX_TAKE& in_Packet);
	void OnRodexGetItem(const struct PACKET_CZ_RODEX_TAKE& in_Packet);
	void OnRodexSend(struct PACKET_CZ_RODEX_SEND& io_Packet, const int in_Length);
	// PCPacketHandlerAchievementAsb7.inc, names ours
	bool DispatchPacketAchievement(short in_Header, int in_Length);
	void OnAchievementReward(const struct PACKET_CZ_ACHIEVEMENT& in_Packet);
	void OnChangeTitle(const struct PACKET_CZ_ACHIEVEMENT& in_Packet);
	// PCPacketHandlerBankingAsb7.inc, names ours
	bool DispatchPacketBanking(short in_Header, int in_Length);
	void OnBankingDeposit(const struct PACKET_CZ_REQ_BANKING& in_Packet);
	void OnBankingWithdraw(const struct PACKET_CZ_REQ_BANKING& in_Packet);
	void OnBankingCheck(const struct PACKET_CZ_REQ_BANKING_AID& in_Packet);
	// PCPacketHandlerMiscAsb7.inc, names ours
	bool DispatchPacketMisc(short in_Header, int in_Length);
	void OnCZRemoveAID_SSO();
	static bool IsFamilyGroup(CPC* in_cpPC);
	void OnPacket9B6(const char* in_pPacket);
	void OnPacketAEE(const char* in_pPacket);
	void OnTakeOffCosplay();
	void OnShortcutKeyRotate(const char* in_pPacket);
	void OnSwapAllEquip();
	void OnGuildEmblemVersion();
	void OnItemCreateText(const char* in_pPacket);
	void OnCZ_ITEM_CREATE_EX(const struct PACKET_CZ_ITEM_CREATE_EX& in_packet);
	void OnPartyBookingSearch(const char* in_pPacket);
	void OnCZ_PARTY_CONFIG(const char* in_pPacket);
	void OnCZ_PARTY_JOIN_REQ_ACK(const char* in_pPacket);
	void OnCloseExtendBodyItemSize(const short& in_Packet);
	struct SWAP_EQUIP_ADD_PACKET  // 0xa97
	{
		short PacketType;
		unsigned short index;
		int location;
	};
	void OnSwapEquipAdd(const SWAP_EQUIP_ADD_PACKET& in_Packet);  // 0x514eeb
	void OnStyleChange_0xa46(const struct PACKET_CZ_REQ_STYLE_CHANGE& in_Packet);
	void OnStyleChange(const struct PACKET_CZ_REQ_STYLE_CHANGE& in_Packet);
	void OnCZ_OPEN_BARGAIN_SALE_TOOL(const struct PACKET_CZ_BARGAIN_SALE_TOOL& in_packet);  // 0x514258
	void OnCZ_CLOSE_BARGAIN_SALE_TOOL(const struct PACKET_CZ_BARGAIN_SALE_TOOL& in_packet);  // 0x513288
	void OnCameraInfo(const struct PACKET_CAMERA_INFO& in_Packet);
	void OnRefiningAddItem(const struct PACKET_CZ_REFINING_ADD_ITEM& in_Packet);
	void OnRefining(const struct PACKET_CZ_REFINING& in_Packet);
	void OnCloseRefining();
	void OnPrivateAirplane(const struct PACKET_CZ_PRIVATE_AIRPLANE& in_Packet);
	void OnPacketAAF(const char* in_pPacket);
	void OnCloseCashShopPassword(const short& in_Packet);
	void OnCloseStorePassword(const short& in_Packet);
	// PCPacketHandlerBoxAsb7.inc
	bool DispatchPacketBox(short in_Header, int in_Length);
	void OnReqRandomCombineItem(const int in_Length, const char* const in_pPacket);  // 0x516f8b
	bool GM_RandomCombineItem(CPC* const in_pPC, const char* const in_command);  // name ours
	void OnAskExtendBodyItemSize(const short& in_packet);
	void OnCZ_BARGAIN_SALE_ITEM_COUNT(const struct PACKET_CZ_REQ_COUNT_BARGAIN_SALE_ITEM& in_packet);  // 0x515d25
	void OnCZ_REQ_EXTEND_BODYITEM_SIZE(const short& in_packet);

public:
	CPC* m_pc;  // +0x8 (Init clears it)
	unsigned long m_ReqGuildEmblemTime;  // +0xc (ResetReqGuildTime: now - 10000)
	unsigned long m_ReqGuildMenuTime[4];  // +0x10
	unsigned long m_RequestNpcTime;  // +0x20 (CheckRequestNpcTime)
	int m_bLockCashPoint;  // +0x9c
};
