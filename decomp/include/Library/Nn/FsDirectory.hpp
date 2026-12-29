#pragma once

#include "Library/Nn/DirectoryBase.hpp"

namespace nn { namespace fs { class Directory; } }

// 0x8 bytes, as far as is known
class nn::fs::Directory
{
public:
    virtual nn::fs::Directory* destroy(); // 001EE524 v00

    nn::fs::DirectoryBase mDirectory; // 4
};
