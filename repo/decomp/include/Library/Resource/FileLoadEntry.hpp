#pragma once

#include "Library/Crt/Printf.hpp"
#include "Library/FileLoadState.hpp"
#include "System/SafeString.hpp"

namespace al { class FileLoadEntry; }

// Something that the file loader's thread loads; whoever needs it waits for its message.
// 0x8c bytes, as far as is known
class al::FileLoadEntry
{
public:
    FileLoadEntry(); // 0028C304
    virtual void load() = 0; // v00
    void finishLoad(); // 0024FBCC
    void waitLoadDone(); // 00289C18
    void setRequested(); // 00288D2C
    void setPath(const sead::SafeString& path); // 0010B7F8
    void clear(); // 0028969C

    sead::FixedSafeString<64> mName; // 4
    FileLoadState mState; // 50
    sead::MessageQueue mMessageQueue; // 54
};
