#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class SoundBankListTable; }
namespace al { class SoundDataBase; }
namespace al { class SoundProperty; }
namespace al { class SoundResourceLoader; }
namespace al { class SoundUserInfo; }

// What the data says about sounds, from the files in "SoundData/SoundDataBase".
// 0x34 bytes, as far as is known
class al::SoundDataBase : public sead::IDisposer
{
public:
    SoundDataBase(); // 001D6F24
    ~SoundDataBase(); // 00271D4C
    virtual al::SoundProperty* findProperty(s32 soundId); // 003343FC v08
    void loadTables(const sead::SafeString& path); // 0025FC44
    void loadUserInfos(const sead::SafeString& path); // 0025FEA4
    void load(const sead::SafeString& path); // 0025FE84
    void loadProperties(const al::ByamlIter& iter); // 001D6B70
    al::SoundUserInfo* createUserInfo(const al::ByamlIter& iter, const sead::SafeString& name); // 001D65AC
    void requestBankList(const sead::SafeString& name); // 00334430
    void requestObjects(); // 00334470
    void loadStationed(al::SoundResourceLoader* loader); // 0024AA8C

    sead::PtrArray<al::SoundProperty> mProperties; // 10
    sead::PtrArray<al::SoundUserInfo> mUserInfos; // 1C
    al::SoundBankListTable* mBankLists; // 28
    s32 mObjectNum; // 2C
    const char**mObjectNames; // 30
};
