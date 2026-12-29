#pragma once

#include "Library/Cfl/MiiIconBase.hpp"
#include "Types.hpp"

class MiiTexture;
namespace cfl { class StoreData; }

// 0x68 bytes, as far as is known
class MiiIconStoreData : public MiiIcon
{
public:
    MiiIconStoreData(cfl::StoreData* storeData, MiiTexture* texture, s32 expression); // 001E2248
    virtual bool isLoadable(); // 00335AEC v18

};
