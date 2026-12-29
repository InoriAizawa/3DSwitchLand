#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class ProductSequence;
class ProductStageStartParam;
class ProductStateTitleNrvLoad;
class TitleScene;
class WindowConfirm;
class WindowConfirmSingle;
namespace al { class InitializeThread; }
namespace al { class LayoutInitInfo; }

// The title screen with the choice of the file; A, B and Y held on the first start ask whether to erase all files.
// 0x28 bytes
class ProductStateTitle : public al::NerveStateBase
{
public:
    ProductStateTitle(ProductSequence* a1, s32 a2, const al::LayoutInitInfo& a3); // 00183E44
    virtual void init(); // 00183C94 v0C
    virtual void appear(); // 00183CA4 v10
    bool isEnableSoftReset(); // 0032B778
    bool isEndInit(); // 0032B854
    void exeLoad(); // 0018391C
    void exeLoadFirst(); // 00183AB0
    void destroyScene(); // 00183A64
    void killForSoftReset(); // 00183E00
    void exeRemoveAllFile(); // 00212DDC

    ProductSequence* mProductSequence; // C
    ProductStageStartParam* mStartParam; // 10
    WindowConfirm* mWindowConfirm; // 14
    WindowConfirmSingle* mWindowConfirmSingle; // 18
    TitleScene* mTitleScene; // 1C
    al::InitializeThread* mInitializeThread; // 20
    bool mIsFirst; // 24
    bool mIsRemoveAllFile; // 25
    u8 unk26[0x2];
};

extern ProductStateTitleNrvLoad sProductStateTitleNrvLoad;
