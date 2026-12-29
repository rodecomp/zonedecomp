// _STORE_PASSWORD_INFO and _CASHSHOP_PASSWORD_INFO (base build PDB): the storage and cash shop passwords of an
// account, CPC members and CStorePasswordDB's query arguments.
#pragma once
#include <string.h>
#include "AegisBuilds.h"

struct _STORE_PASSWORD_INFO
{
	int Password;
	int ErrorCount;
	unsigned long PanaltyTime;

	_STORE_PASSWORD_INFO() { Init(); }
	void Init() { memset(this, 0, sizeof(*this)); }
};

struct _CASHSHOP_PASSWORD_INFO
{
	int Password;
	int ErrorCount;
	unsigned long PanaltyTime;
	bool bIsAuth;

	_CASHSHOP_PASSWORD_INFO() { Init(); }
	void Init() { memset(this, 0, sizeof(*this)); }
};
