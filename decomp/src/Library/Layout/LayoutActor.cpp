#include "Library/Layout/LayoutActor.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ActionSeCtrl.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/CounterWorld.hpp"
#include "Layout/GameCountUp.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Layout/WipeRing.hpp"
#include "Library/Action/ActionSe.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"
#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"
#include "Library/Execute/ExecutorListLayoutDrawBase.hpp"
#include "Library/Execute/ExecutorListLayoutUpdate.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/LayoutResourceAccessor.hpp"
#include "Library/Layout/LayoutSoundInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageProject.hpp"
#include "Library/Message/MessageSetTextSize.hpp"
#include "Library/Message/MessageSystemAccess.hpp"
#include "Library/Message/MessageSystemLayoutMessage.hpp"
#include "Library/Message/MessageTagProcessor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nerve/CounterCollectCoinNrvFlash.hpp"
#include "Library/Nerve/CounterCollectCoinNrvWait.hpp"
#include "Library/Nerve/GameCountUpNrvAppear.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimTransform.hpp"
#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/TextBox.hpp"
#include "Library/Nw/WideTagProcessorBase.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Library/Sead/TreeMapNodeColor.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SeList.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003A9774;
extern s32 data_003A9778;
extern s32 data_003A97B4;
extern s32 data_003A97B8;
extern s32 data_003A97BC;
extern s32 data_003A97C0;
extern s32 data_003A97C4;
extern s32 data_003A97C8;
extern u8 data_003D8A9C[];
extern u8 data_003D94D8[];

void al::copyString(const char* dst, const char* src, u32 size)
{
    if (((s32)dst & 3) == 0 && ((s32)src & 3) == 0) {
        for (;;) {
            size = (s32)size - 4;
            if ((s32)((s32)size + 4) >= 4) {
                s32 v = field<s32>(src, 0x0);
                src = &src[4];
                if ((v + (s32)(s32)0xFEFEFEFF & ~v & (s32)0x80808080) != 0) break;
                *(s32*)dst = v;
                dst = &dst[4];
                continue;
            }
        LF:;
            size = (s32)size + 4;
            goto L10;
        }
        src = &src[-4];
        goto LF;
    }
L10:;
    for (;;) {
        size = (s32)size - 1;
        if ((s32)((s32)size + 1) >= 1) {
            char src2 = *src;
            src = &src[1];
            *((char*)dst) = src2;
            dst = &dst[1];
            if (src2 != 0) continue;
            break;
        }
        return;
    }
    __aeabi_memclr((void*)dst, size);
}

void GameCountUp::start(s32 count, const sead::Vector3f& position, bool isFixed, f32 offsetY)
{
    sead::Vector3f vector;
    mIsFixed = isFixed;
    f32 x = position.y + offsetY;
    f32 z = position.z;
    mPosition.x = position.x;
    mPosition.y = x;
    mPosition.z = z;
    al::calcLayoutPosFromWorldPos(&vector, mPosition, 0.0f);
    f32 offsetZ3 = getOffsetZ();
    vector.z = offsetZ3 + vector.z;
    al::setLayoutTrans(this, vector);
    setCount(count);
    al::setNerve((al::LiveActor*)this, &sGameCountUpNrvAppear);
    al::LayoutActor::appear();
}

// The character of the picture font that shows the current player's face.
s32 getPlayerIconChar()
{
    s32 iconChar;
    if (rp::isPlayerLuigi()) {
        iconChar = 0x54;
    } else {
        iconChar = 0x53;
    }
    return iconChar;
}

void al::EffectKeeper::connectToPanes(al::LayoutActor* actor)
{
    for (s32 i = 0; mEffectNum > i; i++) {
        al::Effect* effects = mEffects[i];
        const char* jointName = effects->mInfo->mJointName;
        if (jointName) effects->mFollowMtx = al::getPaneMtx(actor, jointName);
    }
}

sead::Matrix34f* al::getPaneMtx(al::LayoutActor* actor, const sead::SafeString& paneName)
{
    return &al::getPane(actor, paneName)->mGlobalMtx;
}

void al::LayoutActor::initAudioKeeper(const al::ActorSeInfo& info)
{
    al::AudioKeeper* p = new al::AudioKeeper(info.mUserName, info.mMaxSeNum);
    mAudioKeeper = p;
    (p)->initSource2D(info);
    mActionSeCtrl = al::ActionSeCtrl::tryCreate(mAudioKeeper);
}

void al::LayoutActor::initEffectKeeper(al::EffectKeeper* effectKeeper)
{
    al::EffectKeeper* effectKeeper2 = effectKeeper;
    al::LayoutKeeper* layoutKeeper = mLayoutKeeper;
    mEffectKeeper = effectKeeper;
    if (layoutKeeper) {
        effectKeeper2->connectToPanes(this);
        effectKeeper2 = (al::EffectKeeper*)al::ActionEffectCtrl::tryCreate(&((al::IUseEffectKeeper&)*this));
        mActionEffectCtrl = (al::ActionEffectCtrl*)effectKeeper2;
    }
}

// The sizes of the text boxes come from initInfo.
void al::LayoutActor::initLayoutKeeper(const char* archiveName, const al::ByamlIter& initInfo)
{
    mLayoutKeeper = new al::LayoutKeeper(archiveName, initInfo);
}

void al::LayoutActor::initLayoutKeeper(const char* archiveName, s32 textBufferSize)
{
    mLayoutKeeper = new al::LayoutKeeper(archiveName, textBufferSize);
}

void al::LayoutActor::control()
{

}

void al::LayoutActor::calcAnim()
{
    if (mIsAlive) {
        al::LayoutKeeper* layoutKeeper = mLayoutKeeper;
        if (layoutKeeper->mMainAnimator) layoutKeeper->calcAnim();
    }
}

void al::LayoutActor::movement()
{
    if (!mIsAlive) return;
    al::NerveKeeper* nerveKeeper = mNerveKeeper;
    if (nerveKeeper) nerveKeeper->update();
    control();
    mLayoutKeeper->updateAnim();
    al::EffectKeeper* effectKeeper = mEffectKeeper;
    if (effectKeeper) effectKeeper->update();
    al::AudioKeeper* audioKeeper = mAudioKeeper;
    if (audioKeeper) audioKeeper->update();
    al::LayoutAnimator* currentAnimator = mLayoutKeeper->mCurrentAnimator;
    if (currentAnimator && currentAnimator->mAnimTransform) {
        if (mActionEffectCtrl) {
            f32 frame2 = currentAnimator->getFrame();
            mActionEffectCtrl->update(frame2, currentAnimator->mFrameRate);
        }
        if (mActionSeCtrl) {
            f32 frame4 = currentAnimator->getFrame();
            mActionSeCtrl->update(frame4, currentAnimator->mFrameRate);
        }
    }
    mLayoutKeeper->clearAnimStarted();
}

