#include "Boss/PunpunCamera.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunBoomerang.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool Punpun::startShellAttackCamera()
{
    s32 shellAttackCamera = (s32)mShellAttackCamera;
    if (shellAttackCamera != 0) {
        al::startCamera((al::CameraTicket*)shellAttackCamera);
        shellAttackCamera = 1;
    }
    return shellAttackCamera;
}

void Punpun::startActionWithBoomerang(const char* actionName, PunpunBoomerang* boomerang, bool isWithShadow)
{
    void* boomerangPtr;
    PunpunBoomerang* targetBoomerang = boomerang;
    al::tryStartAction(this, actionName);
    if (!targetBoomerang) {
        s32 i = 0;
        for (;;) {
            sead::PtrArrayImpl* boomerangs = mBoomerangs;
            s32 v3 = boomerangs->mPtrNum;
            s32 v4 = i;
            if (v3 <= v4) goto L1C;
            boomerangPtr = (u32)v3 > (u32)v4 ? boomerangs->mPtrs[i] : NULL;
            if (field<s8>(boomerangPtr, 0x54) != 0) break;
            i++;
        }
        targetBoomerang = (PunpunBoomerang*)boomerangPtr;
        vcall<void>(boomerangPtr, 0xC);
    }
L1C:;
    al::tryStartAction(targetBoomerang, actionName);
    if (!isWithShadow) return;
    bool isAppearTag = al::isEqualString(actionName, "DemoAppearTag");
    PunpunBoomerang* punpunBoomerang2 = targetBoomerang;
    if (!isAppearTag) {
        al::tryStartAction(al::getShadow(punpunBoomerang2, "Body"), actionName);
        return;
    }
    al::tryStartAction(al::getShadow(punpunBoomerang2, "Body"), "DemoAppear");
}
