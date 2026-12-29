#include "Save/MysteryBoxReceived.hpp"

#include "Save/GameDataFlag.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"

bool rp::isMysteryBoxReceived()
{
    PlaySession* playSession = getPlaySession();
    return playSession->mMysteryBox->mIsReceived;
}