// Panes that aren't for the current language are taken out: their extended user data say so by its name.
void al::LayoutKeeper::initLayout()
{
    void* layoutData = mResourceAccessor->findLayoutData();
    nw::lyt::Layout* layout = mLayout;
    layout->build(layoutData, mResourceAccessor);
    nw::lyt::Pane* rootPane = mLayout->mRootPane;
    if (rootPane) {
        do {
            nw::lyt::Pane* parent = rootPane->mParent;
            if (parent) {
                s32 extUserDataNum = rootPane->getExtUserDataNum();
                s32 i = 0;
                if (extUserDataNum > 0) {
                    for (;;) {
                        s32 userData = (s32)((u8*)rootPane->getExtUserDataArray() + i * 12);
                        s32 nameOffset = field<s32>(userData, 0x0);
                        bool isCurrentLanguage = al::isEqualString(al::getLanguageName(), nameOffset != 0 ? (const char*)(userData + nameOffset) : NULL);
                        s32 isShown = field<s32>(userData, field<s32>(userData, 0x4));
                        if (!isCurrentLanguage) {
                            if (isShown == 1) break;
                        } else if (isShown != 1) {
                            break;
                        }
                        i++;
                        if (i >= extUserDataNum) goto L33;
                    }
                    parent->removeChild(rootPane);
                }
            }
        L33:;
            rootPane = al::getNextPane(rootPane);
        } while (rootPane);
    }
    u32 count = mLayout->mGroupContainer->mGroups.mCount;
    if ((s32)count == 0) return;
    sead::allocatePtrArrayBuffer(&mPaneGroups, count, NULL, 4);
}

void al::LayoutKeeper::initAnimTransforms()
{
    s32 b104[56];
    sead::StrTreeMapNode* strTreeMapNode;
    s8 v13;
    s32 p52;
    s32 foundValue;
    s32 animNum = mResourceAccessor->getAnimNum();
    field<s32>(b104, 0xA0) = animNum;
    if (animNum == 0) return;
    mMainAnimator = new al::LayoutAnimator(this);
    s32 nodeNum = field<s32>(b104, 0xA0);
    if (nodeNum > 0) {
        void* nodeBuffer = allocFromHeap(nodeNum * 0x64, NULL, 4);
        if (nodeBuffer) {
            field<s32>(this, 0x2C) = nodeNum;
            field<s32>(this, 0x20) = (s32)nodeBuffer;
            if (nodeNum - 1 > 0) {
                s32 v5 = 0;
                s32 restNum = nodeNum - 1;
                do {
                    restNum--;
                    field<s32>(nodeBuffer, v5 * 4) = (s32)((u8*)nodeBuffer + v5 * 4 + 0x64);
                    v5 += 0x19;
                } while (restNum != 0);
            }
            field<s32>(nodeBuffer, nodeNum * 100 - 0x64) = 0;
            field<s32>(this, 0x24) = (s32)nodeBuffer;
        }
    }
    s32 i = 0;
    if (field<s32>(b104, 0xA0) != 0) {
        field<s32>(b104, 0xCC) = (s32)b104 + 0xB;
        field<s32>(b104, 0xD0) = (s32)data_003D7ABC;
        field<s32>(b104, 0xD4) = (s32)data_003DA510;
        field<s32>(b104, 0xB4) = (s32)data_003D94D8;
        field<s32>(b104, 0x98) = (s32)data_003D9C3C;
        do {
            field<s32>(b104, 0x4) = (s32)b104 + 0xC;
            field<s32>(b104, 0x8) = 128;
            field<u8>(field<s32>(b104, 0xCC), 0x80) = 0;
            s32 v7 = field<s32>(b104, 0xD0);
            field<u8>(b104, 0xC) = 0;
            field<s32>(b104, 0x0) = v7;
            void* animResource = mResourceAccessor->getAnimByIndex((sead::BufferedSafeString*)b104, i, NULL);
            nw::lyt::Layout* layout = mLayout;
            field<s32>(b104, 0x9C) = vcall<s32>(layout, 0x10, (s32)animResource, (s32)mResourceAccessor);
            const char* animName = ((sead::SafeString*)b104)->cstr();
            field<s32>(b104, 0xBC) = field<s32>(b104, 0x98);
            field<s32>(b104, 0xC0) = (s32)animName;
            if (field<s32>(this, 0x2C) <= field<s32>(this, 0x28)) {
                s32 foundNode = field<s32>(this, 0x1C);
                if (foundNode != 0) {
                LC8:;
                    for (;;) {
                        vcall<void>(((s32)b104 + 0xBC), 0x8);
                        const char* searchedKey = ((sead::SafeString*)((s32)b104 + 0xBC))->cstr();
                        const char* nodeKey = ((sead::SafeString*)(foundNode + 16))->cstr();
                        if (searchedKey == nodeKey) break;
                        s32 v12 = field<s32>(b104, 0xC0);
                        s32 j = 0;
                        for (;;) {
                            v13 = field<s8>(v12, j);
                            if (v13 == 0 && nodeKey[j] == 0) goto LEB;
                            if (v13 == 0) break;
                            p52 = (s8)nodeKey[j];
                            if (p52 != 0) {
                                if (v13 < p52) break;
                                if (v13 <= p52) {
                                    j++;
                                    if (0xFFFF > j) continue;
                                    goto LEB;
                                }
                            }
                            foundNode = field<s32>(foundNode, 0x8);
                        LF2:;
                            if (foundNode != 0) goto LC8;
                            goto LF4;
                        }
                        foundNode = field<s32>(foundNode, 0x4);
                        goto LF2;
                    }
                LEB:;
                    if (foundNode == 0) goto LF8;
                    foundValue = foundNode + 0x18;
                    goto LF5;
                }
            LF4:;
                foundValue = 0;
            LF5:;
                if (foundValue != 0) field<s32>(foundValue, 0x0) = field<s32>(b104, 0x9C);
            } else {
                s32 newNode = field<s32>(this, 0x20);
                if (newNode == 0) {
                    strTreeMapNode = NULL;
                } else {
                    field<s32>(this, 0x20) = field<s32>(newNode, 0x0);
                    field<s32>(newNode, 0x10) = field<s32>(b104, 0x98);
                    field<s32>(newNode, 0x14) = (s32)cEmptyString;
                    field<s32>(newNode, 0x4) = 0;
                    field<s32>(newNode, 0x8) = 0;
                    field<u8>(newNode, 0xC) = 1;
                    field<s32>(newNode, 0x0) = field<s32>(b104, 0xB4);
                    field<s32>(newNode, 0x18) = field<s32>(b104, 0x9C);
                    field<s32>(newNode, 0x1C) = (s32)((u8*)this + 0x1C);
                    field<s32>(b104, 0xAC) = newNode + 32;
                    field<s32>(b104, 0xB0) = 0x41;
                    s32 v16 = field<s32>(b104, 0xAC) - 1;
                    field<s32>(b104, 0xA8) = field<s32>(b104, 0xD4);
                    field<u8>(v16, 0x41) = 0;
                    field<s32>(b104, 0x9C) = field<s32>(b104, 0xAC);
                    ((sead::BufferedSafeString*)((s32)b104 + 0xA8))->copy(*(sead::SafeString*)((s32)b104 + 0xBC));
                    strTreeMapNode = (sead::StrTreeMapNode*)newNode;
                    field<s32>(newNode, 0x14) = field<s32>(b104, 0xAC);
                }
                field<s32>(this, 0x28)++;
                sead::StrTreeMapNode* strTreeMapNode2 = ((sead::StrTreeMap*)((u8*)this + 0x1C))->insert((sead::StrTreeMapNode*)field<s32>(this, 0x1C), strTreeMapNode);
                field<s32>(this, 0x1C) = (s32)strTreeMapNode2;
                strTreeMapNode2->mColor = cTreeMapNodeColor_Black;
            }
        LF8:;
            i++;
        } while ((u32)i < (u32)field<s32>(b104, 0xA0));
    }
    nw::lyt::Layout* layout2 = mLayout;
    layout2->animate(0);
    nw::lyt::Layout* layout3 = mLayout;
    layout3->calculateMtx(mDrawInfo);
}

