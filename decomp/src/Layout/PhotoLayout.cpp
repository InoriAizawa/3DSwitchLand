#include "Layout/PhotoLayoutParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/PaneMovement.hpp"
#include "Layout/PaneMovementBound.hpp"
#include "Layout/PaneMovementShake.hpp"
#include "Layout/PaneMovementSquash.hpp"
#include "Layout/PaneMovementSwing.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/PhotoLayoutEnableSkip.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PhotoLayoutNrvAppear.hpp"
#include "Library/Nerve/PhotoLayoutNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/System/SystemKit.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PhotoLayout::appear()
{
    al::startLayoutAnim(this, "Appear");
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sPhotoLayoutNrvAppear);
    for (s32 i = 0; mPaneMovementNum > i; i++) {
        PaneMovement* paneMovements = mPaneMovements[i];
        if (paneMovements && func_00327444((S_00327444*)paneMovements) != 0) {
            PaneMovement* paneMovements2 = mPaneMovements[i];
            paneMovements2->reset();
        }
    }
}

void PhotoLayout::control()
{

}

PhotoLayout::PhotoLayout(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix)
    : al::LayoutActor(name)
{
    const char* movementName;
    s32 i;
    void* newMovement;
    void* paneMovement;
    mPaneMovements = NULL;
    mPaneMovementNum = 0;
    mNoShakeStep = 0x1E;
    mSkipStartFrame = 0x3C;
    mIsStopMovement = true;
    mIsIgnoreAccel = false;
    mArchiveName = archiveName;
    al::initLayoutActor(this, info, archiveName, suffix);
    initNerve(&sPhotoLayoutNrvAppear, 0);
    al::ByamlIter byamlIter3(rp::getLayoutByml(mArchiveName, "PaneMovement"));
    s32 size = byamlIter3.getSize();
    mPaneMovementNum = size;
    mPaneMovements = (PaneMovement**)operator new[](size << 2);
    for (i = 0; mPaneMovementNum > i; i++) {
        al::ByamlIter byamlIter2;
        byamlIter3.tryGetIterByIndex(&byamlIter2, i);
        movementName = "";
        byamlIter2.tryGetStringByKey(&movementName, "Movement");
        if (!al::isEqualString(movementName, "Shake")) {
            if (!al::isEqualString(movementName, "Bound")) {
                if (!al::isEqualString(movementName, "Swing")) {
                    if (!al::isEqualString(movementName, "Squash")) goto L8C;
                    newMovement = operator new(0x4C);
                    if (!newMovement) goto L8C;
                    new (newMovement) PaneMovementSquash(this);
                } else {
                    newMovement = operator new(64);
                    if (!newMovement) goto L8C;
                    new (newMovement) PaneMovementSwing(this);
                }
            } else {
                newMovement = operator new(0x4C);
                if (!newMovement) goto L8C;
                new (newMovement) PaneMovementBound(this);
            }
            paneMovement = newMovement;
        } else {
            void* shakeMovement = operator new(0x5C);
            if (!shakeMovement) goto L8C;
            new (shakeMovement) PaneMovementShake(this);
            paneMovement = shakeMovement;
        }
        if (paneMovement) {
            vcall<void>(paneMovement, 0xC, (s32)&byamlIter2);
            mPaneMovements[i] = (PaneMovement*)paneMovement;
            goto L8E;
        }
    L8C:;
        mPaneMovements[i] = NULL;
    L8E:;
    }
    al::ByamlIter byamlIter(rp::getLayoutByml(mArchiveName, "PhotoParam"));
    byamlIter.tryGetIntByKey(&mSkipStartFrame, "SkipStartFrame");
}

u8* rp::getLayoutByml(const sead::SafeString& archiveName, const sead::SafeString& bymlName)
{
    u8* byml;
    sead::FormatFixedSafeString<256> archivePath("LayoutData/%s", archiveName.cstr());
    al::Resource* resource = alProjectInterface::getSystemKit()->mResourceSystem->findOrCreateResource(archivePath);
    sead::FormatFixedSafeString<128> fileName("%s.byml", bymlName.cstr());
    sead::FormatFixedSafeString<128> existFileName("%s.byml", bymlName.cstr());
    if ((resource->isExistFile(existFileName) ^ 1) != 0) {
        byml = NULL;
    } else {
        byml = resource->getByml(bymlName);
    }
    return byml;
}

s32 func_00327444(S_00327444* a0)
{
    s32 v = vcall<s32>(a0, 0x0);
    if (v != 0) v = 1;
    return v;
}

void PhotoLayoutNrvWait::execute(al::NerveKeeper* a1)
{
    PhotoLayout* host = (PhotoLayout*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
    host->updateMovement();
}

void PhotoLayoutNrvAppear::execute(al::NerveKeeper* a1)
{
    PhotoLayout* host = (PhotoLayout*)a1->mHost;
    host->updateMovement();
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sPhotoLayoutNrvWait);
}
