#include "Save/ClearLuigi.hpp"

#include "Layout/FileInfo.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Types.hpp"

bool rp::isClearLuigi(s32 courseIndex)
{
    return getGameDataHolder()->getCurrentFile()->isClearLuigi(courseIndex);
}