void al::LayoutKeeper::updateAnim()
{
    void** ptrs = mPaneGroups.mPtrs;
    void** ptrsEnd = &ptrs[mPaneGroups.mPtrNum];
    s32 adjust = data_003A9778;
    s32 function = data_003A9774;
    while (ptrs != ptrsEnd) {
        s32 paneGroup = (s32)((u8*)*ptrs + (adjust >> 1));
        ((void (*)(s32, s32))((adjust & 1) == 0 ? function : field<s32>(field<s32>(paneGroup, 0x0), function)))(paneGroup, paneGroup);
        ptrs = &ptrs[1];
    }
    al::LayoutAnimator* mainAnimator = mMainAnimator;
    if (!mainAnimator) return;
    mainAnimator->update();
}

al::LayoutKeeper::LayoutKeeper(const char* archiveName, const al::ByamlIter& initInfo)
{
    mName = archiveName;
    mNameBuffer = NULL;
    mDrawInfo = new nw::lyt::DrawInfo();
    mLayout = new nw::lyt::Layout();
    mResourceAccessor = new al::LayoutResourceAccessor(archiveName);
    mMainAnimator = NULL;
    mCurrentAnimator = NULL;
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    field<s32>(this, 0x30) = 0;
    mPaneGroups.mPtrNum = 0;
    mPaneGroups.mPtrNumMax = 0;
    mPaneGroups.mPtrs = NULL;
    if (al::isInStack((void*)archiveName)) {
        s32 nameSize = (s32)strlen(archiveName) + 1;
        void* newName = operator new[](nameSize);
        mNameBuffer = (const char*)newName;
        al::copyString((const char*)newName, archiveName, nameSize);
    }
    initLayout();
    initAnimTransforms();
    al::ByamlIter byamlIter;
    bool hasBufferSizes = ((al::ByamlIter&)initInfo).tryGetIterByKey(&byamlIter, "TextBoxBufferSize");
    const char* nameBuffer = mNameBuffer;
    if (!hasBufferSizes) {
        if (!nameBuffer) nameBuffer = mName;
        al::MessageHolder* messageHolder = al::getLayoutMessage(nameBuffer);
        initTextBoxes(mLayout->mRootPane, messageHolder, 32);
    } else {
        if (!nameBuffer) nameBuffer = mName;
        al::MessageHolder* messageHolder2 = al::getLayoutMessage(nameBuffer);
        initTextBoxes(mLayout->mRootPane, messageHolder2, byamlIter);
    }
}

al::LayoutKeeper::LayoutKeeper(const char* archiveName, s32 textBufferSize)
{
    mName = archiveName;
    mNameBuffer = NULL;
    mDrawInfo = new nw::lyt::DrawInfo();
    mLayout = new nw::lyt::Layout();
    mResourceAccessor = new al::LayoutResourceAccessor(archiveName);
    mMainAnimator = NULL;
    mCurrentAnimator = NULL;
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    field<s32>(this, 0x30) = 0;
    mPaneGroups.mPtrNum = 0;
    mPaneGroups.mPtrNumMax = 0;
    mPaneGroups.mPtrs = NULL;
    if (al::isInStack((void*)archiveName)) {
        s32 nameSize = (s32)strlen(archiveName) + 1;
        void* newName = operator new[](nameSize);
        mNameBuffer = (const char*)newName;
        al::copyString((const char*)newName, archiveName, nameSize);
    }
    initLayout();
    initAnimTransforms();
    const char* nameBuffer = mNameBuffer;
    if (!nameBuffer) nameBuffer = mName;
    al::MessageHolder* messageHolder = al::getLayoutMessage(nameBuffer);
    initTextBoxes(mLayout->mRootPane, messageHolder, textBufferSize);
}

void al::createPaneGroup(al::LayoutActor* actor, const char* groupName, s32 animNum)
{
    al::LayoutKeeper* layoutKeeper = actor->mLayoutKeeper;
    al::LayoutPaneGroup* p = new al::LayoutPaneGroup(layoutKeeper, groupName, animNum);
    s32 ptrNum = layoutKeeper->mPaneGroups.mPtrNum;
    if (ptrNum < layoutKeeper->mPaneGroups.mPtrNumMax) {
        layoutKeeper->mPaneGroups.mPtrs[ptrNum] = p;
        layoutKeeper->mPaneGroups.mPtrNum++;
    }
}

void al::ExecuteDirector::registerLayoutActor(al::LayoutActor* actor, const char* updateName, const char* drawName)
{
    mUpdateTable->registerLayoutActor(actor, updateName);
    for (s32 i = 0; mDrawTableNum > i; i++) {
        mDrawTables[i]->registerLayoutActor(actor, drawName);
    }
}

void al::LayoutPaneGroup::clearStarted()
{
    void** ptrs = mAnimators.mPtrs;
    void** ptrsEnd = &ptrs[mAnimators.mPtrNum];
    s32 function = data_003A97BC;
    s32 adjust = data_003A97C0;
    while (ptrs != ptrsEnd) {
        s32 animator = (s32)((u8*)*ptrs + (adjust >> 1));
        ((void (*)(s32))((adjust & 1) == 0 ? function : field<s32>(field<s32>(animator, 0x0), function)))(animator);
        ptrs = &ptrs[1];
    }
}

al::LayoutAnimator* al::LayoutPaneGroup::startFreezeAnim(const char* animName, s32 index, f32 frame)
{
    al::LayoutAnimator* layoutAnimator = startAnim(animName, index);
    ((u32)mAnimators.mPtrNum > (u32)index ? (al::LayoutAnimator*)mAnimators.mPtrs[index] : NULL)->setFrame(frame);
    field<u8>((u32)mAnimators.mPtrNum > (u32)index ? mAnimators.mPtrs[index] : NULL, 0x14) = 1;
    return layoutAnimator;
}

void al::LayoutPaneGroup::hide()
{
    nw::lyt::Group* group = mGroup;
    nw::ut::internal::LinkListNode* next = group->mPaneLinks.mNode.mNext;
    while (next != &group->mPaneLinks.mNode) {
        al::hidePaneRecursive((nw::lyt::Pane*)field<s32>(next, 0x8));
        next = next->mNext;
    }
}

void al::LayoutPaneGroup::show()
{
    nw::lyt::Group* group = mGroup;
    nw::ut::internal::LinkListNode* next = group->mPaneLinks.mNode.mNext;
    while (next != &group->mPaneLinks.mNode) {
        al::showPaneRecursive((nw::lyt::Pane*)field<s32>(next, 0x8));
        next = next->mNext;
    }
}

