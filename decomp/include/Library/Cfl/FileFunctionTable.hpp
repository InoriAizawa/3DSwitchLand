#pragma once


namespace cfl { class FileFunctionTable; }

// What a file accessor does its work with: one table for real files, one for the database in memory.
// 0x2c bytes, as far as is known
class cfl::FileFunctionTable
{
public:
    void* mCreate; // 0
    void* mDelete; // 4
    void* mCreateFile; // 8
    void* mDeleteFile; // C
    void* mOpen; // 10
    void* mClose; // 14
    void* mGetSize; // 18
    void* mRead; // 1C
    void* mWrite; // 20
    void* mSeek; // 24
    void* mCreateDirectory; // 28
};
