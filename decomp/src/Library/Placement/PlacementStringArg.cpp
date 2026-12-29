#include "Library/Placement/PlacementStringArg.hpp"

#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool al::tryGetStringArg(const char**arg, const al::ActorInitInfo& info, const char* key)
{
    const char* value;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    value = &sEmptyArg[0];
    if (!placementInfo->tryGetStringByKey(&value, key) || al::isEqualString(&sHyphenArg[0], value)) return false;
    *arg = value;
    return true;
}

void MiiTextureHolder::add(cfl::StoreData* mii, s32 width, s32 height, s32 format, s32 color)
{
    MiiTexture* texture;
    if (isMiiFilled(mii)) {
        MiiIconDrawer* iconDrawer = NULL;
        if (!find(mii, color)) {
            texture = new MiiTexture(width, height, format, color);
            void* miiCopy = operator new(0x60);
            memcpy(miiCopy, mii, 0x60);
            void* entry = operator new(0x1C);
            if (entry) {
                field<s32>(entry, 0x0) = (s32)iconDrawer;
                field<s32>(entry, 0x4) = (s32)iconDrawer;
                field<s32>(entry, 0x8) = (s32)entry;
                field<s32>(entry, 0xC) = (s32)iconDrawer;
                field<s32>(entry, 0x10) = (s32)miiCopy;
                field<s32>(entry, 0x14) = color;
                field<s32>(entry, 0x18) = (s32)texture;
            }
            s32 entryList = field<s32>(entry, 0xC);
            if (entryList != 0) {
                field<s32>(entry, 0xC) = (s32)iconDrawer;
                ((sead::ListNode*)entry)->erase();
                field<s32>(entryList, 0x8)--;
            }
            field<s32>(entry, 0xC) = (s32)this;
            ((sead::ListNode*)this)->insertFront((sead::ListNode*)entry);
            mEntryNum++;
        }
        if (getMiiSystem()) {
            al::MiiSystem* miiSystem = getMiiSystem();
            if (miiSystem->mIconDrawer) {
                if (getMiiSystem()) {
                    al::MiiSystem* drawerMiiSystem = getMiiSystem();
                    iconDrawer = drawerMiiSystem->mIconDrawer;
                }
                iconDrawer->allocDepthBuffer(64, 64);
            }
        }
    }
}
