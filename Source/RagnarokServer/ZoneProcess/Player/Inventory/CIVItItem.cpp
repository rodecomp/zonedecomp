// IVItItem: an inventory item (base build: CIVItItem.obj, player/inventory/civititem.cpp). Parameter names are ours.
#define _USE_32BIT_TIME_T  // the zone's time_t is 32 bits (time() calls _time32)
#include <time.h>
#include <string.h>
#include "AegisChanges.h"
#include "IVItItem.h"
#include "CItemDBFmtBuffer.h"
#include "CReadBufferAddapter.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "NCriticalErrorLog.h"

#include "CIVItItemsAsb7.inl"
