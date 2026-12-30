#include "Save/CurrentFileMii.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"

cfl::StoreData* getCurrentFileMii()
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    return currentFile->mMii;
}