al::LayoutAnimator* al::LayoutPaneGroup::startAnim(const char* animName, s32 index)
{
    void* animator = (u32)mAnimators.mPtrNum > (u32)index ? mAnimators.mPtrs[index] : NULL;
    nw::lyt::Group* group = mGroup;
    nw::ut::internal::LinkListNode* next = group->mPaneLinks.mNode.mNext;
    while (next != &group->mPaneLinks.mNode) {
        s32 animTransform = field<s32>(animator, 0x18);
        if (animTransform != 0) {
            s32 pane = field<s32>(next, 0x8);
            vcall<void>(pane, 0x40, animTransform, 1);
        }
        next = next->mNext;
    }
    ((al::LayoutAnimator*)animator)->startAnim(animName, 0.0f);
    nw::ut::internal::LinkListNode* next2 = mGroup->mPaneLinks.mNode.mNext;
    while (next2 != &group->mPaneLinks.mNode) {
        s32 animTransform2 = field<s32>(animator, 0x18);
        if (animTransform2 != 0) {
            s32 pane2 = field<s32>(next2, 0x8);
            vcall<void>(pane2, 0x40, animTransform2, 1);
            s32 pane3 = field<s32>(next2, 0x8);
            vcall<void>(pane3, 0x3C, field<s32>(animator, 0x18), 1, 0);
        }
        next2 = next2->mNext;
    }
    return (al::LayoutAnimator*)animator;
}

void al::LayoutPaneGroup::calcAnim()
{
    void** ptrs = mAnimators.mPtrs;
    void** ptrsEnd = &ptrs[mAnimators.mPtrNum];
    s32 function = data_003A97C4;
    s32 adjust = data_003A97C8;
    while (ptrs != ptrsEnd) {
        s32 animator = (s32)((u8*)*ptrs + (adjust >> 1));
        ((void (*)(s32, s32))((adjust & 1) == 0 ? function : field<s32>(field<s32>(animator, 0x0), function)))(animator, animator);
        ptrs = &ptrs[1];
    }
    nw::lyt::Group* group = mGroup;
    nw::ut::internal::LinkListNode* next = group->mPaneLinks.mNode.mNext;
    while (next != &group->mPaneLinks.mNode) {
        s32 pane = field<s32>(next, 0x8);
        vcall<void>(pane, 0x38, 0);
        next = next->mNext;
    }
}

void al::LayoutPaneGroup::updateAnim()
{
    void** ptrs = mAnimators.mPtrs;
    void** ptrsEnd = &ptrs[mAnimators.mPtrNum];
    s32 adjust = data_003A97B8;
    s32 function = data_003A97B4;
    while (ptrs != ptrsEnd) {
        s32 animator = (s32)((u8*)*ptrs + (adjust >> 1));
        ((void (*)(s32))((adjust & 1) == 0 ? function : field<s32>(field<s32>(animator, 0x0), function)))(animator);
        ptrs = &ptrs[1];
    }
}

al::LayoutPaneGroup::LayoutPaneGroup(al::LayoutKeeper* layoutKeeper, const char* groupName, s32 animNum)
{
    mGroup = NULL;
    mAnimators.mPtrNum = 0;
    mAnimators.mPtrNumMax = 0;
    mAnimators.mPtrs = NULL;
    mGroup = layoutKeeper->mLayout->mGroupContainer->findGroupByName(groupName);
    sead::allocatePtrArrayBuffer(&mAnimators, animNum, NULL, 4);
    for (s32 i = 0; i < animNum; i++) {
        al::LayoutAnimator* animator = new al::LayoutAnimator(layoutKeeper);
        s32 ptrNum = mAnimators.mPtrNum;
        if (ptrNum < mAnimators.mPtrNumMax) {
            mAnimators.mPtrs[ptrNum] = animator;
            mAnimators.mPtrNum++;
        }
    }
}

void al::LayoutAnimator::clearStarted()
{
    mIsStarted = false;
}

void al::LayoutAnimator::applyFrame()
{
    nw::lyt::AnimTransform* animTransform = mAnimTransform;
    if (animTransform) animTransform->mFrame = mFrame;
}

void al::LayoutAnimator::clearFrame()
{
    mFrame = -1.0f;
}

void al::LayoutAnimator::update()
{
    nw::lyt::AnimTransform* animTransform = mAnimTransform;
    if (animTransform) {
        if (!animTransform->isLoopData()) {
            if (mFrame < 0.0f) return;
            s32 frameSize = mAnimTransform->getFrameSize();
            if ((f32)(u32)frameSize <= mFrame) return;
        }
        if (!mIsStarted) {
            if (!mIsPaused) {
                f32 x = mFrame + mFrameRate;
                for (;;) {
                    mFrame = x;
                    if (!mAnimTransform->isLoopData()) break;
                    s32 frameSize2 = mAnimTransform->getFrameSize();
                    if ((f32)(u32)frameSize2 > mFrame) break;
                    s32 frameSize3 = mAnimTransform->getFrameSize();
                    x = mFrame - (f32)(u32)frameSize3;
                }
            }
            mAnimTransform->mFrame = mFrame;
        }
    }
}

void al::LayoutAnimator::setFrame(f32 frame)
{
    mFrame = frame;
    nw::lyt::AnimTransform* animTransform = mAnimTransform;
    if (animTransform) animTransform->mFrame = frame;
}

al::LayoutAnimator::LayoutAnimator(al::LayoutKeeper* layoutKeeper)
    : mAnimName(&cEmptyString[0])
{
    mLayoutKeeper = layoutKeeper;
    mFrame = -1.0f;
    mFrameRate = 1.0f;
    mIsPaused = false;
    mIsStarted = false;
    mAnimTransform = NULL;
}

void al::ActionSeList::start(al::AudioKeeper* audioKeeper)
{
    s32 ptrNum = mSes.mPtrNum;
    for (s32 i = 0; ptrNum > i; i++) {
        ((al::ActionSe*)mSes.mPtrs[i])->start(audioKeeper);
        ptrNum = mSes.mPtrNum;
    }
}

void al::ActionSeList::stopHoldSes(al::AudioKeeper* audioKeeper)
{
    s32 ptrNum = mSes.mPtrNum;
    for (s32 i = 0; ptrNum > i; i++) {
        void* ptrs = mSes.mPtrs[i];
        if (((al::ActionSe*)ptrs)->isHold()) audioKeeper->stopSe(((al::ActionSe*)ptrs)->getSeId(), 0);
        ptrNum = mSes.mPtrNum;
    }
}

void al::ActionSeList::stopHoldSesExcept(al::AudioKeeper* audioKeeper, al::ActionSeList* nextList)
{
    void* ptrs2;
    for (s32 i = 0; mSes.mPtrNum > i; i++) {
        void* ptrs = mSes.mPtrs[i];
        if (((al::ActionSe*)ptrs)->isHold()) {
            s32 seId = ((al::ActionSe*)ptrs)->getSeId();
            s32 j = 0;
            if (nextList->mSes.mPtrNum > 0) {
                for (;;) {
                    ptrs2 = nextList->mSes.mPtrs[j];
                    s32 nextSeId = ((al::ActionSe*)ptrs2)->getSeId();
                    if (nextSeId == seId) break;
                    j++;
                    if (nextList->mSes.mPtrNum <= j) goto L25;
                }
                if (ptrs2 && ((al::ActionSe*)ptrs2)->getStartFrame() <= 0.0f) goto L2B;
            }
        L25:;
            audioKeeper->stopSe(((al::ActionSe*)ptrs)->getSeId(), 0);
        }
    L2B:;
    }
}

