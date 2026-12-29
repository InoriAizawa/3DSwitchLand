#pragma once


namespace al { class FileLoaderLock; }

// Keeps other threads out of the file loader while it lives.
// 0x4 bytes, as far as is known
class al::FileLoaderLock
{
public:
    FileLoaderLock(); // 0024FC34
    virtual ~FileLoaderLock(); // 0024FBF4 v00

};
