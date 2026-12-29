// The item DB format of the build: the version that heads the saved items (body, cart and storage) and the size of the
// buffers that hold them. The readers take the earlier versions too (CPCItemInventoryMgr::ParseV4).
#pragma once
#include "../AegisBuilds.h"

enum { ITEM_DB_VERSION = 6, ITEM_DB_BUFFER_SIZE = 38500 };  // 0x4f533b, 0x6d2a73 (0x9662 compressed bytes and the version)