bool al::ExecuteTableHolderDraw::registerLayoutActor(al::LayoutActor* actor, const char* listName)
{
    s32 isRegistered = 0;
    s32 index = isRegistered;
    if (mLayoutListNum > 0) {
        do {
            al::ExecutorListLayoutDrawBase* layoutLists = mLayoutLists[index];
            if (al::isEqualString(layoutLists->mName, listName)) {
                layoutLists->registerActor(actor);
                isRegistered = 1;
            }
            index++;
        } while (mLayoutListNum > index);
    }
    return isRegistered;
}

void al::ExecuteTableHolderUpdate::registerLayoutActor(al::LayoutActor* actor, const char* listName)
{
    for (s32 i = 0; mLayoutListNum > i; i++) {
        al::ExecutorListLayoutUpdate* layoutLists = mLayoutLists[i];
        if (al::isEqualString(layoutLists->mName, listName)) layoutLists->registerActor(actor);
    }
}

void al::ExecutorListLayoutUpdate::registerActor(al::LayoutActor* actor)
{
    mLayouts[mLayoutNum] = actor;
    mLayoutNum++;
}

void al::ActionSe::start(al::AudioKeeper* audioKeeper)
{
    mIsHolding = false;
    mIsPlayed = false;
    al::ActionSeInfo* info = mInfo;
    if (info->mStartFrame < 0.0f) {
        if (!info->mIsHold) {
            if (info->mIsOnce) mIsPlayed = true;
            audioKeeper->startSe(info->mSeId, info->mProperty, info->mEmitterName, 0);
            return;
        }
        audioKeeper->holdSe(info->mSeId, info->mProperty, info->mEmitterName, cSeHoldForever, 0);
    }
}

void al::ExecutorListLayoutDrawBase::registerActor(al::LayoutActor* actor)
{
    mLayouts[mLayoutNum] = actor;
    mLayoutNum++;
}

void al::AudioKeeper::stopSe(s32 seId, s32 fadeFrames)
{
    mSeList->stopSe(seId, fadeFrames);
}

s32 al::ActionSe::getSeId()
{
    return mInfo->mSeId;
}

void al::initTextBox(nw::lyt::TextBox* textBox, al::MessageHolder* message, const char* label, s32 bufferSize)
{
    if (textBox) {
        nw::ut::internal::RuntimeTypeInfo* parent = textBox->getRuntimeTypeInfo();
        while (parent != &sTextBoxTypeInfo) {
            parent = parent->mParent;
            if (!parent) goto L53;
        }
        if (textBox) {
            al::MessageTagProcessor* tagProcessor = new al::MessageTagProcessor((al::MessageProject*)func_003314B4(), textBox);
            field<u8>(tagProcessor, 0x18) = al::isEqualSubString(&textBox->mName[0], "Sha");
            s32 isChanged = (s32)textBox->mTagProcessor != (s32)tagProcessor ? 1 : 0;
            textBox->mBits = textBox->mBits | isChanged << 2;
            if (isChanged != 0) textBox->mTagProcessor = (nw::font::WideTagProcessorBase*)tagProcessor;
            if (!message || !label) {
                textBox->allocStringBuffer((u16)bufferSize);
                textBox->setString(L"   ", 0, 4);
            } else {
                const char16* text_ = message->getText(label);
                s32 textLength_ = (u16)message->getTextLength(label);
                textBox->allocStringBuffer((u16)(textLength_ + 1));
                textBox->setString(text_, 0, textLength_);
            }
        }
    }
L53:;
    nw::ut::internal::LinkListNode* next = textBox->mChildren.mNode.mNext;
    while (next != &textBox->mChildren.mNode) {
        al::initTextBox((nw::lyt::TextBox*)((u8*)next + -0x4), message, label, bufferSize);
        next = next->mNext;
    }
}

s32 al::MessageHolder::getTextLength(const char* label)
{
    s32 byteLength = mMessageSet->getTextSize(LMS_GetTextIndexByLabel(mMessageSet->mBinary, label)) + 1;
    return (s32)(byteLength + ((u32)byteLength >> 0x1F)) >> 1;
}

void al::registerLayoutExecutor(al::LayoutActor* actor, al::ExecuteDirector* director, const char* updateName, const char* drawName)
{
    if (director) {
        director->registerLayoutActor(actor, updateName, drawName);
        return;
    }
    if (!al::getLiveActorKit()) return;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mExecuteDirector->registerLayoutActor(actor, updateName, drawName);
}

void al::showPaneRecursive(nw::lyt::Pane* pane)
{
    pane->mFlags = pane->mFlags & 0xFE | 1;
    nw::ut::internal::LinkListNode* next = pane->mChildren.mNode.mNext;
    while (next != &pane->mChildren.mNode) {
        al::showPaneRecursive((nw::lyt::Pane*)((u8*)next + -0x4));
        next = next->mNext;
    }
}

void al::LayoutAnimator::startAnim(const sead::SafeString& animName, f32 frame)
{
    mAnimName.mStringTop = animName.mStringTop;
    mFrame = frame;
    mIsPaused = false;
    nw::lyt::AnimTransform* animTransform = mLayoutKeeper->findAnimTransform(mAnimName);
    mAnimTransform = animTransform;
    if (animTransform) animTransform->mFrame = mFrame;
    mIsStarted = true;
}

al::LayoutAnimator* al::getMainAnimator(al::LayoutActor* actor)
{
    return actor->mLayoutKeeper->mMainAnimator;
}

void al::hidePaneRecursive(nw::lyt::Pane* pane)
{
    pane->mFlags &= 0xFE;
    nw::ut::internal::LinkListNode* next = pane->mChildren.mNode.mNext;
    nw::ut::internal::LinkListNode* linkListNode = &pane->mChildren.mNode;
    while (next != linkListNode) {
        al::hidePaneRecursive((nw::lyt::Pane*)((u8*)next + -0x4));
        next = next->mNext;
        linkListNode = &pane->mChildren.mNode;
    }
}

nw::lyt::Layout* al::getLayout(al::LayoutActor* actor)
{
    return actor->mLayoutKeeper->mLayout;
}

// Every text box below the pane whose name begins with "Txt"; its user data is the text's label.
void al::LayoutKeeper::initTextBoxes(nw::lyt::Pane* pane, al::MessageHolder* message, s32 textBufferSize)
{
    const char* stringBuffer2;
    const char* stringBuffer3;
    nw::ut::internal::LinkListNode* next = pane->mChildren.mNode.mNext;
    while (next != &pane->mChildren.mNode) {
        stringBuffer3 = "Txt*";
        if (!sead::isMatchPattern((const char*)((u8*)next + 0xB4), &stringBuffer3)) {
            initTextBoxes((nw::lyt::Pane*)((u8*)next + -0x4), message, textBufferSize);
        } else {
            const char* label = NULL;
            stringBuffer2 = "@*";
            if (!sead::isMatchPattern((const char*)((u8*)next + 0xC5), &stringBuffer2)) {
                const char* nameBuffer = mNameBuffer;
                s32 v5 = (s32)((u8*)next + 0xC5);
                if (!nameBuffer) nameBuffer = mName;
                sead::FormatFixedSafeString<64> stringBuffer("%s_%s", nameBuffer, v5);
                label = stringBuffer.cstr();
            }
            al::initTextBox((nw::lyt::TextBox*)((u8*)next + -0x4), message, label, textBufferSize);
        }
        next = next->mNext;
    }
}

