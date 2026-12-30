#include "Npc/KinopioTelescopeThrowItem.hpp"

#include "Demo/DemoBase.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearKinokoSuperForward.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KinopioTelescopeNrvEnd.hpp"
#include "Library/Nerve/KinopioTelescopeNrvTakeOutKinokoSuper.hpp"
#include "Library/Nerve/KinopioTelescopeNrvTakeOutOneUp.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescope.hpp"

void KinopioTelescope::exeThrowItem()
{
    sead::Vector3f offset;
    sead::Vector3f appearPos;
    sead::Vector3f itemPos;
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "TakeOut");
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSvKinopioLalaFar");
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSmLvKinopioItemThrow");
        sead::Vector3f* trans = &al::getTrans(this);
        offset.x = 0.0f;
        offset.y = 100.0f;
        offset.z = 0.0f;
        itemPos.setAdd(*trans, offset);
        appearPos = itemPos;
        if (!al::isNerve(this, &sKinopioTelescopeNrvTakeOutOneUp)) {
            if (!al::isNerve(this, &sKinopioTelescopeNrvTakeOutKinokoSuper)) {
                rp::appearItemSuperStarPopUp(this, appearPos, al::getQuat(this));
            } else {
                rp::appearKinokoSuperForward(this, appearPos, al::getQuat(this));
            }
        } else {
            rp::appearOneUpPopUpForward(this, appearPos, al::getQuat(this));
        }
    }
    if (!al::isActionEnd(this)) return;
    al::tryStartAction(this, "Joy");
    al::setNerve(this, &sKinopioTelescopeNrvEnd);
}

void DemoBase::endPhoto()
{
    mSceneObjHolder->mPhoto->mIsIgnoreAccel = true;
}
