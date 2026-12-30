#include "MapObj/KoopaPillarExeBreak.hpp"

#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/TentenParts.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearKinokoSuper.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaPillarNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/KoopaPillar.hpp"
#include "MapObj/KoopaPillarBreakModel.hpp"
#include "MapObj/KoopaPillarItem.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void KoopaPillar::exeBreak()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (al::isFirstStep(this)) {
        KoopaPillarBreakModel* breakModel = mBreakModel;
        breakModel->appear();
    }
    if (al::isStep(this, 1)) {
        al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
        KoopaPillarItem item = mItem;
        if (item == cKoopaPillarItem_PopCoin) {
            sead::Vector3f* vector3f = &al::getGravity(this);
            f32 x21 = -vector3f->y;
            f32 x22 = -vector3f->z;
            vector.x = -vector3f->x;
            vector.y = x21;
            vector.z = x22;
            rp::appearPopCoin(this, al::getTrans(this), vector, false);
        } else if (item == cKoopaPillarItem_OneUp) {
            sead::Quatf* quatf = &al::getQuat(this);
            rp::appearOneUp(this, al::getTrans(this), *quatf);
        } else if (item == cKoopaPillarItem_KinokoSuper) {
            sead::Quatf* quatf2 = &al::getQuat(this);
            rp::appearKinokoSuper(this, al::getTrans(this), *quatf2);
        }
        if (mBreakType == 0) {
            al::getRandomVector(&vector2, 1.0f);
            al::turnQuatToDirection(this, vector2, 180.0f);
        }
        al::tryStartAction(this, "Break");
        if (al::isExistShadow(this)) al::hideShadow(this);
    }
    if (!al::isActionEnd(this) || !al::isGreaterEqualStep(this, 2)) return;
    if (!mIsStayAfterBreak) {
        kill();
        return;
    }
    if (mBreakType == 1) {
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        al::setTrans(mBaseCollision, *vector3f2);
        al::LiveActor* baseCollision = mBaseCollision;
        baseCollision->makeActorAppeared();
    }
    al::setNerve(this, &sKoopaPillarNrvEnd);
}