// Whether an address lies in the stack of any thread: a name there has to be copied.
bool al::isInStack(void* address)
{
    if ((u32)(s32)((u8*)address + -0xE000000) >= 0x2000000) {
        sead::ThreadMgr* sThreadMgr2 = sThreadMgr;
        if (sThreadMgr2) {
            sead::ListNode* next = sThreadMgr2->mList.mStartEnd.mNext;
            while ((s32)next != (s32)&sThreadMgr2->mList) {
                s32 thread = field<s32>(next, 0x8);
                s32 stackEnd = field<s32>(thread, 0x7C) + field<s32>(thread, 0x50);
                if ((u32)(stackEnd - vcall<s32>(thread, 0x34)) <= (u32)(s32)address && (u32)(s32)address < (u32)stackEnd) return true;
                next = next->mNext;
            }
        }
        return false;
    }
    return true;
}

nw::lyt::DrawInfo::DrawInfo()
{
    unk0 = (s32)data_003D8A9C;
    mLocationAdjustScale.x = 1.0f;
    mLocationAdjustScale.y = 1.0f;
    mGlobalAlpha = 1.0f;
    mGraphicsResource = NULL;
    field<s32>(this, 0x84) = 0;
    mFlags = 0;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mViewMtx, &sIdentityMtx34);
}

nw::lyt::Pane* al::getPane(al::LayoutActor* actor, const sead::SafeString& paneName)
{
    nw::lyt::Pane* rootPane = actor->mLayoutKeeper->mLayout->mRootPane;
    if (*paneName.mStringTop == 0) return rootPane;
    return rootPane->findPaneByName(paneName.cstr(), true);
}

s32 PlaySession::getTimeLeft()
{
    s32 timeLeft = mTimeLeft;
    if (timeLeft < 0) {
        timeLeft = 0;
    } else if (0x55DA < timeLeft) {
        timeLeft = 0x55DA;
    }
    return timeLeft;
}

void al::setLayoutTrans(al::LayoutActor* actor, const sead::Vector3f& trans)
{
    al::setRootPaneTrans(actor, trans);
}

void al::setRootPaneTrans(al::LayoutActor* actor, const sead::Vector3f& trans)
{
    nw::lyt::Pane* rootPane = actor->mLayoutKeeper->mLayout->mRootPane;
    if (*data_003F3620 != 0) {
        const char* rootPaneName = sEmptyString.cstr();
        rootPane = rootPane->findPaneByName(rootPaneName, true);
    }
    rootPane->mTranslate = trans;
    rootPane->mFlags &= 0xCF;
}

// The clock's picture and three digits.
void setTimeText(al::LayoutActor* actor, const char* paneName, s32 time)
{
    sead::WFormatFixedSafeString<5> wFormatFixedSafeString(L"%c%03d", 0x60, time + (((u32)(s32)(((s64)((u64)(u32)0x10624DD3 * (u32)time)) >> 32) >> 6) * (-0x7D) << 3));
    al::setPaneString(actor, sead::SafeString(paneName), wFormatFixedSafeString.cstr(), 0);
}

void al::startFreezePaneGroupAnim(al::LayoutActor* actor, const char* groupName, const char* animName, s32 index, f32 frame)
{
    actor->mLayoutKeeper->mCurrentAnimator = actor->mLayoutKeeper->findPaneGroup(groupName)->startFreezeAnim(animName, index, frame);
    al::ActionEffectCtrl* actionEffectCtrl = actor->mActionEffectCtrl;
    if (actionEffectCtrl) actionEffectCtrl->startAction(animName);
    if (actor->mActionSeCtrl) actor->mActionSeCtrl->startAction(animName);
}

// The player's picture (playerIcon, -1: whoever is playing) and the number of lives; from 1000 on crowns stand for the first digits.
void setPlayerLeftText(al::LayoutActor* actor, const char* paneName, s32 playerLeft, s32 playerIcon)
{
    s32 b40[11];
    const char* text;
    sead::SafeString* safeString;
    s32 start;
    s32 iconChar = playerIcon;
    if (playerIcon == -1) iconChar = getPlayerIconChar();
    if (playerLeft >= 0x3E8) {
        if ((u32)(playerLeft - 0x3E8) >= 0x64) {
            if ((u32)(playerLeft - 0x44C) >= 0xA) {
                field<s32>(b40, 0x0) = 0x3A;
                new ((void*)((s32)b40 + 16)) sead::WFormatFixedSafeString<6>(L"%c%c%c%c%c", iconChar, 64, 0x3A, 0x3A, field<s32>(b40, 0x0));
                text = ((sead::SafeString*)((s32)b40 + 16))->cstr();
                safeString = (sead::SafeString*)((s32)b40 + 8);
                start = 0;
                new ((void*)((s32)b40 + 8)) sead::SafeString(paneName);
            } else {
                field<s32>(b40, 0x0) = playerLeft - 0x44C;
                new ((void*)((s32)b40 + 16)) sead::WFormatFixedSafeString<6>(L"%c%c%c%c%1d", iconChar, 64, 0x3A, 0x3A, field<s32>(b40, 0x0));
                text = ((sead::SafeString*)((s32)b40 + 16))->cstr();
                safeString = (sead::SafeString*)((s32)b40 + 8);
                start = 0;
                new ((void*)((s32)b40 + 8)) sead::SafeString(paneName);
            }
        } else {
            new ((void*)((s32)b40 + 8)) sead::WFormatFixedSafeString<6>(L"%c%c%c%02d", iconChar, 64, 0x3A, playerLeft - 0x3E8);
            text = ((sead::SafeString*)((s32)b40 + 8))->cstr();
            safeString = (sead::SafeString*)b40;
            start = 0;
            new (b40) sead::SafeString(paneName);
        }
    } else {
        new ((void*)((s32)b40 + 8)) sead::WFormatFixedSafeString<6>(L"%c%c%d", iconChar, 64, playerLeft);
        text = ((sead::SafeString*)((s32)b40 + 8))->cstr();
        safeString = (sead::SafeString*)b40;
        start = 0;
        new (b40) sead::SafeString(paneName);
    }
    al::setPaneString(actor, *safeString, (const char16*)text, start);
}

void al::ActionSeCtrl::startAction(const sead::SafeString& actionName)
{
    al::ActionSeList* actionSeList;
    al::ActionSeList* currentList = mCurrentList;
    s32 i = 0;
    if (currentList) mCurrentList = NULL;
    sead::PtrArrayImpl* ptrNum = (sead::PtrArrayImpl*)mSeLists.mPtrNum;
    if ((s32)ptrNum > 0) {
        for (;;) {
            bool v = al::isEqualString(actionName, sead::SafeString(((u32)mSeLists.mPtrNum > (u32)i ? (al::ActionSeList*)mSeLists.mPtrs[i] : NULL)->getActionName()));
            if (v) break;
            ptrNum = (sead::PtrArrayImpl*)mSeLists.mPtrNum;
            i++;
            if ((s32)ptrNum <= i) goto L27;
        }
        ptrNum = &mSeLists;
        if ((u32)mSeLists.mPtrNum <= (u32)i) {
            actionSeList = NULL;
            goto L28;
        }
        ptrNum = (sead::PtrArrayImpl*)ptrNum->mPtrs;
        actionSeList = (al::ActionSeList*)field<s32>(ptrNum, i * 4);
        goto L28;
    }
L27:;
    actionSeList = NULL;
L28:;
    mCurrentList = actionSeList;
    if (!actionSeList) {
        if (!currentList) return;
        currentList->stopHoldSes(mAudioKeeper);
        return;
    }
    if (currentList) currentList->stopHoldSesExcept(mAudioKeeper, actionSeList);
    mCurrentList->start(mAudioKeeper);
}

