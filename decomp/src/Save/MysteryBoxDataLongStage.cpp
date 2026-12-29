#include "Save/MysteryBoxDataWrite.hpp"

bool MysteryBoxData::isLongStage()
{
    return mStageType >= 0x14 ? 1 : 0;
}
