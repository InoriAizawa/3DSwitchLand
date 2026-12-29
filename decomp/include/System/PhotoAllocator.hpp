#pragma once


namespace nn { namespace fnd { class IAllocator; } }

// 0x4 bytes, as far as is known
class PhotoAllocator
{
public:
    nn::fnd::IAllocator* mAllocator; // 0
};