// One unit of the time shown is 22 frames.
s32 getTimeLeftToShow()
{
    s32 v = (s32)(((s64)0x2E8BA2E9 * (getPlaySession()->getTimeLeft() + 0x15)) >> 32);
    return (v >> 2) - (v >> 0x1F);
}

void al::startLayoutAnim(al::LayoutActor* actor, const sead::SafeString& animName)
{
    al::LayoutAnimator* layoutAnimator = al::getMainAnimator(actor);
    if (layoutAnimator) {
        if (layoutAnimator->mAnimTransform) {
            nw::lyt::Layout* layout = al::getLayout(actor);
            layout->unbindAnimation(layoutAnimator->mAnimTransform);
        }
        layoutAnimator->startAnim(animName.mStringTop, 0.0f);
        nw::lyt::Layout* layout2 = al::getLayout(actor);
        layout2->bindAnimation(layoutAnimator->mAnimTransform);
        actor->mLayoutKeeper->mCurrentAnimator = layoutAnimator;
        actor->mLayoutKeeper->calcAnim();
        const char* p = animName.cstr();
        al::ActionEffectCtrl* actionEffectCtrl = actor->mActionEffectCtrl;
        const char* actionName = p;
        if (actionEffectCtrl) actionEffectCtrl->startAction(actionName);
        if (actor->mActionSeCtrl) actor->mActionSeCtrl->startAction(actionName);
    }
}

// The coin's picture, a multiplication sign and the number without its hundreds.
void setCoinNumText(al::LayoutActor* actor, const char* paneName, s32 coinNum)
{
    s32 v = (s32)(((s64)0x51EB851F * coinNum) >> 32);
    sead::WFormatFixedSafeString<5> wFormatFixedSafeString(L"%c%c%d", 0x41, 64, coinNum + (((v >> 5) - (v >> 0x1F)) * (-0x19) << 2));
    al::setPaneString(actor, sead::SafeString(paneName), wFormatFixedSafeString.cstr(), 0);
}

void al::hidePane(al::LayoutActor* actor, const char* paneName)
{
    al::hidePaneRecursive(al::getPane(actor, paneName));
}

void al::setPaneString(al::LayoutActor* actor, const sead::SafeString& paneName, const char16* string, s32 start)
{
    nw::ut::internal::LinkListNode* next2;
    nw::lyt::Pane* pane = al::getPane(actor, paneName);
    if ((s32)pane->mChildren.mCount != 0) {
        nw::ut::internal::LinkListNode* next = pane->mChildren.mNode.mNext;
        nw::lyt::TextBox* textBox = (nw::lyt::TextBox*)((u8*)next + -0x4);
        if ((u32)(s32)next != (u32)4) {
            do {
                s32 childLength = al::getStringLength(string);
                textBox->allocStringBuffer((u16)(childLength + 1));
                al::setTextBoxString(textBox, string, start, (u16)al::getStringLength(string));
                next2 = (!textBox ? &pane->mChildren.mNode : &textBox->mLink)->mNext;
                if (next2 == &pane->mChildren.mNode) break;
                textBox = (nw::lyt::TextBox*)((u8*)next2 + -0x4);
            } while ((u32)(s32)next2 != (u32)4);
            return;
        }
    }
    s32 length = al::getStringLength(string);
    vcall<void>(pane, 0x70, (u16)(length + 1));
    al::setTextBoxString((nw::lyt::TextBox*)pane, string, start, (u16)al::getStringLength(string));
}

void al::initLayoutAudioKeeper(al::LayoutActor* actor, const sead::SafeString& name, s32 maxSound)
{
    al::ActorSeInfo actorSeInfo;
    actorSeInfo.mUserName.mStringTop = name.mStringTop;
    actorSeInfo.mMaxSeNum = maxSound;
    actor->initAudioKeeper(actorSeInfo);
}

// Reads InitLayoutActor<suffix>.byml of the layout: its executor lists, effects and sounds.
void al::initLayoutActor(al::LayoutActor* actor, const al::LayoutInitInfo& info, const char* archiveName, const char* suffix)
{
    s32 b274[149];
    const char* fileSuffix = suffix;
    new ((void*)((s32)b274 + 0x8C)) sead::FormatFixedSafeString<256>("LayoutData/%s", archiveName);
    al::Resource* resource = al::findOrCreateResource(*(sead::SafeString*)((s32)b274 + 0x8C));
    if (!fileSuffix) fileSuffix = "";
    new (b274) sead::FormatFixedSafeString<128>("InitLayoutActor%s", fileSuffix);
    new ((void*)((s32)b274 + 0x1B4)) sead::FormatFixedSafeString<128>("%s.byml", ((sead::SafeString*)b274)->cstr());
    if ((resource->isExistFile(*(sead::SafeString*)((s32)b274 + 0x1B4)) ^ 1) == 0) {
        new ((void*)((s32)b274 + 0x244)) al::ByamlIter(resource->getByml(((sead::SafeString*)b274)->cstr()));
        actor->initLayoutKeeper(archiveName, *(al::ByamlIter*)((s32)b274 + 0x244));
        new ((void*)((s32)b274 + 0x24C)) al::ByamlIter();
        if (((al::ByamlIter*)((s32)b274 + 0x244))->tryGetIterByKey((al::ByamlIter*)((s32)b274 + 0x24C), "Executor")) {
            field<s32>(b274, 0x198) = 0;
            field<s32>(b274, 0x19C) = 0;
            ((al::ByamlIter*)((s32)b274 + 0x24C))->tryGetStringByKey((const char**)((s32)b274 + 0x198), "Update");
            ((al::ByamlIter*)((s32)b274 + 0x24C))->tryGetStringByKey((const char**)((s32)b274 + 0x19C), "Draw");
            const char* updateName = (const char*)field<s32>(b274, 0x198);
            const char* drawName = (const char*)field<s32>(b274, 0x19C);
            if (((s32)updateName | (s32)drawName) != 0) {
                al::registerLayoutExecutor(actor, info.mExecuteDirector, updateName, drawName);
                goto L60;
            }
        }
        al::registerLayoutExecutor(actor, info.mExecuteDirector, "\202\121\202\143" /* ２Ｄ */, "\202\121\202\143" /* ２Ｄ */);
    L60:;
        new ((void*)((s32)b274 + 0x24C)) al::ByamlIter();
        if (((al::ByamlIter*)((s32)b274 + 0x244))->tryGetIterByKey((al::ByamlIter*)((s32)b274 + 0x24C), "Effect")) {
            field<s32>(b274, 0x1AC) = 0;
            if (((al::ByamlIter*)((s32)b274 + 0x24C))->tryGetStringByKey((const char**)((s32)b274 + 0x1AC), "Name")) {
                const char* effectName = (const char*)field<s32>(b274, 0x1AC);
                void* effectKeeper = operator new(0x14);
                void* p10 = effectKeeper;
                if (p10) {
                    nw::lyt::Pane* pane = al::getPane(actor, sEmptyString);
                    new (p10) al::EffectKeeper(info.mEffectSystem, effectName, NULL, &pane->mGlobalMtx);
                    effectKeeper = p10;
                }
                actor->initEffectKeeper((al::EffectKeeper*)effectKeeper);
            }
        }
        field<s32>(b274, 0x198) = 0;
        field<s32>(b274, 0x19C) = 0;
        if (al::tryGetLayoutSoundInfo(*(al::ByamlIter*)((s32)b274 + 0x244), (const char**)((s32)b274 + 0x198), (s32*)((s32)b274 + 0x19C))) {
            s32 maxSound = field<s32>(b274, 0x19C);
            s32 soundName = field<s32>(b274, 0x198);
            if (maxSound <= 0) {
                al::initLayoutAudioKeeper(actor, (const char*)soundName, 4);
                return;
            }
            al::initLayoutAudioKeeper(actor, (const char*)soundName, maxSound);
        }
    } else {
        al::registerLayoutExecutor(actor, info.mExecuteDirector, "\202\121\202\143" /* ２Ｄ */, "\202\121\202\143" /* ２Ｄ */);
        actor->initLayoutKeeper(archiveName, 32);
    }
}

