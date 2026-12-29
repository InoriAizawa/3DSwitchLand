#include "Layout/ButtonBack.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "System/Heap.hpp"

void GameDataHolder::createSaveDataAccessSequence(const al::LayoutInitInfo& info)
{
    mSaveDataAccessSequence = new SaveDataAccessSequence(this, info);
}
