// CCreatePackageScript (CreatePackageScript.cpp): the item creation packages (CreatePackage.txt), each a list of MUST and RANDOM boxes.
// A singleton (CreateInstance/DestroyInstance); Init reads the script, Convert_NeoPakcageItem hands the boxes to CNeoPackageItem.
#pragma once
#include "FTToken.h"
#include <map>
#include <string>
#include <vector>

class CFTLexicalAnaysis;

class CCreatePackageScript
{
public:
	class ANAYSISRET
	{
	public:
		enum enumCode
		{
			CODE_SUCCESS = 0,
			CODE_ERROR = 1,
			CODE_ERROR_LEXICALANALYSIS_INITIALIZE = 2,
			CODE_ERROR_GET_TOKEN = 3,
			CODE_ERROR_SYNTAX = 4,
			CODE_ERROR_UNKNOWN = 5,
			CODE_ERROR_INSERT_PACKAGE = 6,
			CODE_ERROR_INSERT_ITEM = 7,
			CODE_ERROR_UNKNOWN_ITEMID = 8,
			CODE_ERROR_FOPEN = 9,
			CODE_ERROR_EQUIP_COUNT = 10,
		};

		ANAYSISRET(enumCode in_Code) : Code(in_Code) {}
		// OFFSET: 0x00439E28
		// FUNCTION: fn_01815
		ANAYSISRET(enumCode in_Code, const CFTToken& in_Token) : Code(in_Code) { Token = in_Token; }

		CFTToken Token;
		enumCode Code;
	};

	enum enumBoxMode { MODE_NONE = 0, MODE_MUST = 1, MODE_RANDOM = 2 };


	class IPBox
	{
	public:
		class Item
		{
		public:
			int ITID;
			int Cnt;
			int HireHour;
			bool bBroadcasting;
			bool bGUID;
			int Rndrate;
			int Gift_Number;

			Item() { Reset(); }
			void Reset() { ITID = 0; Cnt = 0; HireHour = 0; bBroadcasting = false; Rndrate = 1; Gift_Number = 1; }
		};

		IPBox();
		bool Insert(Item& in_Item) { m_items.push_back(in_Item); return true; }
		int GetItemCount() const { return (int)m_items.size(); }

		std::vector<Item> m_items;
		int m_rate;
		int m_mode;
	};

	class IPPackage
	{
	public:
		bool Insert(IPBox& in_Box) { m_boxes.push_back(in_Box); return true; }
		bool empty() const { return m_boxes.empty(); }
		int GetBoxCount() const { return (int)m_boxes.size(); }

		std::vector<IPBox> m_boxes;
	};
private:
	ANAYSISRET Anaysis(std::string in_strFileName);
	ANAYSISRET Anaysis_Package(int in_ITID, CFTLexicalAnaysis& in_lex);
	ANAYSISRET Anaysis_Box_Must(IPPackage& in_Package, CFTLexicalAnaysis& in_lex);
	ANAYSISRET Anaysis_Box_Random(IPPackage& in_Package, CFTLexicalAnaysis& in_lex);
public:
	bool isOK() const;
	bool Init();
	static bool CreateInstance();
	static void DestroyInstance();
	static CCreatePackageScript* GetObj() { return m_cpSelf; }
	bool Convert_NeoPakcageItem();
private:
	CCreatePackageScript();
	virtual ~CCreatePackageScript();

	static CCreatePackageScript* m_cpSelf;
	std::map<int, IPPackage> m_mapPackage;
	bool m_bOK;
};
