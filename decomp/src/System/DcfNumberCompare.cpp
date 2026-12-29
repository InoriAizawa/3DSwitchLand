#include "System/DcfNumberCompare.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunStateBattleBase.hpp"
#include "System/PhotoMpoReader.hpp"
#include "System/PhotoNumberArray.hpp"
#include "Types.hpp"

bool DcfNumber::isNotEqual(DcfNumber* number)
{
    return (mDirectoryIndex == number->mDirectoryIndex && mFileIndex == number->mFileIndex ? 1 : 0) ^ 1;
}

s32 PhotoMpoReader::getOriginalWidth()
{
    return mDecoderBody.getWidth();
}

s32 PhotoMpoReader::getOriginalHeight()
{
    return mDecoderBody.getHeight();
}

bool Bunbun::isLifeZero()
{
    BunbunStateBattleBase* stateBattle2nd = mStateBattle2nd;
    return stateBattle2nd->isLifeZero();
}

s32 Bunbun::getBgmType()
{
    s32 bgmType = mBgmType;
    if (bgmType != 1) bgmType = 0;
    return bgmType;
}
