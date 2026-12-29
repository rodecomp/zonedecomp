#include "AegisChanges.h"
#include "padding.h"
// packet.h (the lobby's packet definitions) left out: nothing here uses it
#include "./CryptoLib/CipherImpl.h"






// 仓库密码加密 
// 此代码必须是一个16字节数组 

// EncryptStorePassword is not in the zone build (its static initKey would be in the base build's data).


#if !defined(__CLIENT_)
// 仓库的密码解密，服务器只dipainhaejueotda进入。 
// 此代码必须是一个16字节数组 
// OFFSET: 0x0075D964
// FUNCTION: fn_22236
void DecryptStorePassword (BYTE code[], int& password)
{
	//  CRYPTON - 16字节加密 
    // 投入- 16字节 
    // 输出- 16字节 
    // 关键的大小32字节或多个（ 4个字节， 8个或更多） 

	unsigned long keybase[] = { 
                84635513, 33735033, 14811424, 83510243, 
                24753864, 93797874, 8228203, 147562201 };
	static bool initKey = false;
	if (false == initKey) {
		crypton_set_key(keybase, sizeof(keybase));
		initKey = true;
	}



    unsigned long decCode[4];
    crypton_decrypt((DWORD*)code, decCode);
    memcpy (&password,decCode,sizeof(password));

}
#endif