void al::LayoutActor::initNerve(al::Nerve* nerve, s32 maxStateNum)
{
    mNerveKeeper = new al::NerveKeeper(this, nerve, maxStateNum);
}

al::LayoutActor::LayoutActor(const char* name)
    : mName(name)
{
    mNerveKeeper = NULL;
    mLayoutKeeper = NULL;
    mEffectKeeper = NULL;
    mActionEffectCtrl = NULL;
    mAudioKeeper = NULL;
    mActionSeCtrl = NULL;
    mIsAlive = false;
}

void al::startPaneGroupAnim(al::LayoutActor* actor, const char* groupName, const char* animName, s32 index)
{
    actor->mLayoutKeeper->mCurrentAnimator = actor->mLayoutKeeper->findPaneGroup(groupName)->startAnim(animName, index);
    actor->mLayoutKeeper->calcAnim();
    al::ActionEffectCtrl* actionEffectCtrl = actor->mActionEffectCtrl;
    if (actionEffectCtrl) actionEffectCtrl->startAction(animName);
    if (actor->mActionSeCtrl) actor->mActionSeCtrl->startAction(animName);
}

void al::LayoutActor::appear()
{
    mIsAlive = true;
    calcAnim();
}

void al::LayoutActor::kill()
{
    if (getEffectKeeper() != NULL) getEffectKeeper()->killAll();
    mIsAlive = false;
}

// The next pane of the tree: first its children, then its neighbors, then those of its parent.
nw::lyt::Pane* al::getNextPane(nw::lyt::Pane* pane)
{
    nw::ut::internal::LinkListNode* next2;
    nw::ut::internal::LinkListNode* next;
    nw::ut::internal::LinkListImpl* linkListImpl = &pane->mChildren;
    if ((s32)pane->mChildren.mCount != 0) {
        next = linkListImpl->mNode.mNext;
    } else {
        for (;;) {
            nw::lyt::Pane* parent = pane->mParent;
            if (!parent) return NULL;
            next2 = pane->mLink.mNext;
            s32 isLast = next2 != &parent->mChildren.mNode ? 0 : 1;
            if ((isLast ^ 1) != 0) break;
            pane = parent;
        }
        next = next2;
    }
    return (nw::lyt::Pane*)((u8*)next + -0x4);
}

// The Star Medal's picture and the number without its thousands.
void setCollectCoinNumText(al::LayoutActor* actor, const char* paneName, s32 coinNum)
{
    s32 v = (s32)(((s64)0x10624DD3 * coinNum) >> 32);
    sead::WFormatFixedSafeString<6> wFormatFixedSafeString(L"%c%c%d", rp::getCollectCoinIconChar(true), 64, coinNum + (((v >> 6) - (v >> 0x1F)) * (-0x7D) << 3));
    al::setPaneString(actor, sead::SafeString(paneName), wFormatFixedSafeString.cstr(), 0);
}

// The same with a size for each text box by its name.
void al::LayoutKeeper::initTextBoxes(nw::lyt::Pane* pane, al::MessageHolder* message, const al::ByamlIter& textBufferSizes)
{
    s32 bufferSize;
    const char* panePattern;
    const char* stringBuffer;
    nw::ut::internal::LinkListNode* next = pane->mChildren.mNode.mNext;
    while (next != &pane->mChildren.mNode) {
        panePattern = "Txt*";
        if (!sead::isMatchPattern((const char*)((u8*)next + 0xB4), &panePattern)) {
            initTextBoxes((nw::lyt::Pane*)((u8*)next + -0x4), message, textBufferSizes);
        } else {
            const char* label = NULL;
            stringBuffer = "@*";
            if (!sead::isMatchPattern((const char*)((u8*)next + 0xC5), &stringBuffer)) {
                const char* nameBuffer = mNameBuffer;
                s32 v5 = (s32)((u8*)next + 0xC5);
                if (!nameBuffer) nameBuffer = mName;
                sead::FormatFixedSafeString<64> stringBuffer2("%s_%s", nameBuffer, v5);
                label = stringBuffer2.cstr();
            }
            bufferSize = -1;
            ((al::ByamlIter&)textBufferSizes).tryGetIntByKey(&bufferSize, (const char*)((u8*)next + 0xB4));
            const char* p3 = label;
            if (bufferSize < 0) bufferSize = 32;
            al::initTextBox((nw::lyt::TextBox*)((u8*)next + -0x4), message, p3, bufferSize);
        }
        next = next->mNext;
    }
}

al::NerveKeeper* al::LayoutActor::getNerveKeeper()
{
    return mNerveKeeper;
}

al::EffectKeeper* al::LayoutActor::getEffectKeeper()
{
    return mEffectKeeper;
}

s32 func_003314B4()
{
    al::MessageSystem* messageSystem = al::getMessageSystem();
    return (s32)messageSystem->mProject;
}

s32 al::LayoutResourceAccessor::getAnimNum()
{
    return mResource->getEntryNum("anim");
}

f32 al::LayoutAnimator::getFrame()
{
    return mAnimTransform->mFrame;
}

const char* al::ActionSeList::getActionName()
{
    return (const char*)field<s32>(field<s32>(this, 0x0), 0x4);
}

bool al::ActionSe::isHold()
{
    return mInfo->mIsHold;
}

f32 al::ActionSe::getStartFrame()
{
    return mInfo->mStartFrame;
}

void GameCountUpNrvAppear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    GameCountUp* host = (GameCountUp*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!host->mIsFixed) {
        al::calcLayoutPosFromWorldPos(&vector, host->mPosition, 0.0f);
        f32 offsetZ_ = host->getOffsetZ();
        vector.z = offsetZ_ + vector.z;
        al::setLayoutTrans(host, vector);
    }
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}

void CounterCollectCoinNrvFlash::execute(al::NerveKeeper* a1)
{
    CounterCollectCoin* host = (CounterCollectCoin*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Flash");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sCounterCollectCoinNrvWait);
}
