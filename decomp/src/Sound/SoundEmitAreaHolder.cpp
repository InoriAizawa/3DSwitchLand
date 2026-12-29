#include "Sound/SoundEmitAreaHolder.hpp"

#include "Area/SoundEmitArea.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundEmitArea::tryStart()
{
    if (!mIsPlaying && !mIsPlayed) {
        al::startSe(&((al::IUseAudioKeeper&)*this), "InVolume");
        bool isOnce = mIsOnce;
        mIsPlaying = true;
        if (isOnce) mIsPlayed = true;
    }
}

void SoundEmitArea::tryStop()
{
    if (mIsPlaying) {
        al::stopSeByAction(&((al::IUseAudioKeeper&)*this), "InVolume", mFadeFrames);
        mIsPlaying = false;
    }
}

void SoundEmitAreaHolder::movement()
{
    sead::Vector3f playerTrans;
    al::AreaObjGroup* areaGroup = mAreaGroup;
    if (areaGroup) {
        s32 areaObjNum = areaGroup->mAreaObjNum;
        if (areaObjNum > 0) {
            sead::Vector3f* vector3f = &rp::getPlayerPos();
            f32 x = vector3f->x;
            f32 y = vector3f->y;
            s32 i = 0;
            playerTrans.z = vector3f->z;
            playerTrans.x = x;
            playerTrans.y = y;
            do {
                al::AreaObj* areaObj = mAreaGroup->getAreaObj(i);
                if (!areaObj->isInVolume(playerTrans)) {
                    ((SoundEmitArea*)areaObj)->tryStop();
                } else {
                    ((SoundEmitArea*)areaObj)->tryStart();
                }
                i++;
            } while (i < areaObjNum);
        }
    }
}

SoundEmitAreaHolder::SoundEmitAreaHolder()
    : al::LiveActor("\203\124\203\105\203\223\203\150\224\255\220\266\203\107\203\212\203\101\212\307\227\235" /* サウンド発生エリア管理 */)
{
    mAreaGroup = NULL;
}

void al::stopSeByAction(al::IUseAudioKeeper* user, const sead::SafeString& actionName, s32 fadeFrames)
{
    user->getAudioKeeper()->stopSeByAction(actionName, fadeFrames);
}
