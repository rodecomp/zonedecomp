// ServerIdentity (base build: common\ServerIdentity.obj, Gravity's shared library): the names of the build's
// compile-time options, handed to a callback one by one (the zone's OutputServerIdentity writes them to its log).
// Every caller passes OutputServerIdentity, so LTCG calls it directly.
#include "../ZoneProcess/AegisBuilds.h"
#include <stdio.h>
#include <string.h>

typedef void (*SERVERIDENTITY_FUNC)(const char* const);

namespace
{

// OFFSET: 0x0076C04B
// FUNCTION: fn_22420
void ServerIdentityNation(SERVERIDENTITY_FUNC func)
{
	func("_TAIWAN_VER");
}

// OFFSET: 0x0076C059
// FUNCTION: fn_22421
void ServerIdentity_Account(SERVERIDENTITY_FUNC func)
{
	func("[account server identity start]");
	func("__READ_SERVER_PORT_GLOBALINFO_DB\t// [2012/07/18, kimig82] Global DB\277\241\274\255 \276\356\304\253\277\356\306\256 \274\255\271\366 Port \301\244\272\270\270\246 \300\320\276\356\277\302\264\331.");
	func("[account server identity end]");
}

void ServerIdentity_Character(SERVERIDENTITY_FUNC func)
{
	func("[character server identity start]");
	func("__NOTIFY_ACCESSIBLE_MAPNAME_R2 //[9/10/2010] \260\355\270\263\270\312\305\273\303\342\275\303\275\272\305\333 \267\347\276\306\270\246 \300\314\277\353\307\321 \261\342\264\311\303\337\260\241");
	func("__HSVR_READ_SERVERINFOTBL_PRIVATECOLUMN //[10/27/2012] \274\255\271\366\300\316\306\367\305\327\300\314\272\355\300\307 PrivateXXXX \260\252\300\273 \300\320\276\356\274\255 \270\256\275\274\276\306\300\314\307\307\277\315\306\367\306\256\270\246 \274\263\301\244\307\321\264\331-blreo");
	func("__GR_EXPANSION_LEVEL_185_65 //[2018/05/23, jkcha,mjkim] 3\302\367\301\367\276\367\261\272 \267\271\272\247\310\256\300\345(\304\263\270\257\305\315:185,\301\367\276\367:65)http://ro1.rag.co.kr/redmine/issues/8193 ");  // 0x76c07b
	func("[character server identity end]");
}

}

// OFFSET: 0x0076B253
// FUNCTION: fn_22419
void ServerIdentity(SERVERIDENTITY_FUNC func)
{
	char buf[1024] = { 0 };
	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "SC%d.%d.%d", 14, 2, 2);
	func(buf);
	ServerIdentityNation(func);
	ServerIdentity_Account(func);
	ServerIdentity_Character(func);
#include "ServerIdentityAsb7.inl"
}
